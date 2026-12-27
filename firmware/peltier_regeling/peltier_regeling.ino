// Peltier TEC1-12710 (12 V, 10 A) regelen met PWM op de temperatuur van de HETE kant
// Board: ESP32-S3 N16R8, Arduino-ESP32 core 3.x of nieuwer
// Library: "MAX6675" van Rob Tillaart (0.3.x)
//
//   MAX6675   ESP32-S3          Vermogen
//   VCC       3V3               GPIO4 -> gate-driver -> N-MOSFET in de min van de Peltier
//   GND       GND               10k van gate naar source: uit tijdens opstarten
//   SCK       GPIO12            GND van voeding, ESP32-S3 en MAX6675 verbonden
//   SO        GPIO13
//   CS        GPIO10
//
// De 2 ventilatoren (12 V, 120 mA) gaan direct op de 12 V-voeding, niet op de PWM.
//
// De Peltier start UIT. Seriele monitor op 115200 baud:
//   s = start   x = stop (wist ook een fout)
//
// Zet een thermische beveiliging op het koelblok, los van deze software.
// Een MOSFET gaat vaak kapot in de stand "aan"; dan kan de code niets meer.

#include <SPI.h>
#include <MAX6675.h>
#include <driver/gpio.h>
#include <esp_system.h>

const int PIN_SCK = 12, PIN_SO = 13, PIN_CS = 10, PIN_PWM = 4;

// --- Instellen ---------------------------------------------------------
const float DOEL_C = 50.0;   // boven deze temperatuur neemt het vermogen af
const float MAX_C  = 100.0;  // hierboven direct uit
// Blijf ruim onder 138 C: dan smelt het soldeer in de TEC1-12710.
const float MAX_DUTY = 1.0;  // 0.0 - 1.0. Begrenst het gemiddelde, niet de piekstroom

const float KP = 0.05;       // startwaarde: duty per graad afwijking
const float KI = 0.002;      // startwaarde: duty per graad per seconde
// -----------------------------------------------------------------------

const uint32_t PWM_HZ = 1000;
const int PWM_BITS = 10;
const uint32_t INTERVAL_MS = 500;
const float DT = INTERVAL_MS / 1000.0;
const float MAX_STIJGING = 0.05;     // zachte start: max. duty-toename per stap

// Komt de temperatuur na het starten niet omhoog, dan zit het
// thermokoppel waarschijnlijk niet op de hete kant.
const uint32_t CONTROLE_MS = 60000;
const float MIN_STIJGING_C = 2.0;

MAX6675 thermokoppel(PIN_CS, &SPI);
enum Toestand { UIT, AAN, FOUT };
Toestand toestand = UIT;
float duty = 0, integraal = 0, startTemp = 0;
bool startGecontroleerd = false;
uint32_t laatste = 0, startTijd = 0;

void zetDuty(float d) {
  duty = constrain(d, 0.0f, MAX_DUTY);
  ledcWrite(PIN_PWM, (uint32_t)(duty * ((1 << PWM_BITS) - 1)));
}

void stopMet(Toestand nieuw, const char* reden) {
  zetDuty(0);
  integraal = 0;
  toestand = nieuw;
  Serial.println(reden);
}

void leesCommando(float t, bool meetfout) {
  while (Serial.available()) {
    char c = Serial.read();
    if (c == 'x') stopMet(UIT, "Gestopt");
    if (c == 's' && toestand == UIT) {
      if (meetfout || t >= MAX_C) {
        Serial.println("Start geweigerd: meetfout of te heet");
        continue;
      }
      integraal = 0;
      startTemp = t;
      startTijd = millis();
      startGecontroleerd = false;
      toestand = AAN;
      Serial.println("Gestart");
    }
  }
}

void setup() {
  // Eerst de uitgang laag, daarna pas de rest.
  pinMode(PIN_PWM, OUTPUT);
  digitalWrite(PIN_PWM, LOW);
  Serial.begin(115200);
  delay(1000);

  if (!ledcAttach(PIN_PWM, PWM_HZ, PWM_BITS)) stopMet(FOUT, "FOUT: PWM start niet");
  zetDuty(0);

  SPI.begin(PIN_SCK, PIN_SO, -1, -1);
  gpio_pullup_en((gpio_num_t)PIN_SO);  // losse module wordt zo herkend
  thermokoppel.begin();

  enableLoopWDT();  // herstart (en dus Peltier uit) als de code vastloopt
  esp_reset_reason_t r = esp_reset_reason();
  if (r == ESP_RST_TASK_WDT || r == ESP_RST_PANIC) {
    stopMet(FOUT, "FOUT: herstart na vastlopen. Typ x om te wissen");
  }
  Serial.println("Klaar. s = start, x = stop");
  laatste = millis();
}

void loop() {
  if (millis() - laatste < INTERVAL_MS) {
    delay(5);
    return;
  }
  laatste = millis();

  uint8_t status = thermokoppel.read();
  // Ruwe waarde 0 = 0 C of een kapotte datalijn. Op de hete kant altijd fout.
  bool meetfout = status != STATUS_OK || thermokoppel.getRawData() == 0;
  float t = thermokoppel.getCelsius();

  leesCommando(t, meetfout);

  if (toestand == AAN) {
    if (meetfout) {
      stopMet(FOUT, "FOUT: thermokoppel of module niet goed aangesloten. Peltier uit");
    } else if (t >= MAX_C) {
      stopMet(FOUT, "FOUT: hete kant te warm. Peltier uit");
    } else if (!startGecontroleerd && millis() - startTijd >= CONTROLE_MS) {
      startGecontroleerd = true;
      if (startTemp < DOEL_C - 5 && t - startTemp < MIN_STIJGING_C) {
        stopMet(FOUT, "FOUT: temperatuur stijgt niet, zit het thermokoppel vast? Peltier uit");
      }
    }
  }

  if (toestand == AAN) {
    float fout = DOEL_C - t;
    integraal = constrain(integraal + KI * fout * DT, 0.0f, MAX_DUTY);
    float gewenst = constrain(KP * fout + integraal, 0.0f, MAX_DUTY);
    zetDuty(min(gewenst, duty + MAX_STIJGING));  // omlaag mag direct
  }

  const char* naam = toestand == AAN ? "AAN" : toestand == FOUT ? "FOUT (x wist)" : "UIT";
  if (meetfout) Serial.printf("hete kant: meetfout   vermogen: %.0f%%   %s\n", duty * 100, naam);
  else          Serial.printf("hete kant: %.2f C   vermogen: %.0f%%   %s\n", t, duty * 100, naam);
}

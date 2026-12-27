// Peltier-temperatuur meten met MAX6675 + type K thermokoppel
// Board: ESP32-S3 N16R8
// Library: "MAX6675" van Rob Tillaart (0.3.x)
//
//   MAX6675   ESP32-S3
//   VCC       3V3   (niet 5V: dan komt er 5V op de SO-lijn)
//   GND       GND
//   SCK       GPIO12
//   SO        GPIO13
//   CS        GPIO10

#include <SPI.h>
#include <MAX6675.h>
#include <driver/gpio.h>

const int PIN_SCK = 12;
const int PIN_SO  = 13;
const int PIN_CS  = 10;

// Elke uitlezing start een nieuwe conversie (ca. 0,2 s).
// Vaker uitlezen dan elke 250 ms geeft dus oude waarden.
const uint32_t INTERVAL_MS = 500;

// Correctie in graden C, te bepalen met een referentiemeting.
const float OFFSET_C = 0.0;

// Demping: 1.0 = geen filter, lager = rustiger maar trager.
const float FILTER = 0.3;

MAX6675 thermokoppel(PIN_CS, &SPI);
float gefilterd = NAN;
uint32_t laatsteMeting = 0;

void setup() {
  Serial.begin(115200);
  delay(1000);

  SPI.begin(PIN_SCK, PIN_SO, -1, -1);
  // Pull-up op SO, zodat een losse module als fout herkend wordt.
  gpio_pullup_en((gpio_num_t)PIN_SO);

  thermokoppel.begin();
  thermokoppel.setOffset(OFFSET_C);
  laatsteMeting = millis();
}

void loop() {
  if (millis() - laatsteMeting < INTERVAL_MS) return;
  laatsteMeting = millis();

  uint8_t status = thermokoppel.read();

  if (status == STATUS_NO_COMMUNICATION) {
    Serial.println("FOUT: geen communicatie, controleer de bedrading");
    gefilterd = NAN;
    return;
  }
  if (status != STATUS_OK) {
    Serial.println("FOUT: thermokoppel zit los of is onderbroken");
    gefilterd = NAN;
    return;
  }
  // De MAX6675 kent geen negatieve temperaturen. Ruwe waarde 0 is dus
  // "0 graden of kouder", maar kan ook een SO-lijn zijn die laag blijft.
  if (thermokoppel.getRawData() == 0) {
    Serial.println("LET OP: 0 C of kouder (buiten bereik), of SO blijft laag");
    gefilterd = NAN;
    return;
  }

  float t = thermokoppel.getCelsius();
  gefilterd = isnan(gefilterd) ? t : gefilterd + FILTER * (t - gefilterd);
  Serial.printf("meting: %.2f C   gefilterd: %.2f C\n", t, gefilterd);
}

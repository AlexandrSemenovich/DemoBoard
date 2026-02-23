#include "config.h"

MicroDS3231 rtc;
GyverBME280 bme;
GFX1 TFT;

STRP2 strip;
MT16 matrix;

uint8_t dim = MATBIG_NUM;
uint8_t dims = VEC_NUM;

void initializeHardware() {
  pinMode(PIN_IR, INPUT);
  pinMode(PIN_BUTTON, INPUT_PULLUP);
  pinMode(PIN_MOVE, INPUT);
  pinMode(PIN_EXT_DIG_1, OUTPUT);
  pinMode(PIN_MOSFET, OUTPUT);
  pinMode(PIN_EXT_DIG_2, OUTPUT);
  pinMode(PIN_BEEP, OUTPUT);
  pinMode(PIN_GREEN, OUTPUT);
  pinMode(PIN_YELLOW, OUTPUT);
  pinMode(PIN_RED, OUTPUT);

  Wire.begin();
  Serial.begin(9600);
  Serial.println();
  Serial.println(F("Demo Start"));

  TFT.Init();
  TFT.Print("Demo Start", 20, 45, 2, Display_Color_White);

  if (!bme.begin(ADR_BME)) {
    Serial.println(F("Error in BME280!"));
  }

  digitalWrite(PIN_BEEP, HIGH);
  delay(1000);
  digitalWrite(PIN_BEEP, LOW);
}

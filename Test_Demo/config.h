// ******** Конфигурация аппаратуры учебного стенда **************************
#pragma once

#include <Arduino.h>
#include <eCOM.h>
#include <eGFX.h>
#include <eLED.h>
#include <Wire.h>
#include <microDS3231.h>
#include <GyverBME280.h>
// #include <IRLremote.h>

extern MicroDS3231 rtc;
extern GyverBME280 bme;
extern GFX1 TFT;

extern STRP2 strip;
extern MT16 matrix;

extern uint8_t dim;
extern uint8_t dims;

void initializeHardware();

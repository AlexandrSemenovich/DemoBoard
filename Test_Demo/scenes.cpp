#include "scenes.h"
#include "config.h"
#include <avr/pgmspace.h>

#ifndef ENABLE_DEVICE_SCENE
#define ENABLE_DEVICE_SCENE 0
#endif

#ifndef ENABLE_SOUND_SCENE
#define ENABLE_SOUND_SCENE 0
#endif

using SceneFn = void (*)();

namespace {
mData readPaletteColor(const mData* table, uint8_t index) {
  return static_cast<mData>(pgm_read_dword(&table[index]));
}

mData belarusFlagColor(uint16_t index, uint16_t redEnd, uint16_t whiteBand) {
  if (index < redEnd) {
    return mRed;
  }
  if (index < redEnd + whiteBand) {
    return mWhite;
  }
  return mGreen;
}

mData programmingBaseColor(uint16_t index, uint8_t phase) {
  switch ((index + phase) % 3) {
    case 0:
      return mBlue;
    case 1:
      return mTeal;
    default:
      return mGreen;
  }
}

void showStripBanner(PGM_P title, uint16_t accentColor) {
  char buffer[40];
  strncpy_P(buffer, title, sizeof(buffer) - 1);
  buffer[sizeof(buffer) - 1] = '\0';

  TFT.Intro2(accentColor);
  TFT.Print("LED-ДЕМО", 10, 15, 2, Display_Color_White);
  TFT.Print("АНИМАЦИЯ", 10, 43, 2, Display_Color_White);
  TFT.Print(buffer, 10, 73, 2, accentColor);
}

void fillStripSolid(mData color) {
  for (uint16_t i = 0; i < dims; i++) {
    strip.set(i, color);
  }
}


uint16_t valueToLedIndex(float value, float minValue, float maxValue) {
  if (dims == 0 || maxValue <= minValue) {
    return 0;
  }
  if (value < minValue) value = minValue;
  if (value > maxValue) value = maxValue;
  float normalized = (value - minValue) / (maxValue - minValue);
  return static_cast<uint16_t>(normalized * (dims - 1));
}

void renderStripMeter(uint16_t activeLed, mData activeColor, mData inactiveColor = mBlack) {
  if (dims == 0) {
    return;
  }
  if (activeLed >= dims) {
    activeLed = dims - 1;
  }
  for (uint16_t i = 0; i < dims; i++) {
    strip.set(i, (i <= activeLed) ? activeColor : inactiveColor);
  }
}

const mData kStartupPalette[] PROGMEM = {mRed, mOrange, mYellow, mGreen};
constexpr uint8_t kStartupPaletteLen = sizeof(kStartupPalette) / sizeof(kStartupPalette[0]);

const mData kStripPalette[] PROGMEM = {mRed, mOrange, mYellow, mGreen, mBlue, mMagenta};
constexpr uint8_t kStripPaletteLen = sizeof(kStripPalette) / sizeof(kStripPalette[0]);

const char kBannerWave[] PROGMEM = "Радуга-волна";
const char kBannerMirror[] PROGMEM = "Зеркальные бегуны";
const char kBannerSpark[] PROGMEM = "Искры идей";
const char kBannerBreath[] PROGMEM = "Тихое дыхание";
const char kBannerRiver[] PROGMEM = "Цифровая река";

void applyPaletteWave(uint16_t offset, const mData* palette, uint8_t paletteLen) {
  for (uint16_t i = 0; i < dims; i++) {
    strip.set(i, readPaletteColor(palette, (i + offset) % paletteLen));
  }
}

const SceneFn kScenes[] PROGMEM = {
    displayBelarusScene,
    runStartupLightShow,
    promoteProgrammingStudy,
    runStripDemo,
    showClockAndEnvironment,
#if ENABLE_DEVICE_SCENE
    promoteDeviceControl,
#endif
#if ENABLE_SOUND_SCENE
    showSoundVisualizer,
#endif
};

constexpr uint8_t kSceneCount = sizeof(kScenes) / sizeof(kScenes[0]);
}

void runDemoSequence() {
  for (uint8_t i = 0; i < kSceneCount; i++) {
    SceneFn fn = reinterpret_cast<SceneFn>(pgm_read_ptr(&kScenes[i]));
    fn();
  }
}

void displayBelarusScene() {
  TFT.fillScreen(Display_Color_Red);
  TFT.fillRect(0, 80, TFTX - 1, TFTY - 1, Display_Color_Green);
  TFT.Print("Я люблю", 12, 20, 3, Display_Color_White);
  TFT.Print("Беларусь", 12, 50, 3, Display_Color_White);
  digitalWrite(PIN_GREEN, HIGH);
  digitalWrite(PIN_RED, HIGH);

  if (dim > 0) {
    matrix.setBrightness(150);
    matrix.clear();
    matrix.show();
    delay(1);
  }

  if (dims > 0) {
    strip.setBrightness(150);
    strip.clear();
    strip.show();
    delay(1);

    const uint16_t redEnd = (dims * 2) / 3;
    uint16_t whiteBand = dims / 12;
    if (whiteBand == 0) {
      whiteBand = 1;
    }

    for (uint16_t i = 0; i < dims; i++) {
      strip.set(i, belarusFlagColor(i, redEnd, whiteBand));
      strip.show();
      delay(10);
    }

    uint16_t highlightWidth = dims / 15;
    if (highlightWidth == 0) {
      highlightWidth = 1;
    }

    for (uint8_t wave = 0; wave < 4; wave++) {
      for (uint16_t head = 0; head < dims + highlightWidth; head++) {
        for (uint16_t i = 0; i < dims; i++) {
          bool highlight = (i >= head && i < head + highlightWidth);
          strip.set(i, highlight ? mWhite : belarusFlagColor(i, redEnd, whiteBand));
        }
        strip.show();
        delay(18);
      }
    }

    strip.setBrightness(150);
  }

  if (dim > 0) {
    matrix.setBrightness(150);
    matrix.clear();
    matrix.show();
    delay(1);
    for (int i = (dim / 5); i < (dim - (dim / 5)); i++) {
      for (int j = 0; j < dim; j++) {
        if (j <= 1) matrix.set(i, j, mWhite);
        else if (i < (dim / 2) + 1) matrix.set(i, j, mRed);
        else matrix.set(i, j, mGreen);
        matrix.show();
        delay(1);
      }
    }
  }

  delay(2500);
  digitalWrite(PIN_GREEN, LOW);
  digitalWrite(PIN_RED, LOW);
}

void runStartupLightShow() {
  TFT.Intro1(0x6);
  TFT.Print("Стартап", 10, 19, 2, Display_Color_White);
  TFT.Print("БУДУЩИЙ", 10, 45, 3, Display_Color_Red);
  TFT.Print("ИНЖЕНЕР", 10, 75, 3, Display_Color_Red);
  TFT.Print("от Школы 30 г.Минска", 16, 110, 1, Display_Color_White);
  delay(300);
  for (int i = 0; i <= 2; i++) {
    digitalWrite(PIN_RED, HIGH);
    delay(100);
    digitalWrite(PIN_RED, LOW);
    digitalWrite(PIN_YELLOW, HIGH);
    delay(100);
    digitalWrite(PIN_YELLOW, LOW);
    digitalWrite(PIN_GREEN, HIGH);
    delay(100);
    digitalWrite(PIN_GREEN, LOW);
    delay(100);
  }
  for (int i = 0; i <= 3; i++) {
    digitalWrite(PIN_RED, HIGH);
    delay(100);
    digitalWrite(PIN_YELLOW, HIGH);
    delay(100);
    digitalWrite(PIN_GREEN, HIGH);
    delay(200);
    digitalWrite(PIN_GREEN, LOW);
    delay(100);
    digitalWrite(PIN_YELLOW, LOW);
    delay(100);
    digitalWrite(PIN_RED, LOW);
    delay(200);
  }

  if (dims > 0) {
    strip.setBrightness(160);

    for (uint8_t wave = 0; wave < 8; wave++) {
      for (uint16_t i = 0; i < dims; i++) {
        strip.set(i, readPaletteColor(kStartupPalette, (i + wave) % kStartupPaletteLen));
      }
      strip.show();
      delay(80);
    }

    long totalLeds = dims;
    for (uint16_t sparkle = 0; sparkle < dims; sparkle++) {
      uint16_t pos = static_cast<uint16_t>(random(totalLeds));
      strip.set(pos, mWhite);
      strip.show();
      delay(25);
      strip.set(pos, readPaletteColor(kStartupPalette, pos % kStartupPaletteLen));
    }

    strip.clear();
    strip.show();
  }
}

void promoteProgrammingStudy() {
  TFT.Intro2(Display_Color_Blue);
  TFT.Print("Изучай", 10, 25, 2, Display_Color_Green);
  TFT.Print("програм-", 10, 45, 2, Display_Color_Green);
  TFT.Print("мирование", 10, 65, 2, Display_Color_Green);
  TFT.Print("со Школой 30 г.Минска", 11, 110, 1, Display_Color_White);

  if (dim > 0) {
    matrix.setBrightness(100);
    matrix.clear();
    matrix.show();
    delay(1);
  }
  if (dims > 0) {
    strip.setBrightness(120);
    strip.clear();
    strip.show();
    delay(20);

    for (uint16_t i = 0; i < dims; i++) {
      strip.set(i, programmingBaseColor(i, 0));
    }
    strip.show();

    uint16_t highlightWidth = dims / 10;
    if (highlightWidth == 0) {
      highlightWidth = 1;
    }

    for (uint8_t pass = 0; pass < 3; pass++) {
      for (uint16_t head = 0; head < dims + highlightWidth; head++) {
        for (uint16_t i = 0; i < dims; i++) {
          bool highlight = (i >= head && i < head + highlightWidth);
          strip.set(i, highlight ? mWhite : programmingBaseColor(i, pass));
        }
        strip.show();
        delay(30);
      }
    }

    for (uint16_t pulse = 0; pulse < dims / 2; pulse++) {
      uint16_t pos = static_cast<uint16_t>(random(static_cast<long>(dims)));
      strip.set(pos, mMagenta);
      strip.show();
      delay(20);
      strip.set(pos, programmingBaseColor(pos, 1));
    }

    strip.clear();
    strip.show();
    delay(1);
  }
  if (dim > 0) {
    for (int i = 0; i < dim; i++) {
      matrix.set(i, i, mWhite);
      matrix.show();
      delay(1);
    }
    delay(1000);
    for (int i = 0; i < dim; i++) {
      for (int j = 0; j < i; j++) {
        matrix.set(i, j, mBlue);
        matrix.show();
        delay(1);
      }
    }
    delay(1000);
    for (int i = 0; i < dim; i++) {
      for (int j = i + 1; j < dim; j++) {
        matrix.set(i, j, mGreen);
        matrix.show();
        delay(1);
      }
    }
  }
}

void runStripDemo() {
  if (dims == 0) {
    return;
  }

  strip.setBrightness(150);
  strip.clear();
  strip.show();

  showStripBanner(kBannerWave, Display_Color_Magenta);
  for (uint16_t shift = 0; shift < dims * 3; shift++) {
    applyPaletteWave(shift, kStripPalette, kStripPaletteLen);
    strip.show();
    delay(35);
  }

  showStripBanner(kBannerMirror, Display_Color_Cyan);
  uint16_t tailLength = dims / 12;
  if (tailLength == 0) {
    tailLength = 1;
  }
  for (uint8_t lap = 0; lap < 3; lap++) {
    for (uint16_t head = 0; head < dims; head++) {
      strip.clear();
      for (uint16_t t = 0; t < tailLength && head >= t; t++) {
        strip.set(head - t, mWhite);
      }
      uint16_t mirrorHead = dims - 1 - head;
      for (uint16_t t = 0; t < tailLength && mirrorHead + t < dims; t++) {
        strip.set(mirrorHead + t, mBlue);
      }
      strip.show();
      delay(22);
    }
  }

  showStripBanner(kBannerSpark, Display_Color_Yellow);
  fillStripSolid(mBlack);
  strip.show();
  for (uint16_t sparkle = 0; sparkle < dims * 3; sparkle++) {
    uint16_t pos = static_cast<uint16_t>(random(static_cast<long>(dims)));
    strip.set(pos, readPaletteColor(kStripPalette, random(kStripPaletteLen)));
    if (pos > 0) strip.set(pos - 1, mWhite);
    if (pos + 1 < dims) strip.set(pos + 1, mWhite);
    strip.show();
    delay(35);
    strip.set(pos, mBlack);
    if (pos > 0) strip.set(pos - 1, mBlack);
    if (pos + 1 < dims) strip.set(pos + 1, mBlack);
  }

  showStripBanner(kBannerBreath, Display_Color_Cyan);
  fillStripSolid(mTeal);
  for (uint8_t cycle = 0; cycle < 3; cycle++) {
    for (uint8_t level = 40; level <= 150; level += 4) {
      strip.setBrightness(level);
      strip.show();
      delay(25);
    }
    for (int level = 150; level >= 40; level -= 4) {
      strip.setBrightness(level);
      strip.show();
      delay(25);
    }
  }

  showStripBanner(kBannerRiver, Display_Color_Blue);
  for (uint16_t wave = 0; wave < dims * 2; wave++) {
    for (uint16_t i = 0; i < dims; i++) {
      uint16_t mirrored = (i < dims / 2) ? i : (dims - 1 - i);
      bool crest = ((mirrored + wave) % 6) < 3;
      strip.set(i, crest ? mBlue : mWhite);
    }
    strip.show();
    delay(28);
  }

  strip.setBrightness(150);
  strip.clear();
  strip.show();
}

void promoteDeviceControl() {
  strip.clear();
  if (dims > 0) {
    renderStripMeter(dims - 1, mMagenta, mMagenta);
    strip.show();
  }
  delay(2000);
  matrix.setBrightness(20);
  matrix.fill(mMagenta);
  matrix.show();
  delay(1);
  TFT.Intro2(Display_Color_Magenta);
  TFT.Print("Управляй", 10, 20, 2, Display_Color_White);
  TFT.Print("своими", 10, 45, 2, Display_Color_White);
  TFT.Print("устройствами", 10, 70, 2, Display_Color_White);
  TFT.Print("со Школой 30 г.Минска", 11, 110, 1, Display_Color_White);
  delay(500);
  digitalWrite(PIN_MOSFET, HIGH);
  delay(4000);
  digitalWrite(PIN_MOSFET, LOW);

  if (dims > 0) {
    renderStripMeter(dims / 3, mBlue, mBlack);
    strip.show();
    delay(500);
  }

  matrix.fill(mBlue);
  matrix.show();
  delay(1);
  TFT.Intro2(Display_Color_Blue);
  TFT.Print("Получай", 15, 20, 2, Display_Color_White);
  TFT.Print("реальное", 15, 45, 2, Display_Color_White);
  TFT.Print("время", 15, 70, 2, Display_Color_White);
  TFT.Print("со Школой 30 г.Минска", 11, 110, 1, Display_Color_White);
  delay(2000);
}

void showClockAndEnvironment() {
  matrix.fill(mRed);
  matrix.show();
  delay(1);

  TFT.fillScreen(Display_Color_Red);
  char dt[15];
  rtc.getTimeChar(dt);
  dt[5] = '\0';
  TFT.Print(dt, 33, 40, 3, Display_Color_White);
  rtc.getDateChar(dt);
  TFT.Print(dt, 20, 70, 2, Display_Color_White);
  Serial.println(dt);
  delay(2000);

  uint8_t minuteValue = rtc.getMinutes();
  if (dims > 0) {
    renderStripMeter(valueToLedIndex(minuteValue, 0, 59), mWhite, mBlack);
    strip.show();
  }

  matrix.fill(mWhite);
  matrix.show();
  delay(1);
  TFT.Intro2(0x2965);
  TFT.Print("Исследуй", 10, 20, 2, Display_Color_White);
  TFT.Print("окружающую", 10, 45, 2, Display_Color_White);
  TFT.Print("среду", 10, 70, 2, Display_Color_White);
  TFT.Print("со Школой 30 г.Минска", 11, 110, 1, Display_Color_Green);
  delay(2000);
  TFT.fillScreen(Display_Color_Cyan);
  matrix.fill(mTeal);
  matrix.show();
  delay(1);

  TFT.Print("Температура", 15, 30, 2, Display_Color_Black);
  if (dims > 0) {
    renderStripMeter(valueToLedIndex(bme.readTemperature(), -20, 40), mRed, mBlue);
    strip.show();
  }
  TFT.Print(bme.readTemperature(), 22, 60, 3, Display_Color_Black, 4, 1);
  TFT.Print("o", 106, 52, 2, Display_Color_Black);
  TFT.Print("C", 120, 60, 3, Display_Color_Black);
  delay(2000);
  TFT.fillScreen(Display_Color_Cyan);
  TFT.Print("Влажность", 22, 30, 2, Display_Color_Blue);
  if (dims > 0) {
    renderStripMeter(valueToLedIndex(bme.readHumidity(), 0, 100), mBlue, mBlack);
    strip.show();
  }
  TFT.Print(bme.readHumidity(), 25, 60, 3, Display_Color_Blue, 4, 1);
  TFT.Print("%", 112, 60, 3, Display_Color_Blue);
  delay(2000);
  TFT.fillScreen(Display_Color_Cyan);
  TFT.Print("Атм.давление", 10, 30, 2, Display_Color_Blue);
  if (dims > 0) {
    renderStripMeter(valueToLedIndex(bme.readPressure(), 95000, 105000), mYellow, mBlack);
    strip.show();
  }
  TFT.Print(bme.readPressure(), 1, 60, 3, Display_Color_Blue, 6, 0);
  TFT.Print("Pa", 115, 60, 3, Display_Color_Blue);
  delay(2000);
  TFT.fillScreen(Display_Color_Cyan);
  TFT.Print("Освещенность", 6, 20, 2, Display_Color_Blue);
  TFT.Print("около", 6, 50, 2, Display_Color_Blue);
  double l = double(analogRead(PIN_DARK));
  int j = int(l * l * 0.0027 - 0.8 * l) / 10 * 10;
  if (j < 0) j = 0;
  if (dims > 0) {
    renderStripMeter(valueToLedIndex(j, 0, 1000), mGreen, mBlack);
    strip.show();
  }
  TFT.Print(j, 15, 70, 3, Display_Color_Blue);
  TFT.Print("Lux", 75, 70, 3, Display_Color_Blue);
  TFT.Print(analogRead(PIN_DARK), 105, 110, 2, Display_Color_Blue);
  delay(2000);
}

void showSoundVisualizer() {
  TFT.Intro2(Display_Color_Red);
  matrix.fill(mRed);
  matrix.show();
  delay(1);
  TFT.Print("Строй", 10, 20, 2, Display_Color_White);
  TFT.Print("графики", 10, 45, 2, Display_Color_White);
  TFT.Print("громкости", 10, 70, 2, Display_Color_White);
  TFT.Print("со Школой 30 г.Минска", 11, 110, 1, Display_Color_Green);
  delay(2000);
  for (int k = 1; k <= 4; k++) {
    uint32_t s = 5 * analogRead(PIN_EXT_ANALOG);
    uint16_t nnold = s * 8 * 1.5 / 1023;
    if (s > 1023) s = 1023;
    if (nnold > 8) nnold = 8;
    uint16_t posnew = 0;
    uint16_t posold = TFTY - 1 - static_cast<uint16_t>(s * TFTY / 1024);
    TFT.fillScreen(Display_Color_White);
    if (k % 2 != 0)
      TFT.Print("Говори", 10, 10, 2, Display_Color_Red);
    else
      TFT.Print("Говори", 10, 10, 2, Display_Color_Blue);
    TFT.drawLine(1, TFTY - 1, TFTX - 1, TFTY - 1, Display_Color_Red);
    TFT.drawLine(1, 1, 1, TFTY - 1, Display_Color_Red);
    uint32_t ss = 0;
    for (uint16_t i = 3; i <= TFTX - 5; i += 3) {
      s = 0;
      for (int l = 1; l <= 5; l++) {
        s += 5 * analogRead(PIN_EXT_ANALOG);
      }
      s = s / 5;
      if (s > 1023) s = 1023;
      if (ss < s) ss = s;

      uint16_t nn = ss * dim * 1.5 / 1023;
      if (nn > dim) nn = dim;
      if (nn < nnold) nn = (nn + nnold) / 2;
      nnold = nn;
      if (i % 3 == 0) {
        matrix.clear();
        for (int ii = 1; ii <= nn; ii++) {
          for (int jj = 0; jj <= dim - 1; jj++) {
            if (ii <= static_cast<uint8_t>(dim / 3)) matrix.set(dim - ii, jj, mGreen);
            else if (ii <= static_cast<uint8_t>(dim / 2)) matrix.set(dim - ii, jj, mYellow);
            else matrix.set(dim - ii, jj, mRed);
          }
        }
        matrix.setBrightness(100);
        matrix.show();
        delay(1);
        ss = 0;
      }
      posnew = TFTY - 1 - static_cast<uint16_t>(s * TFTY / 1024);
      if (k % 2 != 0) {
        TFT.drawLine(i + 2, posold, i + 3, posnew, Display_Color_Blue);
      } else {
        TFT.drawLine(i + 2, posnew, i + 2, TFTY - 2, Display_Color_Red);
        TFT.drawLine(i + 3, posnew, i + 3, TFTY - 2, Display_Color_Red);
      }
      posold = posnew;
      delay(70);
    }
  }
}

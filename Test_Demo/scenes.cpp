#include "scenes.h"
#include "config.h"

void runDemoSequence() {
  //displayBelarusScene();
  //runStartupLightShow();
  //promoteProgrammingStudy();
  runStripDemo();
  //promoteDeviceControl();
  //showClockAndEnvironment();
  //showSoundVisualizer();
}

namespace {
void showStripBanner(const __FlashStringHelper* title, uint16_t accentColor) {
  TFT.fillScreen(Display_Color_Black);
  TFT.Print("LED DEMO", 6, 6, 1, accentColor);
  TFT.Print(title, 6, 36, 2, accentColor);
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
    for (uint8_t i = dims - 1; i >= 1; i--) {
      if (i > dims / 3) strip.set(0, mRed);
      else strip.set(0, mGreen);
      strip.show();
      delay(20);
      for (uint8_t j = 1; j <= i; j++) {
        if (i != 1) strip.set(j - 1, mBlack);
        if (i > dims / 4) strip.set(j, mRed);
        else strip.set(j, mGreen);
        strip.show();
        delay(20);
      }
    }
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
    strip.setBrightness(100);
    strip.clear();
    strip.show();
    delay(20);
    for (int i = 0; i <= 11; i++) {
      strip.set(i, mWhite);
    }
    strip.show();
    for (int d = 0; d <= 4; d++) {
      for (int i = 0; i <= 11; i++) {
        strip.set(i, mBlue);
        strip.set(i - 1, mWhite);
        delay(50);
        strip.show();
        delay(1);
      }
      for (int j = 11; j >= 0; j--) {
        strip.set(j, mBlue);
        strip.set(j + 1, mWhite);
        delay(50);
        strip.show();
        delay(1);
      }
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

  static const mData mColors[] = {mRed, mOrange, mYellow, mGreen, mBlue, mMagenta};
  strip.setBrightness(150);
  strip.clear();
  strip.show();

  showStripBanner(F("Радуга"), Display_Color_Magenta);
  for (uint8_t wave = 0; wave < 4; wave++) {
    for (uint8_t i = 0; i < dims; i++) {
      strip.set(i, mColors[(i + wave) % (sizeof(mColors) / sizeof(mColors[0]))]);
      strip.show();
      delay(20);
    }
  }

  showStripBanner(F("Двойные бегуны"), Display_Color_Cyan);
  for (uint8_t lap = 0; lap < 3; lap++) {
    for (uint8_t head = 0; head < dims; head++) {
      strip.clear();
      strip.set(head, mWhite);
      if (head < dims) {
        strip.set(dims - 1 - head, mBlue);
      }
      strip.show();
      delay(18);
    }
  }

  showStripBanner(F("Свечение"), Display_Color_Yellow);
  for (uint8_t sparkle = 0; sparkle < 30; sparkle++) {
    uint8_t pos = random(dims);
    strip.set(pos, mColors[random(sizeof(mColors) / sizeof(mColors[0]))]);
    strip.show();
    delay(40);
    strip.set(pos, mBlack);
  }

  showStripBanner(F("Дыхание"), Display_Color_Cyan);
  for (uint8_t cycle = 0; cycle < 3; cycle++) {
    for (uint8_t level = 40; level <= 150; level += 5) {
      strip.setBrightness(level);
      for (uint8_t i = 0; i < dims; i++) {
        strip.set(i, mTeal);
      }
      strip.show();
      delay(25);
    }
    for (int level = 150; level >= 40; level -= 5) {
      strip.setBrightness(level);
      for (uint8_t i = 0; i < dims; i++) {
        strip.set(i, mTeal);
      }
      strip.show();
      delay(25);
    }
  }

  strip.setBrightness(150);
  strip.clear();
  strip.show();
}

void promoteDeviceControl() {
  strip.clear();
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
  TFT.Print(bme.readTemperature(), 22, 60, 3, Display_Color_Black, 4, 1);
  TFT.Print("o", 106, 52, 2, Display_Color_Black);
  TFT.Print("C", 120, 60, 3, Display_Color_Black);
  delay(2000);
  TFT.fillScreen(Display_Color_Cyan);
  TFT.Print("Влажность", 22, 30, 2, Display_Color_Blue);
  TFT.Print(bme.readHumidity(), 25, 60, 3, Display_Color_Blue, 4, 1);
  TFT.Print("%", 112, 60, 3, Display_Color_Blue);
  delay(2000);
  TFT.fillScreen(Display_Color_Cyan);
  TFT.Print("Атм.давление", 10, 30, 2, Display_Color_Blue);
  TFT.Print(bme.readPressure(), 1, 60, 3, Display_Color_Blue, 6, 0);
  TFT.Print("Pa", 115, 60, 3, Display_Color_Blue);
  delay(2000);
  TFT.fillScreen(Display_Color_Cyan);
  TFT.Print("Освещенность", 6, 20, 2, Display_Color_Blue);
  TFT.Print("около", 6, 50, 2, Display_Color_Blue);
  double l = double(analogRead(PIN_DARK));
  int j = int(l * l * 0.0027 - 0.8 * l) / 10 * 10;
  if (j < 0) j = 0;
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

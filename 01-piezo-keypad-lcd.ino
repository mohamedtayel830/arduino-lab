#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Keypad.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

// Keypad
const byte ROWS = 4;
const byte COLS = 4;

char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};

byte rowPins[ROWS] = {2, 4, 3, 5};
byte colPins[COLS] = {6, 7, 8, 9};

Keypad keypad = Keypad(
  makeKeymap(keys), rowPins, colPins, ROWS, COLS
);

const int piezoPin = A2;

int piezoLimit = 100;
int piezoReading = 0;
int sensitivity = 20;

String inputLimit = "";
bool editing = false;

unsigned long lastDisplay = 0;

void setup() {

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("PIEZO SENSOR");

  lcd.setCursor(0, 1);
  lcd.print("Starting...");

  delay(2000);
  lcd.clear();
}

void loop() {

  // Fast sampling
  int maxValue = 0;
  int minValue = 1023;

  unsigned long startTime = millis();

  while (millis() - startTime < 50) {

    int value = analogRead(piezoPin);

    if (value > maxValue)
      maxValue = value;

    if (value < minValue)
      minValue = value;
  }

  // Calculate and amplify
  int difference = maxValue - minValue;

  piezoReading = difference * sensitivity;

  piezoReading = constrain(piezoReading, 0, 1023);

  // Keypad
  char key = keypad.getKey();

  if (key) {

    if (key >= '0' && key <= '9') {

      if (inputLimit.length() < 4)
        inputLimit += key;

      editing = true;
      showLimitInput();
    }

    else if (key == '*') {

      inputLimit = "";
      editing = true;
      showLimitInput();
    }

    else if (key == '#') {

      if (inputLimit.length() > 0) {

        int newLimit = inputLimit.toInt();

        if (newLimit >= 1 && newLimit <= 1023)
          piezoLimit = newLimit;
      }

      inputLimit = "";
      editing = false;
      lcd.clear();
    }
  }

  // LCD Display
  if (!editing && millis() - lastDisplay >= 100) {

    lastDisplay = millis();

    lcd.setCursor(0, 0);
    lcd.print("Piezo: ");
    lcd.print(piezoReading);
    lcd.print("    ");

    lcd.setCursor(0, 1);
    lcd.print("Limit: ");
    lcd.print(piezoLimit);
    lcd.print("    ");

    if (piezoReading >= piezoLimit) {
      lcd.setCursor(12, 0);
      lcd.print("HIT!");
    }
  }
}

void showLimitInput() {

  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("New Limit:");

  lcd.setCursor(0, 1);
  lcd.print(inputLimit);
}
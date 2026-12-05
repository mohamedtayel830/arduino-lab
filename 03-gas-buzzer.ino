#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Keypad.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

// Pins
const int gasPin = A0;
const int ledPin = 0;
const int buzzerPin = 10;

// Keypad
const byte ROWS = 4;
const byte COLS = 4;

char keys[ROWS][COLS] = {
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
};

// ترتيب الصفوف حسب الصورة
byte rowPins[ROWS] = {2, 4, 3, 5};
byte colPins[COLS] = {6, 7, 8, 9};

Keypad keypad = Keypad(
  makeKeymap(keys),
  rowPins,
  colPins,
  ROWS,
  COLS
);

// Gas settings
int gasLimit = 400;
String enteredLimit = "";

void setup() {

  pinMode(ledPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);

  digitalWrite(ledPin, LOW);
  digitalWrite(buzzerPin, LOW);

  lcd.init();
  lcd.backlight();

  // Welcome screen
  lcd.setCursor(0, 0);
  lcd.print("Dr.Eng.Prof.");

  lcd.setCursor(0, 1);
  lcd.print("Mohsen");

  delay(3000);
  lcd.clear();
}

void loop() {

  int gasValue = analogRead(gasPin);

  char key = keypad.getKey();

  // Enter numbers
  if (key >= '0' && key <= '9') {

    if (enteredLimit.length() < 4) {
      enteredLimit += key;
    }
  }

  // Clear entered number
  if (key == '*') {
    enteredLimit = "";
  }

  // Save new limit
  if (key == '#') {

    if (enteredLimit.length() > 0) {
      int newLimit = enteredLimit.toInt();

      if (newLimit >= 1 && newLimit <= 1023) {
        gasLimit = newLimit;
      }

      enteredLimit = "";
    }
  }

  // Gas alarm
  bool alarm = (gasValue >= gasLimit);

  digitalWrite(ledPin, alarm ? HIGH : LOW);
  digitalWrite(buzzerPin, alarm ? HIGH : LOW);

  // LCD display
  lcd.setCursor(0, 0);
  lcd.print("Gas:");
  lcd.print(gasValue);
  lcd.print("       ");

  lcd.setCursor(0, 1);

  if (enteredLimit.length() > 0) {
    lcd.print("New Limit:");
    lcd.print(enteredLimit);
    lcd.print("    ");
  }
  else {
    lcd.print("Limit:");
    lcd.print(gasLimit);
    lcd.print("       ");
  }

  delay(100);
}
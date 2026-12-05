#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Keypad.h>

// LCD
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Sensor and outputs
const int gasPin = A0;
const int ledPin = 0;
const int relayPin = 10;

// Relay is Active LOW
const int RELAY_ON = LOW;
const int RELAY_OFF = HIGH;

// Keypad
const byte ROWS = 4;
const byte COLS = 4;

char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};

// Same keypad wiring
byte rowPins[ROWS] = {2, 4, 3, 5};
byte colPins[COLS] = {6, 7, 8, 9};

Keypad keypad = Keypad(
  makeKeymap(keys),
  rowPins,
  colPins,
  ROWS,
  COLS
);

// Gas threshold
int gasLimit = 400;
String enteredLimit = "";

void setup() {

  pinMode(ledPin, OUTPUT);
  pinMode(relayPin, OUTPUT);

  digitalWrite(ledPin, LOW);
  digitalWrite(relayPin, RELAY_OFF);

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

  // Enter threshold
  if (key >= '0' && key <= '9') {

    if (enteredLimit.length() < 4) {
      enteredLimit += key;
    }
  }

  // Clear input
  else if (key == '*') {

    enteredLimit = "";
  }

  // Save threshold
  else if (key == '#') {

    if (enteredLimit.length() > 0) {

      int newLimit = enteredLimit.toInt();

      if (newLimit >= 1 && newLimit <= 1023) {
        gasLimit = newLimit;
      }

      enteredLimit = "";
    }
  }

  // Gas control
  bool gasDetected = (gasValue >= gasLimit);

  if (gasDetected) {

    digitalWrite(relayPin, RELAY_ON);
    digitalWrite(ledPin, HIGH);

  } else {

    digitalWrite(relayPin, RELAY_OFF);
    digitalWrite(ledPin, LOW);
  }

  // LCD line 1
  lcd.setCursor(0, 0);
  lcd.print("Gas:");
  lcd.print(gasValue);
  lcd.print("       ");

  // LCD line 2
  lcd.setCursor(0, 1);

  if (enteredLimit.length() > 0) {

    lcd.print("New Limit:");
    lcd.print(enteredLimit);
    lcd.print("    ");

  } else {

    lcd.print("Limit:");
    lcd.print(gasLimit);
    lcd.print("       ");
  }

  delay(100);
}
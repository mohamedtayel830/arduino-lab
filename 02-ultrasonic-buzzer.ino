#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Keypad.h>

// LCD
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Ultrasonic Sensor
const int trigPin = 13;
const int echoPin = 12;

// Outputs
const int buzzerPin = 10;
const int ledPin = 11;

// Keypad
const byte ROWS = 4;
const byte COLS = 4;

char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};

byte rowPins[ROWS] = {2, 3, 4, 5};
byte colPins[COLS] = {6, 7, 8, 9};

Keypad keypad = Keypad(
  makeKeymap(keys),
  rowPins,
  colPins,
  ROWS,
  COLS
);

// Distance settings
int limitDistance = 20;
String inputValue = "";

float distance;

// Measure distance
float readDistance() {

  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 30000);

  if (duration == 0) {
    return -1;
  }

  return duration * 0.0343 / 2;
}

void setup() {

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  pinMode(buzzerPin, OUTPUT);
  pinMode(ledPin, OUTPUT);

  digitalWrite(buzzerPin, LOW);
  digitalWrite(ledPin, LOW);

  lcd.init();
  lcd.backlight();

  // Welcome Screen
  lcd.setCursor(0, 0);
  lcd.print("Dr.Eng.Prof.");

  lcd.setCursor(0, 1);
  lcd.print("Mohsen");

  delay(3000);

  lcd.clear();
}

void loop() {

  // Read Keypad
  char key = keypad.getKey();

  if (key) {

    // Enter numbers
    if (key >= '0' && key <= '9') {

      if (inputValue.length() < 3) {
        inputValue += key;
      }
    }

    // Confirm distance
    if (key == '#') {

      if (inputValue.length() > 0) {

        int newLimit = inputValue.toInt();

        if (newLimit >= 2 && newLimit <= 400) {
          limitDistance = newLimit;
        }

        inputValue = "";
      }
    }

    // Clear input
    if (key == '*') {
      inputValue = "";
    }
  }

  // Measure Distance
  distance = readDistance();

  // LCD Display
  lcd.setCursor(0, 0);
  lcd.print("Distance:       ");

  lcd.setCursor(10, 0);

  if (distance < 0) {
    lcd.print("---");
  }
  else {
    lcd.print((int)distance);
    lcd.print("cm");
  }

  // Display Limit
  lcd.setCursor(0, 1);

  if (inputValue.length() > 0) {

    lcd.print("New Limit: ");
    lcd.print(inputValue);
    lcd.print("   ");

  }
  else {

    lcd.print("Limit: ");
    lcd.print(limitDistance);
    lcd.print(" cm     ");
  }

  // Alarm Control
  if (distance >= 0 && distance <= limitDistance) {

    digitalWrite(ledPin, HIGH);
    digitalWrite(buzzerPin, HIGH);

  }
  else {

    digitalWrite(ledPin, LOW);
    digitalWrite(buzzerPin, LOW);
  }

  delay(200);
}
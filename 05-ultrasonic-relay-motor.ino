#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Keypad.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

// Ultrasonic
const int trigPin = 13;
const int echoPin = 12;

// Relay and LED
const int relayPin = 10;
const int ledPin = 11;

// Relay settings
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

byte rowPins[ROWS] = {2, 4, 3, 5};
byte colPins[COLS] = {6, 7, 8, 9};

Keypad keypad = Keypad(
  makeKeymap(keys), rowPins, colPins, ROWS, COLS
);

// Distance settings
int distanceLimit = 20;
String enteredLimit = "";

// Read distance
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

  float distance = duration * 0.0343 / 2;

  return distance;
}

void setup() {

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  pinMode(relayPin, OUTPUT);
  pinMode(ledPin, OUTPUT);

  digitalWrite(relayPin, RELAY_OFF);
  digitalWrite(ledPin, LOW);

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

  float distance = readDistance();

  char key = keypad.getKey();

  // Enter new distance limit
  if (key >= '0' && key <= '9') {

    if (enteredLimit.length() < 3) {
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

      if (newLimit >= 1 && newLimit <= 400) {
        distanceLimit = newLimit;
      }

      enteredLimit = "";
    }
  }

  // Motor and LED control
  bool objectNear =
    (distance > 0 && distance <= distanceLimit);

  if (objectNear) {

    digitalWrite(relayPin, RELAY_ON);
    digitalWrite(ledPin, HIGH);

  } else {

    digitalWrite(relayPin, RELAY_OFF);
    digitalWrite(ledPin, LOW);
  }

  // LCD first line
  lcd.setCursor(0, 0);
  lcd.print("Distance:");

  if (distance < 0) {
    lcd.print("---");
  } else {
    lcd.print((int)distance);
    lcd.print("cm");
  }

  lcd.print("    ");

  // LCD second line
  lcd.setCursor(0, 1);

  if (enteredLimit.length() > 0) {

    lcd.print("New Limit:");
    lcd.print(enteredLimit);
    lcd.print("    ");

  } else {

    lcd.print("Limit:");
    lcd.print(distanceLimit);
    lcd.print("cm       ");
  }

  delay(100);
}
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Keypad.h>

// إعداد الشاشة (لو الشاشة منورتش أو مطلعتش كلام جرب تغير 0x27 إلى 0x3F)
LiquidCrystal_I2C lcd(0x27, 16, 2);

// تعريف البنات
const int buzzerPin = 10;
const int ledPin = 11;
const int sensorPin = A3;

// إعدادات الكيباد 4x4 من بن 2 إلى 9
const byte ROWS = 4; 
const byte COLS = 4; 
char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};
byte rowPins[ROWS] = {2, 3, 4, 5}; // صفوف الكيباد
byte colPins[COLS] = {6, 7, 8, 9}; // أعمدة الكيباد

Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

// متغيرات درجة الحرارة والليمت (الحد الأقصى)
float tempLimit = 35.0; // قيمة مبدئية لليمت
String inputLimit = "";
bool settingMode = false;

void setup() {
  pinMode(buzzerPin, OUTPUT);
  pinMode(ledPin, OUTPUT);

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("Temp Alarm Sys");
  delay(1500);
  lcd.clear();
}

void loop() {
  // 1. قراءة حساس الحرارة (LM35)
  int analogValue = analogRead(sensorPin);
  float voltage = analogValue * (5.0 / 1024.0);
  float currentTemp = voltage * 100.0; // تحويل الفولت لدرجة مئوية

  // 2. قراءة الكيباد لتغيير الليمت
  char key = keypad.getKey();

  if (key) {
    // اضغط على نجمة (*) للدخول في وضع تعديل الليمت
    if (key == '*') {
      settingMode = true;
      inputLimit = "";
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("New Limit:");
      lcd.setCursor(0, 1);
      lcd.print("Press # to Save");
      delay(1000);
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("New Limit: ");
    }
    // إدخال الأرقام أثناء وضع التعديل
    else if (settingMode && isDigit(key)) {
      inputLimit += key;
      lcd.setCursor(11, 0);
      lcd.print(inputLimit);
    }
    // اضغط على شباك (#) لحفظ الليمت الجديد
    else if (settingMode && key == '#') {
      if (inputLimit.length() > 0) {
        tempLimit = inputLimit.toFloat();
      }
      settingMode = false;
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Saved Limit:");
      lcd.print(tempLimit);
      delay(1000);
      lcd.clear();
    }
  }

  // 3. عرض البيانات على الشاشة في الوضع الطبيعي
  if (!settingMode) {
    lcd.setCursor(0, 0);
    lcd.print("Temp: ");
    lcd.print(currentTemp, 1);
    lcd.print(" C   ");

    lcd.setCursor(0, 1);
    lcd.print("Limit: ");
    lcd.print(tempLimit, 1);
    lcd.print(" C  ");

    // 4. تشغيل الإنذار (السارينة والليد) لو الحرارة عدت الليمت
    if (currentTemp >= tempLimit) {
      digitalWrite(ledPin, HIGH);
      tone(buzzerPin, 1000); // صوت سارينة تردد 1000Hz
      delay(150);
      digitalWrite(ledPin, LOW);
      tone(buzzerPin, 1500); // تردد أعلى لعمل تأثير السارينة
      delay(150);
    } else {
      digitalWrite(ledPin, LOW);
      noTone(buzzerPin); // إيقاف الصوت
    }
  }
}
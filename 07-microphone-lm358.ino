const int micPin = A0;     // خرج المكبر على A0
const int ledPin = 11;     // ليد اختياري لبيان مستوى الصوت
const int buzzerPin = 10;  // بزر اختياري للتنبيه

int soundThreshold = 120;  // حد حساسية الصوت (عدّله حسب مستوى صوتك والضوضاء)

void setup() {
  Serial.begin(9600);
  pinMode(ledPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);
}

void loop() {
  unsigned long startMillis = millis();
  unsigned int signalMax = 0;
  unsigned int signalMin = 1024;

  // أخذ عينات لمدة 50 مللي ثانية لحساب فرق القمة للقاع (Peak-to-Peak)
  while (millis() - startMillis < 50) {
    int sample = analogRead(micPin);
    if (sample < 1024) {
      if (sample > signalMax) signalMax = sample;
      if (sample < signalMin) signalMin = sample;
    }
  }

  unsigned int peakToPeak = signalMax - signalMin;

  Serial.print("Peak-to-Peak: ");
  Serial.println(peakToPeak);

  if (peakToPeak > soundThreshold) {
    digitalWrite(ledPin, HIGH);
    tone(buzzerPin, 1200, 100);
  } else {
    digitalWrite(ledPin, LOW);
    noTone(buzzerPin);
  }
{
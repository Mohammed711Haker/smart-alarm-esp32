#include <Arduino.h>
#include <DHTesp.h>

#define DHTPIN 4
#define BUZZER_PIN 15

DHTesp dht;
float tempThreshold = 32.0; 
float humThreshold = 70.0;

void setup() {
  Serial.begin(115200);
  dht.setup(DHTPIN, DHTesp::DHT22); 
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW); // التأكد من إطفائه في البداية
  Serial.println("System Started...");
}

void loop() {
  delay(dht.getMinimumSamplingPeriod()); 
  float h = dht.getHumidity();
  float t = dht.getTemperature();

  if (dht.getStatus() != DHTesp::ERROR_NONE) {
    Serial.println("Error reading DHT22 sensor!");
    delay(2000);
    return; 
  }

  Serial.print("Humidity: "); Serial.print(h); Serial.print("% | Temp: "); Serial.print(t); Serial.println("°C");

  // تشغيل الإنذار بصوت متقطع (Beep) ليكون أقوى
  if (t > tempThreshold || h > humThreshold) {
    Serial.println("ALARM! High Temp/Humidity!");
    tone(BUZZER_PIN, 1000); // إصدار نغمة بتردد 1000 هرتز
    delay(500);             // لمدة نصف ثانية
    noTone(BUZZER_PIN);     // إيقاف الصوت
    delay(500);             // انتظار نصف ثانية (صوت متقطع)
  } else {
    noTone(BUZZER_PIN);     // التأكد من إيقاف الصوت إذا كانت الأمور طبيعية
  }
}
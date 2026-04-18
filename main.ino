/*************************************************
 * Multi-Zone Intrusion Detection System
 * Author: Nandini Rana
 * Board: ESP32
 *************************************************/

// Blynk Credentials (Replace before use)
#define BLYNK_TEMPLATE_ID "YOUR_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME "YOUR_TEMPLATE_NAME"
#define BLYNK_AUTH_TOKEN "YOUR_AUTH_TOKEN"

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <ESP32Servo.h>

// WiFi Credentials (Replace before use)
char ssid[] = "YOUR_WIFI";
char pass[] = "YOUR_PASSWORD";

// Pin Definitions
#define trigPin 5
#define echoPin 18
#define pirPin 4

#define LED1 14
#define LED2 12
#define LED3 26
#define LED4 27

#define buzzer 25

// Servo Object
Servo myServo;

// Variables
long duration;
int distance;

unsigned long lastAlertTime = 0;
unsigned long ledOnTime = 0;

bool ledActive = false;

// Setup Function
void setup() {
  Serial.begin(9600);

  // Connect to Blynk
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  // Output Pins
  pinMode(LED1, OUTPUT);
  pinMode(LED2, OUTPUT);
  pinMode(LED3, OUTPUT);
  pinMode(LED4, OUTPUT);
  pinMode(buzzer, OUTPUT);

  // Input Pins
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(pirPin, INPUT);

  // Attach Servo
  myServo.attach(13, 500, 2400);
}

// Main Loop
void loop() {
  Blynk.run();

  if (!Blynk.connected()) {
    Blynk.connect();
  }

  // Forward scan
  for (int angle = 10; angle <= 170; angle += 2) {
    scan(angle);
  }

  // Reverse scan
  for (int angle = 170; angle >= 10; angle -= 2) {
    scan(angle);
  }
}

// Scan Function
void scan(int angle) {

  myServo.write(angle);
  delay(120);

  // Trigger Ultrasonic
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH, 30000);
  if (duration == 0) return;

  distance = duration * 0.034 / 2;

  int pirState = digitalRead(pirPin);

  // Serial Output
  Serial.print("Angle: ");
  Serial.print(angle);
  Serial.print(" | Distance: ");
  Serial.print(distance);
  Serial.print(" cm | PIR: ");
  Serial.println(pirState);

  // Intrusion Detection Logic
  if (pirState == HIGH && distance >= 5 && distance <= 15 && millis() - lastAlertTime > 3000) {

    digitalWrite(buzzer, HIGH);

    if (angle < 45) {
      digitalWrite(LED1, HIGH);
      Blynk.logEvent("intrusion_alert", "Zone 1 Intrusion");
    }
    else if (angle < 90) {
      digitalWrite(LED2, HIGH);
      Blynk.logEvent("intrusion_alert", "Zone 2 Intrusion");
    }
    else if (angle < 135) {
      digitalWrite(LED3, HIGH);
      Blynk.logEvent("intrusion_alert", "Zone 3 Intrusion");
    }
    else {
      digitalWrite(LED4, HIGH);
      Blynk.logEvent("intrusion_alert", "Zone 4 Intrusion");
    }

    ledOnTime = millis();
    ledActive = true;
    lastAlertTime = millis();
  }

  // Reset LEDs & Buzzer
  if (ledActive && millis() - ledOnTime > 1500) {
    digitalWrite(LED1, LOW);
    digitalWrite(LED2, LOW);
    digitalWrite(LED3, LOW);
    digitalWrite(LED4, LOW);
    digitalWrite(buzzer, LOW);
    ledActive = false;
  }
}

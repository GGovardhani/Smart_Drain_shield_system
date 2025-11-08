// --- Blynk Template Info (must be at the very top) ---
#define BLYNK_TEMPLATE_ID "TMPL3sMkISMXY"
#define BLYNK_TEMPLATE_NAME "drainagesystem"
#define BLYNK_AUTH_TOKEN "jCxsGqU3xR09ClM_DSCT7Akf0MgPmbIv"

// --- Libraries ---
#include <ESP32Servo.h>
#include <WiFi.h>
#include <BlynkSimpleEsp32.h>

// --- Wi-Fi Credentials ---
char auth[] = BLYNK_AUTH_TOKEN;
char ssid[] = "G";          // your Wi-Fi name
char pass[] = "56565656";   // your Wi-Fi password

// --- Pin Definitions ---
#define IR_PIN 19
#define BUZZER 27
#define SERVO_PIN 14
#define TRIG 5
#define ECHO 18

Servo myServo;
long duration;
int distance;
int threshold = 3;       // Trigger when water comes within 3 cm
bool alertSent = false;  // Prevent repeated notifications
bool servoOpen = false;  // Track servo state

void setup() {
  Serial.begin(9600);

  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  pinMode(IR_PIN, INPUT);
  pinMode(BUZZER, OUTPUT);

  myServo.attach(SERVO_PIN);
  myServo.write(0);

  Serial.println("Connecting to Wi-Fi and Blynk...");
  Blynk.begin(auth, ssid, pass);
  Serial.println("System Ready!");
}

void loop() {
  Blynk.run();

  // --- Ultrasonic Distance ---
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);

  duration = pulseIn(ECHO, HIGH, 30000);
  distance = duration * 0.034 / 2;

  if (distance > 0 && distance < 400) {
    Serial.print("Distance: ");
    Serial.print(distance);
    Serial.println(" cm");

    if (distance <= threshold) {
      tone(BUZZER, 1000);
      delay(200);
      noTone(BUZZER);

      if (!alertSent) {
        Blynk.logEvent("drainage_system_isfull", "⚠️ Drainage full! Check immediately.");
        Serial.println("🔔 Alert sent to mobile!");
        alertSent = true;
      }
    } else {
      noTone(BUZZER);
      alertSent = false;
    }
  }

  // --- IR Sensor + Smooth Servo ---
  int irValue = digitalRead(IR_PIN);
  Serial.print("IR Sensor: ");
  Serial.println(irValue == HIGH ? "Object Detected" : "No Object");

  if (irValue == HIGH && !servoOpen) {
    // Slowly open to 90 degrees
    for (int pos = 0; pos <= 180; pos++) {
      myServo.write(pos);
      delay(15);
    }
    servoOpen = true;
  } else if (irValue == LOW && servoOpen) {
    // Slowly close to 0 degrees
    for (int pos = 180; pos >= 0; pos--) {
      myServo.write(pos);
      delay(15);
    }
    servoOpen = false;
  }

  delay(300);
}

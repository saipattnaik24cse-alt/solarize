#define BLYNK_TEMPLATE_ID "TMPL32YT_jCiP"
#define BLYNK_TEMPLATE_NAME "Smart Blinds"
#define BLYNK_AUTH_TOKEN "DIZhh80IdfGBDjFYo0fYhp-xDBnXK_fR"

#include <Servo.h>
#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>

#define LDR_PIN A0
#define SENSOR_SERVO_PIN 2   // GPIO2 (D4)
#define SERVO1_PIN 5         // GPIO5 (D1)

char auth[] = "DIZhh80IdfGBDjFYo0fYhp-xDBnXK_fR";
char ssid[] = "Purvi";
char pass[] = "Purvi@123";

Servo sensorServo;
Servo servo1;

const int scanStart = 0;
const int scanEnd = 150;
const int scanStep = 10;
const int delayBetweenSteps = 200;
const int delayBetweenScans = 5000;

bool autoMode = true;
int servo1Angle = 0;

BlynkTimer timer;

void setup() {
  Serial.begin(115200);
  Serial.println("Connecting to WiFi and Blynk...");
  Blynk.begin(auth, ssid, pass);
  Serial.println("Connected to Blynk");

  sensorServo.attach(SENSOR_SERVO_PIN);
  servo1.attach(SERVO1_PIN);
  Serial.println("Servos attached");

  timer.setInterval(delayBetweenScans, scanLight);
  Serial.println("Timer set for light scanning every 5 seconds");
}

BLYNK_WRITE(V2) {
  autoMode = param.asInt(); // 1 = auto, 0 = manual
  Serial.print("Auto Mode changed to: ");
  Serial.println(autoMode ? "AUTO" : "MANUAL");
}

BLYNK_WRITE(V1) {
  if (!autoMode) {
    servo1Angle = param.asInt();
    servo1.write(servo1Angle);
    Blynk.virtualWrite(V0, servo1Angle);
    Serial.print("Manual mode: Servo angle set to ");
    Serial.println(servo1Angle);
  }
}

void scanLight() {
  if (!autoMode) {
    Serial.println("Skipping scan: Manual mode is ON");
    return;
  }

  Serial.println("Scanning for light levels...");
  int minLight = 1024;
  int bestAngle = scanStart;

  for (int angle = scanStart; angle <= scanEnd; angle += scanStep) {
    sensorServo.write(angle);
    delay(delayBetweenSteps);

    int lightVal = analogRead(LDR_PIN);
    Serial.print("Angle: ");
    Serial.print(angle);
    Serial.print(" | Light: ");
    Serial.println(lightVal);

    if (lightVal < minLight) {
      minLight = lightVal;
      bestAngle = angle;
    }
  }

  servo1Angle = bestAngle;
  servo1.write(servo1Angle);
  Blynk.virtualWrite(V0, servo1Angle);
  Serial.print("Best light angle found: ");
  Serial.print(bestAngle);
  Serial.print(" | Light value: ");
  Serial.println(minLight);
  Serial.print("Servo1 moved to angle: ");
  Serial.println(servo1Angle);
}

void loop() {
  Blynk.run();
  timer.run();
}
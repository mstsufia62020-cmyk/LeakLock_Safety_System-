// LeakLock Safety System

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Servo.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

Servo myservo;

// Pin Definitions
const int gasSensorPin = A0;
const int buzzerPin = 13;
const int servoPin = 9;
const int relayPin = 6;
const int redLedPin = 7;

// Variables
int gasValue = 0;
int gasThreshold = 300;

void setup() {
  Serial.begin(9600);

  myservo.attach(servoPin);

  pinMode(buzzerPin, OUTPUT);
  pinMode(redLedPin, OUTPUT);
  pinMode(relayPin, OUTPUT);

  // OLED initialization
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED initialization failed!");
    while (true);
  }

  display.clearDisplay();
  display.setTextColor(WHITE);

  // Initial safe state
  digitalWrite(relayPin, LOW);
  digitalWrite(redLedPin, HIGH);
  digitalWrite(buzzerPin, LOW);
  myservo.write(0);

  // Startup message
  display.setTextSize(2);
  display.setCursor(15,10);
  display.println("LeakLock");
  display.setTextSize(2);
  display.setCursor(15,26);
  display.println(" Ready!");
  display.display();
  delay(2000);
}

void loop() {
  gasValue = analogRead(gasSensorPin);

  Serial.print("Gas Value: ");
  Serial.println(gasValue);

  display.clearDisplay();

  // Always show title on top
  display.setTextSize(1);
  display.setCursor(0,0);
  display.println("LeakLock-SafetySystem ");

  // Show gas level
  display.setCursor(0,10);
  display.print("  Gas Value: ");
  display.println(gasValue);

  // DANGER STATE
  if (gasValue >= gasThreshold) {

    digitalWrite(relayPin, HIGH);
    digitalWrite(redLedPin, LOW);
    myservo.write(180);

    tone(buzzerPin, 2000, 300);

    display.setTextSize(2);
    display.setCursor(0,20);
    display.println(" DANGER!");

    display.setTextSize(1);
    display.setCursor(20,50);
    display.println("    EXIT NOW");

    delay(300);
    noTone(buzzerPin);
    delay(200);
  }

  // SAFE STATE
  else {

    digitalWrite(relayPin, LOW);
    digitalWrite(redLedPin, HIGH);
    myservo.write(0);
    noTone(buzzerPin);

    display.setTextSize(2);
    display.setCursor(15,30);
    display.println("  SAFE");

    display.setTextSize(1);
    display.setCursor(20,50);
    display.println("   NO DANGER");
  }

  display.display();

  delay(100);
}

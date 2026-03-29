#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// IR Sensor Pins
const int sensorLeft = 6;
const int sensorRight = 7;

// Motor Direction Pins
const int leftIN1 = 2;
const int leftIN2 = 3;
const int rightIN1 = 4;
const int rightIN2 = 5;

// PWM Speed Control Pins
const int leftEnable = 10;
const int rightEnable = 11;

// Ultrasonic Pins
const int trigPin = 12;
const int echoPin = 13;

// Speed Settings
int baseSpeed = 80;  
int turnSpeed = 120;  
int room = 0;
String currentState = "IDLE";

void setup() {
  Serial.begin(9600);

  // Initialize OLED
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("SSD1306 allocation failed"));
  }
  display.clearDisplay();
  display.setTextColor(WHITE);
  updateOLED("STARTING...", 0);

  // Pin Modes
  pinMode(sensorLeft, INPUT);
  pinMode(sensorRight, INPUT);
  pinMode(leftIN1, OUTPUT); pinMode(leftIN2, OUTPUT);
  pinMode(rightIN1, OUTPUT); pinMode(rightIN2, OUTPUT);
  pinMode(leftEnable, OUTPUT); pinMode(rightEnable, OUTPUT);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  Serial.println("--- System Ready ---");
}

void loop() {
  int distance = getDistance();
  
  if (distance <= 35 && distance > 0) {
    stopMotors();
    room++;
    currentState = "ROOM STOP";
    updateOLED(currentState, distance);
    Serial.print("[ROOM DETECTED] Total: "); Serial.println(room);
    delay(2000); 
  } else {
    moveLogic(distance);
  }
}

void moveLogic(int dist) {
  int sLeft = !digitalRead(sensorLeft);
  int sRight = !digitalRead(sensorRight);

  if (sLeft == 0 && sRight == 0) {
    stopMotors();
    currentState = "INTERSECTION";
  }
  else if (sLeft == 1 && sRight == 0) {
    currentState = "ADJUST LEFT";
    updateOLED(currentState, dist); // Update screen before the delay
    tankLeft(turnSpeed);
  }
  else if (sLeft == 0 && sRight == 1) {
    currentState = "ADJUST RIGHT";
    updateOLED(currentState, dist);
    tankRight(turnSpeed);
  }
  else if (sLeft == 1 && sRight == 1) {
    currentState = "STRAIGHT";
    forward(baseSpeed);
  }

  updateOLED(currentState, dist);
  Serial.print("Sensors: "); Serial.print(sLeft); Serial.println(sRight);
}

// --- OLED DISPLAY FUNCTION ---
void updateOLED(String status, int d) {
  display.clearDisplay();
  
  // Title
  display.setTextSize(1);
  display.setCursor(0,0);
  display.print("MEDIORBIT - PROTEGO");
  display.drawLine(0, 10, 128, 10, WHITE);

  // Status/Direction
  display.setCursor(0, 20);
  display.setTextSize(1);
  display.print("STATE: ");
  display.setTextSize(1);
  display.println(status);

  // Room Count
  display.setCursor(0, 38);
  display.setTextSize(2);
  display.print("ROOMS: ");
  display.print(room);

  // Distance at bottom
  display.setTextSize(1);
  display.setCursor(0, 56);
  display.print("Dist: ");
  if(d > 200) display.print("CLEAR");
  else { display.print(d); display.print("cm"); }

  display.display();
}

// --- SENSOR & MOTOR FUNCTIONS ---

int getDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  long duration = pulseIn(echoPin, HIGH, 20000); 
  if (duration == 0) return 999;
  return duration * 0.034 / 2;
}

void forward(int speed) {
  digitalWrite(leftIN1, HIGH); digitalWrite(leftIN2, LOW);
  digitalWrite(rightIN1, HIGH); digitalWrite(rightIN2, LOW);
  analogWrite(leftEnable, speed);
  analogWrite(rightEnable, speed);
}

void tankLeft(int speed) {
  digitalWrite(leftIN1, LOW);  digitalWrite(leftIN2, LOW); 
  digitalWrite(rightIN1, HIGH); digitalWrite(rightIN2, LOW); 
  analogWrite(leftEnable, speed);
  analogWrite(rightEnable, speed);
  delay(500); // Using your requested delay
}

void tankRight(int speed) {
  digitalWrite(leftIN1, HIGH); digitalWrite(leftIN2, LOW);  
  digitalWrite(rightIN1, LOW);  digitalWrite(rightIN2, LOW); 
  analogWrite(leftEnable, speed);
  analogWrite(rightEnable, speed);
  delay(500); // Using your requested delay
}

void stopMotors() {
  analogWrite(leftEnable, 0);
  analogWrite(rightEnable, 0);
  digitalWrite(leftIN1, LOW); digitalWrite(leftIN2, LOW);
  digitalWrite(rightIN1, LOW); digitalWrite(rightIN2, LOW);
}
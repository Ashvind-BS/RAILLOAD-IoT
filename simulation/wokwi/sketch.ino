
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// ==========================================
// RAILLOAD-IoT | ESP32 WOKWI PROTOTYPE
// ==========================================

// OLED I2C configuration
#define I2C_SDA       5
#define I2C_SCL       22
#define SCREEN_WIDTH  128
#define SCREEN_HEIGHT 64
#define OLED_RESET    -1
#define OLED_ADDRESS  0x3C

Adafruit_SSD1306 display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  OLED_RESET
);

// Ultrasonic sensor (ToF proxy)
#define TRIG_PIN 17
#define ECHO_PIN 16

// Potentiometer (simulated load-cell input)
#define POT_PIN 34

// Operator feedback indicators
#define LED_RED   25
#define LED_AMBER 26
#define LED_GREEN 27
#define BUZZER    14

// Loading thresholds (tonnes)
const float TARGET_CC = 70.0;
const float TOLERANCE = 3.0;
const float MAX_SIMULATED_WEIGHT = 80.0;

// Sensor timeout in microseconds
const unsigned long ECHO_TIMEOUT_US = 30000UL;


// ==========================================
// INITIALISATION
// ==========================================

void resetIndicators() {
  digitalWrite(LED_RED, LOW);
  digitalWrite(LED_AMBER, LOW);
  digitalWrite(LED_GREEN, LOW);
  noTone(BUZZER);
}

void setup() {
  Serial.begin(115200);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(LED_RED, OUTPUT);
  pinMode(LED_AMBER, OUTPUT);
  pinMode(LED_GREEN, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  digitalWrite(TRIG_PIN, LOW);
  resetIndicators();

  // Initialise I2C using configured GPIO pins
  Wire.begin(I2C_SDA, I2C_SCL);

  // Initialise OLED
  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS)) {
    Serial.println("ERROR: SSD1306 OLED not detected");

    while (true) {
      delay(1000);
    }
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 10);
  display.println("RAILLOAD-IoT");
  display.println("System Initialising...");
  display.display();

  delay(1500);

  Serial.println("RAILLOAD-IoT Prototype Ready");
}


// ==========================================
// ULTRASONIC DISTANCE MEASUREMENT
// ==========================================

float readSurfaceDistance() {

  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG_PIN, LOW);

  unsigned long duration = pulseIn(
    ECHO_PIN,
    HIGH,
    ECHO_TIMEOUT_US
  );

  // No echo received
  if (duration == 0) {
    return -1.0;
  }

  // Approximate distance in centimetres
  return (duration * 0.0343f) / 2.0f;
}


// ==========================================
// LOAD MEASUREMENT SIMULATION
// ==========================================

float readSimulatedWeight() {

  int potValue = analogRead(POT_PIN);

  float weight =
    (potValue / 4095.0f) * MAX_SIMULATED_WEIGHT;

  return weight;
}


// ==========================================
// LOADING STATUS CLASSIFICATION
// ==========================================

const char* updateLoadingStatus(float weight) {

  resetIndicators();

  if (weight < (TARGET_CC - TOLERANCE)) {

    digitalWrite(LED_AMBER, HIGH);

    return "LOADING...";

  }
  else if (weight <= (TARGET_CC + TOLERANCE)) {

    digitalWrite(LED_GREEN, HIGH);

    return "OPTIMAL LOAD";

  }
  else {

    digitalWrite(LED_RED, HIGH);

    tone(BUZZER, 1000);

    return "OVERLOAD!";

  }
}


// ==========================================
// OLED DISPLAY UPDATE
// ==========================================

void updateDisplay(
  float weight,
  float distance,
  const char* status
) {

  display.clearDisplay();

  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  // Permissible carrying capacity
  display.setCursor(0, 0);
  display.print("Wagon CC: ");
  display.print(TARGET_CC, 1);
  display.println(" t");

  // Simulated live weight
  display.setCursor(0, 19);
  display.setTextSize(2);
  display.print(weight, 1);
  display.println(" t");

  // Loading status
  display.setTextSize(1);
  display.setCursor(0, 43);
  display.print("Status: ");
  display.println(status);

  // Ultrasonic distance
  display.setCursor(0, 55);

  if (distance < 0) {
    display.println("Surface: Sensor Error");
  }
  else {
    display.print("Surface: ");
    display.print(distance, 1);
    display.println(" cm");
  }

  display.display();
}


// ==========================================
// MAIN PROGRAM LOOP
// ==========================================

void loop() {

  // Read simulated load
  float liveWeight = readSimulatedWeight();

  // Determine loading condition
  const char* status = updateLoadingStatus(liveWeight);

  // Read ultrasonic distance
  float surfaceDistance = readSurfaceDistance();

  // Update OLED
  updateDisplay(
    liveWeight,
    surfaceDistance,
    status
  );

  // Serial monitoring
  Serial.print("Weight: ");
  Serial.print(liveWeight, 2);
  Serial.print(" tonnes | Status: ");
  Serial.print(status);
  Serial.print(" | Surface distance: ");

  if (surfaceDistance < 0) {
    Serial.println("Sensor Error");
  }
  else {
    Serial.print(surfaceDistance, 2);
    Serial.println(" cm");
  }

  delay(250);
}

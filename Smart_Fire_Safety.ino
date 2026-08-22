#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>
#include <DHT.h>

// =====================================================
// PIN DEFINITIONS
// =====================================================

#define FLAME_PIN 2
#define DHT_PIN 3
#define DHT_TYPE DHT11

#define GREEN_LED 4
#define RED_LED 5

#define SERVO_PIN 6
#define RELAY_PIN 7
#define BUZZER_PIN 8

// =====================================================
// OBJECTS
// =====================================================

DHT dht(DHT_PIN, DHT_TYPE);

LiquidCrystal_I2C lcd(0x27, 16, 2);

Servo safetyServo;

// =====================================================
// SETTINGS
// =====================================================

// Most common flame sensor modules:
// LOW  = Flame detected
// HIGH = No flame

const int FLAME_DETECTED = LOW;

// Temperature threshold
const float HIGH_TEMPERATURE = 35.0;

// Servo positions
const int NORMAL_POSITION = 0;
const int SAFETY_POSITION = 90;

// Most common relay modules are active LOW
const int RELAY_ON = LOW;
const int RELAY_OFF = HIGH;

// =====================================================
// SETUP
// =====================================================

void setup() {

  Serial.begin(9600);

  // Input
  pinMode(FLAME_PIN, INPUT);

  // Outputs
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(RELAY_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  // Start DHT11
  dht.begin();

  // Start servo
  safetyServo.attach(SERVO_PIN);
  safetyServo.write(NORMAL_POSITION);

  // Start LCD
  lcd.init();
  lcd.backlight();

  // Initial safe condition
  digitalWrite(GREEN_LED, HIGH);
  digitalWrite(RED_LED, LOW);
  digitalWrite(RELAY_PIN, RELAY_OFF);
  noTone(BUZZER_PIN);

  // Startup screen
  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("SMART FIRE");

  lcd.setCursor(0, 1);
  lcd.print("System Starting");

  delay(2000);

  lcd.clear();

  Serial.println("================================");
  Serial.println(" SMART FIRE SAFETY SYSTEM");
  Serial.println("================================");
}

// =====================================================
// FIRE ALERT FUNCTION
// =====================================================

void fireAlert(float temperature, float humidity) {

  // LEDs
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, HIGH);

  // Relay ON
  digitalWrite(RELAY_PIN, RELAY_ON);

  // Servo moves to safety position
  safetyServo.write(SAFETY_POSITION);

  // LCD
  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("FIRE DETECTED!");

  lcd.setCursor(0, 1);
  lcd.print("EVACUATE NOW");

  // Buzzer
  tone(BUZZER_PIN, 1500);

  // Serial Monitor
  Serial.println("!!! FIRE ALERT !!!");

  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.println(" C");

  Serial.print("Humidity: ");
  Serial.print(humidity);
  Serial.println(" %");

  delay(1000);
}

// =====================================================
// HIGH TEMPERATURE ALERT
// =====================================================

void highTemperatureAlert(float temperature, float humidity) {

  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, HIGH);

  digitalWrite(RELAY_PIN, RELAY_ON);

  safetyServo.write(SAFETY_POSITION);

  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("HIGH TEMP!");

  lcd.setCursor(0, 1);
  lcd.print(temperature, 1);
  lcd.print((char)223);
  lcd.print("C ALERT");

  tone(BUZZER_PIN, 1200);

  Serial.println("!!! HIGH TEMPERATURE !!!");

  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.println(" C");

  Serial.print("Humidity: ");
  Serial.print(humidity);
  Serial.println(" %");

  delay(1000);
}

// =====================================================
// NORMAL CONDITION
// =====================================================

void normalCondition(float temperature, float humidity) {

  // LEDs
  digitalWrite(GREEN_LED, HIGH);
  digitalWrite(RED_LED, LOW);

  // Relay OFF
  digitalWrite(RELAY_PIN, RELAY_OFF);

  // Stop buzzer
  noTone(BUZZER_PIN);

  // Servo normal position
  safetyServo.write(NORMAL_POSITION);

  // LCD
  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("SYSTEM SAFE");

  lcd.setCursor(0, 1);
  lcd.print("T:");
  lcd.print(temperature, 1);
  lcd.print((char)223);
  lcd.print("C H:");
  lcd.print(humidity, 0);
  lcd.print("%");

  // Serial Monitor
  Serial.println("--------------------------------");

  Serial.println("System Status: SAFE");

  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.println(" C");

  Serial.print("Humidity: ");
  Serial.print(humidity);
  Serial.println(" %");

  delay(1500);
}

// =====================================================
// MAIN LOOP
// =====================================================

void loop() {

  // ---------------------------------------------------
  // READ FLAME SENSOR
  // ---------------------------------------------------

  int flameState = digitalRead(FLAME_PIN);

  // ---------------------------------------------------
  // READ DHT11
  // ---------------------------------------------------

  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  // ---------------------------------------------------
  // DHT11 ERROR CHECK
  // ---------------------------------------------------

  if (isnan(temperature) || isnan(humidity)) {

    Serial.println("DHT11 ERROR - Check sensor!");

    lcd.clear();

    lcd.setCursor(0, 0);
    lcd.print("DHT11 ERROR");

    lcd.setCursor(0, 1);
    lcd.print("Check Sensor");

    digitalWrite(GREEN_LED, LOW);
    digitalWrite(RED_LED, HIGH);

    delay(2000);

    return;
  }

  // ---------------------------------------------------
  // SERIAL MONITOR
  // ---------------------------------------------------

  Serial.print("Flame Sensor: ");

  if (flameState == FLAME_DETECTED) {
    Serial.println("FLAME DETECTED");
  } else {
    Serial.println("SAFE");
  }

  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.println(" C");

  Serial.print("Humidity: ");
  Serial.print(humidity);
  Serial.println(" %");

  // ---------------------------------------------------
  // FIRE DECISION
  // ---------------------------------------------------

  bool flameDetected = (flameState == FLAME_DETECTED);

  bool highTemperature = (temperature >= HIGH_TEMPERATURE);

  // ---------------------------------------------------
  // FIRE DETECTED
  // ---------------------------------------------------

  if (flameDetected) {

    fireAlert(temperature, humidity);

  }

  // ---------------------------------------------------
  // HIGH TEMPERATURE
  // ---------------------------------------------------

  else if (highTemperature) {

    highTemperatureAlert(temperature, humidity);

  }

  // ---------------------------------------------------
  // NORMAL CONDITION
  // ---------------------------------------------------

  else {

    normalCondition(temperature, humidity);

  }

  delay(500);
}
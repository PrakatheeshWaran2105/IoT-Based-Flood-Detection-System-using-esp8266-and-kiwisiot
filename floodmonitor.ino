
#include <ESP8266WiFi.h>
#include <KiwisIoT.h>
#include <DHT.h>

// ==================================
// WIFI CONFIGURATION
// ==================================

const char* ssid = "wifi name";
const char* password = "wifi password";

const char* topic = "token id";

KiwisIoT kiwisiot(ssid, password, topic);


// ==================================
// SENSOR PIN CONFIGURATION
// ==================================

#define TRIG_PIN D1
#define ECHO_PIN D2

#define WATER_SENSOR A0

#define DHT_PIN D5
#define DHT_TYPE DHT11

DHT dht(DHT_PIN, DHT_TYPE);


// ==================================
// OUTPUT PINS
// ==================================

#define GREEN_LED D6
#define RED_LED D7
#define BUZZER D0


// ==================================
// FLOOD SETTINGS
// ==================================

// Sensor mounting height in cm
const float SENSOR_HEIGHT_CM = 100.0;

// Flood alert water level in cm
const float FLOOD_LEVEL_CM = 80.0;

// Water sensor threshold
int WATER_SENSOR_THRESHOLD = 500;


// ==================================
// VARIABLES
// ==================================

float distanceCm = -1;
float waterLevelCm = -1;

int waterSensorValue = 0;

float temperature = NAN;
float humidity = NAN;

String floodStatus = "NORMAL";

unsigned long previousMillis = 0;

const unsigned long interval = 2000;


// ==================================
// READ ULTRASONIC SENSOR
// ==================================

float readDistance() {

  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000);

  if (duration == 0) {
    return -1;
  }

  return duration * 0.0343 / 2;
}


// ==================================
// SETUP
// ==================================

void setup() {

  Serial.begin(115200);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, LOW);
  digitalWrite(BUZZER, LOW);

  dht.begin();

  Serial.println();
  Serial.println("================================");
  Serial.println(" IOT FLOOD DETECTION SYSTEM");
  Serial.println(" NodeMCU ESP8266 + KiwisIoT");
  Serial.println("================================");

  kiwisiot.begin();
}


// ==================================
// MAIN LOOP
// ==================================

void loop() {

  // Maintain KiwisIoT connection
  kiwisiot.run();

  unsigned long currentMillis = millis();

  if (currentMillis - previousMillis >= interval) {

    previousMillis = currentMillis;

    // ------------------------------
    // READ SENSOR VALUES
    // ------------------------------

    distanceCm = readDistance();

    waterSensorValue = analogRead(WATER_SENSOR);

    temperature = dht.readTemperature();

    humidity = dht.readHumidity();


    // ------------------------------
    // CALCULATE WATER LEVEL
    // ------------------------------

    bool validReading =
      distanceCm >= 2 &&
      distanceCm <= SENSOR_HEIGHT_CM;

    if (validReading) {

      waterLevelCm = SENSOR_HEIGHT_CM - distanceCm;

    } else {

      waterLevelCm = -1;
    }


    // ------------------------------
    // DYNAMIC FLOOD DETECTION
    // ------------------------------

    bool ultrasonicFlood = false;

    bool waterSensorFlood = false;

    if (validReading) {

      ultrasonicFlood =
        waterLevelCm >= FLOOD_LEVEL_CM;

    }

    waterSensorFlood =
      waterSensorValue >= WATER_SENSOR_THRESHOLD;

    bool floodDetected =
      ultrasonicFlood || waterSensorFlood;


    // ------------------------------
    // AUTOMATIC STATUS UPDATE
    // ------------------------------

    if (floodDetected) {

      floodStatus = "FLOOD ALERT";

      digitalWrite(GREEN_LED, LOW);
      digitalWrite(RED_LED, HIGH);
      digitalWrite(BUZZER, HIGH);

    }

    else {

      floodStatus = "NORMAL";

      digitalWrite(GREEN_LED, HIGH);
      digitalWrite(RED_LED, LOW);
      digitalWrite(BUZZER, LOW);

    }


    // ------------------------------
    // SERIAL MONITOR
    // ------------------------------

    Serial.println();
    Serial.println("====== FLOOD MONITOR ======");

    Serial.print("Distance: ");

    if (validReading) {
      Serial.print(distanceCm);
      Serial.println(" cm");
    } else {
      Serial.println("Invalid");
    }

    Serial.print("Water Level: ");

    if (waterLevelCm >= 0) {
      Serial.print(waterLevelCm);
      Serial.println(" cm");
    } else {
      Serial.println("Invalid");
    }

    Serial.print("Water Sensor Value: ");
    Serial.println(waterSensorValue);

    Serial.print("Temperature: ");
    Serial.println(temperature);

    Serial.print("Humidity: ");
    Serial.println(humidity);

    Serial.print("Flood Status: ");
    Serial.println(floodStatus);

    Serial.println("===========================");


    // ------------------------------
    // SEND DATA TO KIWISIOT
    // ------------------------------

    // Channel 0 - Water Level
    if (validReading) {

      kiwisiot.send(
        "0",
        String(waterLevelCm, 1)
      );

    }

    // Channel 1 - Flood Status
    kiwisiot.send(
      "1",
      floodStatus
    );

    // Channel 2 - Water Sensor
    kiwisiot.send(
      "2",
      String(waterSensorValue)
    );

    // Channel 3 - Temperature
    if (!isnan(temperature)) {

      kiwisiot.send(
        "3",
        String(temperature, 1)
      );

    }

    // Channel 4 - Humidity
    if (!isnan(humidity)) {

      kiwisiot.send(
        "4",
        String(humidity, 1)
      );

    }

  }

}

# IoT-Based-Flood-Detection-System-using-esp8266-and-kiwisiot
IoT-based flood detection and water-level monitoring using NodeMCU ESP8266, ultrasonic and water-level sensors with real-time cloud monitoring through KiwisIoT.
# IoT-Based Flood Detection System Using NodeMCU ESP8266 and KiwisIoT

## About the Project

The IoT-Based Flood Detection System is an IoT project developed using NodeMCU ESP8266, HC-SR04 ultrasonic sensor, and a water-level sensor to monitor rising water levels and detect potential flood conditions.

The ultrasonic sensor measures the distance between the sensor and the water surface, while the water-level sensor provides additional water detection readings. The ESP8266 processes the sensor data and transmits the readings to the KiwisIoT platform through Wi-Fi for real-time cloud monitoring.

When the water level exceeds the configured threshold, the system automatically activates a buzzer and red LED and updates the KiwisIoT dashboard with a FLOOD ALERT status. During normal conditions, the dashboard displays NORMAL and the green LED remains ON. A DHT11 sensor can also be used to monitor temperature and humidity.

## Components Used

- NodeMCU ESP8266
- HC-SR04 Ultrasonic Sensor
- Water Level Sensor
- DHT11 Temperature and Humidity Sensor
- Red LED
- Green LED
- Buzzer
- 220Ω Resistors
- Breadboard
- Jumper Wires

## Technologies Used

- Arduino IDE
- Embedded C / C++
- ESP8266 Wi-Fi
- KiwisIoT Platform
- IoT Cloud Dashboard

## Dashboard Monitoring

The KiwisIoT dashboard displays:

- Water Level (cm)
- Flood Status (NORMAL / FLOOD ALERT)
- Water Sensor Value
- Temperature (°C)
- Humidity (%)

## Project Link:https://www.hackster.io/prakatheesh2105/iot-based-flood-detection-system-using-esp8266-kiwisiot-e00cbf


## KiwisIoT Platform

[https://kiwisiot.in/](https://kiwisiot.in/)

## Learn More

Explore KiwisIoT for connecting IoT devices, transmitting sensor data, and monitoring environmental information through its cloud dashboard.

**Website:** [https://kiwisiot.in/](https://kiwisiot.in/)

# ESP8266 + DHT11 + LDR + MQTT

This project uses an ESP-12E (ESP8266) to collect temperature, humidity (DHT11 sensor), and light intensity (LDR) data, sending them via MQTT to a broker, where they can be visualized on platforms such as Node-RED, Home Assistant, or any other MQTT client.

### Hardware Used

- ESP-12E (NodeMCU 1.0 / ESP8266)
- DHT11 Sensor (temperature and humidity)
- LDR (photoresistor) + 10kΩ resistor (voltage divider)
- Breadboard + jumper wires

### Required Libraries

Install in Arduino IDE via Library Manager:

- ESP8266WiFi – ESP8266 Community
- PubSubClient – Nick O’Leary
- DHT sensor library – Adafruit

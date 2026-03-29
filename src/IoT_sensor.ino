
#include <Adafruit_Sensor.h>
#include <DHT.h>
#include <DHT_U.h>

#include <WiFi.h>
#include "WiFiClientSecure.h"
#include "Adafruit_MQTT.h"
#include "Adafruit_MQTT_Client.h"


/************************* WiFi Access Point *********************************/

#define WLAN_SSID "NETWORK SSID HERE"
#define WLAN_PASS "NETWORK PASSWORD HERE"

/************************* Adafruit.io Setup *********************************/

#define AIO_SERVER "192.168.XXX.XXX"

// Using port 8883 for MQTTS
#define AIO_SERVERPORT 1883

// Adafruit IO Account Configuration
// (to obtain these values, visit https://io.adafruit.com and click on Active Key)
#define AIO_USERNAME "mqtt_broker_username"
#define AIO_KEY "mqtt_broker_password"

/************ Global State (you don't need to change this!) ******************/

// WiFiFlientSecure for SSL/TLS support
WiFiClient client;

// Setup the MQTT client class by passing in the WiFi client and MQTT server and login details.
Adafruit_MQTT_Client mqtt(&client, AIO_SERVER, AIO_SERVERPORT, AIO_USERNAME, AIO_KEY);


/****************************** Feeds ***************************************/

// Setup a feed called 'test' for publishing.
// Notice MQTT paths for AIO follow the form: <username>/feeds/<feedname>
const char* state_topic = AIO_USERNAME "/portable/temperature";
const char* humid_state_topic = AIO_USERNAME "/portable/humidity";
const char* discovery_topic = "homeassistant/sensor/portable/temp/config";
const char* discovery_humdity_topic = "homeassistant/sensor/portable/humid/config";
Adafruit_MQTT_Publish temperaturePub = Adafruit_MQTT_Publish(&mqtt, state_topic);
Adafruit_MQTT_Publish temperatureDiscoveryPub = Adafruit_MQTT_Publish(&mqtt, discovery_topic);
Adafruit_MQTT_Publish humidityPub  = Adafruit_MQTT_Publish(&mqtt, humid_state_topic);
Adafruit_MQTT_Publish humidityDiscoveryPub  = Adafruit_MQTT_Publish(&mqtt, discovery_humdity_topic);

#define DHTPIN 2     // Digital pin connected to the DHT sensor 
#define DHTTYPE    DHT11     // DHT 11


DHT_Unified dht(DHTPIN, DHTTYPE);

uint32_t delayMS;

void setup() {
  Serial.begin(9600);

  // Initialize device.
  dht.begin();
  Serial.println(F("DHTxx Unified Sensor Example"));

  // Print temperature sensor details.
  sensor_t sensor;
  dht.temperature().getSensor(&sensor);
  Serial.println(F("------------------------------------"));
  Serial.println(F("Temperature Sensor"));
  Serial.print  (F("Sensor Type: ")); Serial.println(sensor.name);
  Serial.print  (F("Driver Ver:  ")); Serial.println(sensor.version);
  Serial.print  (F("Unique ID:   ")); Serial.println(sensor.sensor_id);
  Serial.print  (F("Max Value:   ")); Serial.print(sensor.max_value); Serial.println(F("°C"));
  Serial.print  (F("Min Value:   ")); Serial.print(sensor.min_value); Serial.println(F("°C"));
  Serial.print  (F("Resolution:  ")); Serial.print(sensor.resolution); Serial.println(F("°C"));
  Serial.println(F("------------------------------------"));

  // Print humidity sensor details.
  dht.humidity().getSensor(&sensor);
  Serial.println(F("Humidity Sensor"));
  Serial.print  (F("Sensor Type: ")); Serial.println(sensor.name);
  Serial.print  (F("Driver Ver:  ")); Serial.println(sensor.version);
  Serial.print  (F("Unique ID:   ")); Serial.println(sensor.sensor_id);
  Serial.print  (F("Max Value:   ")); Serial.print(sensor.max_value); Serial.println(F("%"));
  Serial.print  (F("Min Value:   ")); Serial.print(sensor.min_value); Serial.println(F("%"));
  Serial.print  (F("Resolution:  ")); Serial.print(sensor.resolution); Serial.println(F("%"));
  Serial.println(F("------------------------------------"));

  // Set delay between sensor readings based on sensor details.
  delayMS = 1000;

  WiFi.begin(WLAN_SSID, WLAN_PASS);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();

  Serial.println("WiFi connected");
  Serial.println("IP address: ");
  Serial.println(WiFi.localIP());

  MQTT_connect();
  
  // Send discovery message
  publishDiscoveryMessage();
}

void loop() {

  // Ensure the connection to the MQTT server is alive (this will make the first
  // connection and automatically reconnect when disconnected).  See the MQTT_connect
  // function definition further below.
  MQTT_connect();

  // Delay between measurements.
  delay(delayMS);

  // Get temperature event and print its value.
  sensors_event_t event;
  dht.temperature().getEvent(&event);
  if (isnan(event.temperature)) {
    Serial.println(F("Error reading temperature!"));
  }
  else {
    Serial.print(F("Temperature: "));
    Serial.print(event.temperature);
    Serial.println(F("°C"));

    //    uint32_t temp= (uint32_t)event.temperature;
    temperaturePub.publish(event.temperature);
  }
  // Get humidity event and print its value.
  dht.humidity().getEvent(&event);
  if (isnan(event.relative_humidity)) {
    Serial.println(F("Error reading humidity!"));
  }
  else {
    Serial.print(F("Humidity: "));
    Serial.print(event.relative_humidity);
    Serial.println(F("%"));

    humidityPub.publish(event.relative_humidity);
  }
}

// Function to connect and reconnect as necessary to the MQTT server.
// Should be called in the loop function and it will take care if connecting.
void MQTT_connect() {
  int8_t ret;

  // Stop if already connected.
  if (mqtt.connected()) {
    return;
  }

  Serial.print("Connecting to MQTT... ");

  uint8_t retries = 3;
  while ((ret = mqtt.connect()) != 0) {  // connect will return 0 for connected
    Serial.println(mqtt.connectErrorString(ret));
    Serial.println("Retrying MQTT connection in 5 seconds...");
    mqtt.disconnect();
    delay(5000);  // wait 5 seconds
    retries--;
    if (retries == 0) {
      // basically die and wait for WDT to reset me
      while (1)
        ;
    }
  }

  Serial.println("MQTT Connected!");
}

void publishDiscoveryMessage() {
  // JSON payload for MQTT discovery
  String payload = "{";
  payload += "\"name\": \"Portable Room Temperature\",";
  payload += "\"state_topic\": \"" + String(state_topic) + "\",";
  payload += "\"unit_of_measurement\": \"°C\",";
  payload += "\"value_template\": \"{{ value | float }}\",";
  payload += "\"unique_id\": \"portable_sensor_temp\"";
  payload += "}";

  // Publish to discovery topic
  temperatureDiscoveryPub.publish(payload.c_str(), true); // Retain message

  // JSON payload for MQTT discovery
  payload = "{";
  payload += "\"name\": \"Portable Room Humidity\",";
  payload += "\"state_topic\": \"" + String(humid_state_topic) + "\",";
  payload += "\"unit_of_measurement\": \"%\",";
  payload += "\"value_template\": \"{{ value | float }}\",";
  payload += "\"unique_id\": \"portable_sensor_humidity\"";
  payload += "}";

  // Publish to discovery topic
  humidityDiscoveryPub.publish(payload.c_str(), true); // Retain message
}

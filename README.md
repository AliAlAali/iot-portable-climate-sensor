# iot-portable-climate-sensor
An ESP32-based IoT solution for portable high-granularity climate monitoring. Seamlessly integrates with HomeAssistant

## Configuration

### 1. Update Connection Variables
Locate the following section in your main firmware file and modify the strings with your specific environment details:

```cpp
/************************* WiFi Access Point *********************************/

#define WLAN_SSID       "NETWORK SSID HERE"
#define WLAN_PASS       "NETWORK PASSWORD HERE"

/************************* MQTT Broker Setup *********************************/

#define AIO_SERVER      "192.168.XXX.XXX"   // Your local InfluxDB/Broker IP
#define AIO_SERVERPORT  1883                // Default MQTT port

// Broker Authentication
#define AIO_USERNAME    "mqtt_broker_username"
#define AIO_KEY         "mqtt_broker_password"
```

### 2. Discovery Payloads
- topic: `homeassistant/sensor/portable/temp/config`
```json
{
  "name": "Portable Room Temperature",
  "state_topic": "mqtt_broker_username/portable/temperature",
  "unit_of_measurement": "°C",
  "value_template": "{{ value | float }}",
  "unique_id": "portable_sensor_temp"
}
```
- topic: `hhomeassistant/sensor/portable/humid/config`
```json
{
  "name": "Portable Room Humidity",
  "state_topic": "mqtt_broker_username/portable/humidity",
  "unit_of_measurement": "%",
  "value_template": "{{ value | float }}",
  "unique_id": "portable_sensor_humidity"
}
```

## Screenshot(s)
<img width="1195" height="397" alt="image" src="https://github.com/user-attachments/assets/4c645912-c41b-44a4-8533-24fe91769e60" />

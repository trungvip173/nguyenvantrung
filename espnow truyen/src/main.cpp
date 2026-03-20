#include <WiFi.h>
#include <esp_now.h>
#include <esp_wifi.h>
#include <Wire.h>
#include "DHT.h"
#include <Adafruit_Sensor.h>
#include <Adafruit_ADXL345_U.h>

// ===== DHT11 =====
#define DHTPIN 4
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

// ===== ADXL345 =====
Adafruit_ADXL345_Unified accel = Adafruit_ADXL345_Unified(12345);

//  MAC ESP2 
uint8_t receiverMAC[] = {0x14, 0x33, 0x5C, 0x04, 0x0D, 0x5C};

typedef struct struct_message {
  float temperature;
  float humidity;
  float ax;
  float ay;
  float az;
} struct_message;

struct_message data;
esp_now_peer_info_t peerInfo;

void OnDataSent(const wifi_tx_info_t *tx_info, esp_now_send_status_t status) {
  Serial.print("Send Status: ");
  Serial.println(status == ESP_NOW_SEND_SUCCESS ? "Success" : "Fail");
}

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);

  dht.begin();
  Wire.begin();

  if (!accel.begin()) {
    Serial.println("No ADXL345 detected!");
    while (1);
  }

  // ESP-NOW init
  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW init failed");
    return;
  }

  esp_now_register_send_cb(OnDataSent);

  memcpy(peerInfo.peer_addr, receiverMAC, 6);
  peerInfo.channel = 0;
  peerInfo.encrypt = false;

  esp_now_add_peer(&peerInfo);
}

void loop() {
  // ===== DHT =====
  float temp = dht.readTemperature();
  float hum  = dht.readHumidity();

  if (isnan(temp) || isnan(hum)) {
    Serial.println("DHT error");
    delay(2000);
    return;
  }

  // ===== ADXL345 =====
  sensors_event_t event;
  accel.getEvent(&event);

  data.temperature = temp;
  data.humidity = hum;
  data.ax = event.acceleration.x;
  data.ay = event.acceleration.y;
  data.az = event.acceleration.z;

  Serial.println("===== ESP1 =====");
  Serial.print("Temp: "); Serial.print(temp);
  Serial.print(" | Hum: "); Serial.println(hum);

  Serial.print("AX: "); Serial.print(data.ax);
  Serial.print(" AY: "); Serial.print(data.ay);
  Serial.print(" AZ: "); Serial.println(data.az);

  esp_now_send(receiverMAC, (uint8_t *)&data, sizeof(data));

  delay(2000);
}
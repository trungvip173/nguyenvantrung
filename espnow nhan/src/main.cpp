#include <WiFi.h>  //ESP NHAN
#include <esp_now.h>

typedef struct struct_message {
  float temperature;
  float humidity;
  float ax;
  float ay;
  float az;
} struct_message;

struct_message data;

void OnDataRecv(const esp_now_recv_info_t *recv_info, const uint8_t *incomingData, int len) {
  memcpy(&data, incomingData, sizeof(data));

  Serial.println("===== ESP2 RECEIVED =====");

  Serial.print("Temp: ");
  Serial.print(data.temperature);
  Serial.println(" °C");

  Serial.print("Hum : ");
  Serial.print(data.humidity);
  Serial.println(" %");

  Serial.print("AX: "); Serial.print(data.ax);
  Serial.print(" AY: "); Serial.print(data.ay);
  Serial.print(" AZ: "); Serial.println(data.az);

  Serial.println("=========================");
}

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);

  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW init failed");
    return;
  }

  esp_now_register_recv_cb(OnDataRecv);
}

void loop() {}
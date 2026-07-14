#include <Arduino.h>
#include <Wire.h>
#include <esp_now.h>
#include <WiFi.h>

#define MIC_PIN 34
#define MPU_ADDR 0x68

typedef struct {
  bool babyOnMat;
  char cryLabel[32];
} struct_message;

uint8_t motherAddress[] = {0x24,0x6F,0x28,0xAB,0xCD,0xEF}; // replace with mother ESP32 MAC
struct_message msg;

// --- MPU init ---
void mpuInit() {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x6B); Wire.write(0);
  Wire.endTransmission(true);
}

bool detectBabyOnMat() {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x3B);
  Wire.endTransmission(false);
  Wire.requestFrom(MPU_ADDR,6,true);
  int16_t ax=(Wire.read()<<8)|Wire.read();
  int16_t ay=(Wire.read()<<8)|Wire.read();
  int16_t az=(Wire.read()<<8)|Wire.read();
  float ax_g=ax/16384.0f, ay_g=ay/16384.0f, az_g=az/16384.0f;
  float magnitude=sqrtf(ax_g*ax_g+ay_g*ay_g+az_g*az_g);
  return (magnitude>0.5f);
}

// --- ESP-NOW callback ---
void OnDataSent(const uint8_t *mac_addr, esp_now_send_status_t status) {
  Serial.println(status==ESP_NOW_SEND_SUCCESS?"Sent OK":"Send Fail");
}

void setup() {
  Serial.begin(115200);
  Wire.begin(21,22);
  mpuInit();

  WiFi.mode(WIFI_STA);
  if(esp_now_init()!=ESP_OK){Serial.println("ESP-NOW init fail");return;}
  esp_now_register_send_cb(OnDataSent);

  esp_now_peer_info_t peerInfo={};
  memcpy(peerInfo.peer_addr,motherAddress,6);
  peerInfo.channel=0; peerInfo.encrypt=false;
  esp_now_add_peer(&peerInfo);
}

void loop() {
  // Simple microphone threshold
  int raw = analogRead(MIC_PIN);
  int centered = raw - 2048;
  int amplitude = abs(centered);

  String cry="Noise";
  if(amplitude>2000) cry="Cry";       // loud cry
  else if(amplitude>1000) cry="Hungry"; // softer cry
  else cry="Noise";

  msg.babyOnMat=detectBabyOnMat();
  strncpy(msg.cryLabel,cry.c_str(),sizeof(msg.cryLabel));

  esp_now_send(motherAddress,(uint8_t*)&msg,sizeof(msg));
  delay(1000);
}

#include <WiFi.h>
#include <esp_now.h>

#define BUTTON_PIN 4
#define LED_PIN 5
#define BUZZER_PIN 18

uint8_t broadcastAddress[] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};

typedef struct struct_message {
  char text[32];
} struct_message;

struct_message message;

void OnDataSent(const uint8_t *mac_addr, esp_now_send_status_t status) {}

void OnDataRecv(const uint8_t * mac, const uint8_t *incomingData, int len) {
  memcpy(&message, incomingData, sizeof(message));
  digitalWrite(LED_PIN, HIGH);
  tone(BUZZER_PIN, 1000, 200);
  delay(500);
  digitalWrite(LED_PIN, LOW);
}

void setup() {
  Serial.begin(115200);

  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  WiFi.mode(WIFI_STA);

  if (esp_now_init() != ESP_OK) {
    return;
  }

  esp_now_register_send_cb(OnDataSent);
  esp_now_register_recv_cb(OnDataRecv);

  esp_now_peer_info_t peerInfo = {};
  memcpy(peerInfo.peer_addr, broadcastAddress, 6);
  peerInfo.channel = 0;
  peerInfo.encrypt = false;

  esp_now_add_peer(&peerInfo);
}

void loop() {
  if (digitalRead(BUTTON_PIN) == LOW) {
    strcpy(message.text, "SOS");
    esp_now_send(broadcastAddress, (uint8_t *) &message, sizeof(message));
    digitalWrite(LED_PIN, HIGH);
    tone(BUZZER_PIN, 2000, 200);
    delay(1000);
    digitalWrite(LED_PIN, LOW);
  }
}
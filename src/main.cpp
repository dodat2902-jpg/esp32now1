#include <WiFi.h>
#include <esp_now.h>

// Cấu trúc dữ liệu gửi
typedef struct struct_message {
    char message[32];
    int value;
} struct_message;

struct_message dataToSend;

// 2 Slave
uint8_t slave1[] = {0xF4, 0x2D, 0xC9, 0x68, 0x68, 0x54};
uint8_t slave2[] = {0x00, 0x4B, 0x12, 0x39, 0x96, 0x7C};

void OnDataSent(const uint8_t *mac_addr, esp_now_send_status_t status) {
    Serial.print("Send to ");
    for(int i=0;i<6;i++){
        Serial.printf("%02X", mac_addr[i]);
        if(i<5) Serial.print(":");
    }
    Serial.print(" status: ");
    Serial.println(status == ESP_NOW_SEND_SUCCESS ? "Success" : "Fail");
}

void addPeer(uint8_t *mac) {
    esp_now_peer_info_t peerInfo = {};
    memcpy(peerInfo.peer_addr, mac, 6);
    peerInfo.channel = 0;
    peerInfo.encrypt = false;
    if (esp_now_add_peer(&peerInfo) != ESP_OK) {
        Serial.println("Failed to add peer");
    }
}

void setup() {
    Serial.begin(115200);
    WiFi.mode(WIFI_STA);

    if (esp_now_init() != ESP_OK) {
        Serial.println("Error initializing ESP-NOW");
        return;
    }

    esp_now_register_send_cb(OnDataSent);

    addPeer(slave1);
    addPeer(slave2);
}

void loop() {
    strcpy(dataToSend.message, "Hello Slave");
    dataToSend.value = random(0, 100);

    esp_now_send(slave1, (uint8_t *)&dataToSend, sizeof(dataToSend));
    esp_now_send(slave2, (uint8_t *)&dataToSend, sizeof(dataToSend));

    delay(2000);
}
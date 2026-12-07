#include <Arduino.h>

void setup() {
    Serial.begin(115200);
    delay(1000);

    Serial.println("NUMEN One - Prototype");
    Serial.println("Firmware initialized");
}

void loop() {
    Serial.println("Heartbeat OK");
    delay(1000);
}
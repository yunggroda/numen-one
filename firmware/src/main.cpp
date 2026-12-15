
#include <Arduino.h>
#include <WiFi.h>
#include <esp_system.h>
#include <atomic>
#include "secrets.h"

constexpr uint8_t TEST_PIN = 4;
constexpr size_t TEST_SIZE = 1024 * 1024;

constexpr uint32_t GPIO_INTERVAL = 5000;
constexpr uint32_t TEST_INTERVAL = 10000;
constexpr uint32_t TEST_DURATION = 3600000;

uint32_t* buffer = nullptr;

uint32_t lastGPIO = 0;
uint32_t lastTest = 0;
uint32_t testStart = 0;

uint32_t memoryTests = 0;
uint32_t memoryErrors = 0;

std::atomic<bool> connectedOnce{false};
std::atomic<uint32_t> wifiDisconnects{0};

bool gpioState = false;
bool testStarted = false;
bool completed = false;

void testMemory() {
    const size_t words = TEST_SIZE / sizeof(uint32_t);
    const uint32_t pattern = memoryTests * 2654435761UL;

    volatile uint32_t* memory = buffer;

    for (size_t i = 0; i < words; i++) {
        memory[i] = static_cast<uint32_t>(i) ^ pattern;
    }

    for (size_t i = 0; i < words; i++) {
        if (memory[i] !=
            (static_cast<uint32_t>(i) ^ pattern)) {
            memoryErrors++;
        }
    }

    memoryTests++;
}

void setup() {
    Serial.begin(115200);
    delay(2000);

    Serial.println("NUMEN One");
    Serial.println("FW-02.7 - Runtime Stability");

    Serial.printf("Reset reason: %d\n",
                  static_cast<int>(esp_reset_reason()));

    pinMode(TEST_PIN, OUTPUT);

    if (psramFound()) {
        buffer = static_cast<uint32_t*>(
            ps_malloc(TEST_SIZE));
    }

    if (buffer == nullptr) {
        Serial.println("FAIL: PSRAM allocation");
        return;
    }

    WiFi.onEvent([](WiFiEvent_t event) {
        if (event == ARDUINO_EVENT_WIFI_STA_GOT_IP) {
            connectedOnce.store(true);
        }

        if (event == ARDUINO_EVENT_WIFI_STA_DISCONNECTED
            && connectedOnce.load()) {
            wifiDisconnects++;
        }
    });

    WiFi.mode(WIFI_STA);
    WiFi.setAutoReconnect(true);
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

    Serial.println("Waiting for Wi-Fi...");
}

void loop() {
    if (buffer == nullptr || completed) {
        delay(1000);
        return;
    }

    uint32_t now = millis();

    if (now - lastGPIO >= GPIO_INTERVAL) {
        lastGPIO = now;
        gpioState = !gpioState;
        digitalWrite(TEST_PIN, gpioState);
    }

    if (!testStarted) {
        if (WiFi.status() != WL_CONNECTED) {
            delay(100);
            return;
        }

        testStarted = true;
        testStart = now;

        Serial.println("Wi-Fi connected");
        Serial.println(WiFi.localIP());
        Serial.println("60-minute test started");
    }

    if (now - lastTest >= TEST_INTERVAL) {
        lastTest = now;

        testMemory();

        bool connected = WiFi.status() == WL_CONNECTED;

        Serial.printf(
            "Uptime: %lu s | Test: %lu s | "
            "WiFi: %s | RSSI: %d | "
            "Heap: %u | PSRAM: %u | "
            "Memory tests: %lu | Errors: %lu | "
            "Disconnects: %lu | GPIO: %d\n",
            millis() / 1000UL,
            (now - testStart) / 1000UL,
            connected ? "OK" : "OFF",
            connected ? WiFi.RSSI() : 0,
            ESP.getFreeHeap(),
            ESP.getFreePsram(),
            memoryTests,
            memoryErrors,
            wifiDisconnects.load(),
            gpioState
        );
    }

    if (now - testStart >= TEST_DURATION) {
        completed = true;

        Serial.println("-------------------------");
        Serial.println("FW-02.7 COMPLETE");

        Serial.printf("Memory tests: %lu\n", memoryTests);
        Serial.printf("Memory errors: %lu\n", memoryErrors);
        Serial.printf("Wi-Fi disconnects: %lu\n",
                      wifiDisconnects.load());

        Serial.println(
            memoryErrors == 0 &&
            wifiDisconnects.load() == 0
            ? "PASS: Error counters"
            : "FAIL: Error counters"
        );

        free(buffer);
        buffer = nullptr;
        digitalWrite(TEST_PIN, LOW);
    }

    delay(20);
}

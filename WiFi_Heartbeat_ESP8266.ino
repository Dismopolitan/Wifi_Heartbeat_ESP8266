#include <Ticker.h>
#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>

Ticker heartbeatTimer;
volatile bool sendHeartbeatFlag = false;

// LED-pin (ESP8266 NodeMCU = D4 = GPIO2)
const int LED_PIN = 2;

// Wi-Fi credentials
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";
WiFiClient client;

// ISR-liknande callback för Wi-Fi events
void onWiFiEvent(WiFiEvent_t event) {
    switch (event) {
        case WIFI_EVENT_STAMODE_CONNECTED:
            digitalWrite(LED_PIN, HIGH);   // Fast ON
            Serial.println("[WiFi] Connected");
            break;

        case WIFI_EVENT_STAMODE_DISCONNECTED:
            digitalWrite(LED_PIN, LOW);    // OFF
            Serial.println("[WiFi] Disconnected");
            break;

        case WIFI_EVENT_STAMODE_GOT_IP:
            digitalWrite(LED_PIN, HIGH);
            Serial.print("[WiFi] Got IP: ");
            Serial.println(WiFi.localIP());
            break;

        default:
            break;
    }
}

void IRAM_ATTR onHeartbeatISR() {
    sendHeartbeatFlag = true;
}

void setup() {
    Serial.begin(115200);
    pinMode(LED_PIN, OUTPUT);
    digitalWrite(LED_PIN, LOW);

    Serial.println("Startar Wi-Fi...");

    WiFi.persistent(false);
    WiFi.mode(WIFI_STA);
    WiFi.onEvent(onWiFiEvent);        // Registrera event callback
    WiFi.begin(ssid, password);

    // Lågströmsläge (moderat)
    wifi_set_sleep_type(LIGHT_SLEEP_T);

    // Blink snabbt medan vi väntar på Wi-Fi
    while (WiFi.status() != WL_CONNECTED) {
        digitalWrite(LED_PIN, !digitalRead(LED_PIN));
        delay(200);
        Serial.println("Connecting...");
    }

    // Timer var 5:e sekund
    heartbeatTimer.attach(5.0, onHeartbeatISR);
}

void loop() {
    if (sendHeartbeatFlag) {
        sendHeartbeatFlag = false;

        if (WiFi.status() == WL_CONNECTED) {
            HTTPClient http;
            http.begin(client, "http://192.168.0.226:5000/heartbeat");

            int httpCode = http.GET();
            if (httpCode > 0) {
                Serial.printf("Heartbeat skickad (%d)\n", httpCode);
            } else {
                Serial.println("Fel vid skickande av heartbeat");
            }

            http.end();
        } else {
            Serial.println("Wi-Fi inte anslutet");
        }
    }

    // plats för sensor och annat. kanske vem vet
}


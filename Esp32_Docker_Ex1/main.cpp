#include <Arduino.h>
#include <WiFi.h>
#include <esp_http_server.h>
#include <esp_log.h>

#include "app/game.h"

namespace {
constexpr uint8_t bootPin = 0;  // Onboard BOOT connects GPIO0 to ground.
constexpr char ssid[] = "Dino-ESP32";
constexpr char password[] = "choikhunglong";
const IPAddress apAddress(192, 168, 4, 1);
extern const uint8_t pageStart[] asm("_binary_web_index_html_start");
extern const uint8_t pageEnd[] asm("_binary_web_index_html_end");

Game game;
Scene publishedScene;
portMUX_TYPE sceneLock = portMUX_INITIALIZER_UNLOCKED;

const char* phaseName(Phase phase) {
    switch (phase) {
        case Phase::Ready:    return "Ready";
        case Phase::Running:  return "Running";
        case Phase::Finished: return "Finshed";
    }
    return "";
}

esp_err_t servePage(httpd_req_t* request) {
    httpd_resp_set_type(request, "text/html; charset=utf-8");
    return httpd_resp_send(request, reinterpret_cast<const char*>(pageStart), pageEnd - pageStart);
}

esp_err_t serveState(httpd_req_t* request) {
    portENTER_CRITICAL(&sceneLock);
    const Scene snapshot = publishedScene;
    portEXIT_CRITICAL(&sceneLock);

    char json[256];
    snprintf(json, sizeof(json),
             "{\"phase\":\"%s\",\"score\":%lu,\"lift\":%.2f,\"vy\":%.2f,"
             "\"rockX\":%.2f,\"rockHeight\":%u,\"speed\":%.2f,\"distance\":%.2f}",
             phaseName(snapshot.phase), static_cast<unsigned long>(snapshot.score),
             snapshot.lift, snapshot.velocityY, snapshot.rockX, static_cast<unsigned>(snapshot.rockHeight),
             snapshot.speed, snapshot.distance);
    httpd_resp_set_type(request, "application/json");
    httpd_resp_set_hdr(request, "Cache-Control", "no-store");
    return httpd_resp_sendstr(request, json);
}

bool startServer() {
    httpd_handle_t server = nullptr;
    httpd_config_t config = HTTPD_DEFAULT_CONFIG();
    config.lru_purge_enable = true;
    if (httpd_start(&server, &config) != ESP_OK) {
        return false;
    }
    const httpd_uri_t page = {"/", HTTP_GET, servePage, nullptr};
    const httpd_uri_t state = {"/state", HTTP_GET, serveState, nullptr};
    if (httpd_register_uri_handler(server, &page) != ESP_OK ||
        httpd_register_uri_handler(server, &state) != ESP_OK) {
        httpd_stop(server);
        return false;
    }
    return true;
}
}

void setup() {
    pinMode(bootPin, INPUT_PULLUP);
    pinMode(LED_BUILTIN, OUTPUT);  // D2 on the DOIT ESP32 DevKit V1.
    digitalWrite(LED_BUILTIN, LOW);
    Serial.begin(115200);
    Serial.setDebugOutput(false);
    esp_log_level_set("*", ESP_LOG_NONE);

    WiFi.mode(WIFI_AP);
    while (!WiFi.softAPConfig(apAddress, apAddress, IPAddress(255, 255, 255, 0)) ||
           !WiFi.softAP(ssid, password)) {
        delay(500);
    }
    while (!startServer()) {
        delay(500);
    }
    Serial.println(phaseName(Phase::Ready));
}

void loop() {
    const uint32_t now = millis();
    const Phase previous = game.scene().phase;
    game.update(now, digitalRead(bootPin) == LOW);
    digitalWrite(LED_BUILTIN, game.ledOn(now) ? HIGH : LOW);

    portENTER_CRITICAL(&sceneLock);
    publishedScene = game.scene();
    portEXIT_CRITICAL(&sceneLock);
    if (game.scene().phase != previous) {
        Serial.println(phaseName(game.scene().phase));
    }
    delay(1);
}

#include <Schedule.h>
#include "util/serial.h"
#include "util/strip.h"
#include "util/wifi.h"
#include "util/server.h"
#include "util/ota.h"
#include "alexaCommands.h"
#include "anim_collection/PulseBrightnessLoop.h"

#define SET_UP_WIFI_AND_SERVER 1
#define TEST_MODE 0

#define VIRTUAL_DEVICE_01 "Ambient Lights"

void virtualDeviceStateChangeCallback(unsigned char device_id, const char * device_name, bool state, unsigned char value);
void test();

bool webserverInitialized = false;
bool wifiWasConnected = false;
IPAddress serviceIp;
AlexaCommands alexaCommands([]() {
  Serial.println("[MAIN] Restart requested by Alexa");
  ESP.restart();
});

PulseBrightnessLoop* initAnim = new PulseBrightnessLoop();
void setup() {
  initSerial();
  Serial.printf("[MAIN] Boot reset reason: %s\n", ESP.getResetReason().c_str());
  initStrip();

  if (SET_UP_WIFI_AND_SERVER) {
    // initialization animation
    setRGB(0, 255, 187, 0, false);
    initAnim->setFadeInDuration(200);
    initAnim->setFadeOutDuration(200);
    initAnim->setStartBrightness(0);
    initAnim->setEndBrightness(255);
    initAnim->start();
    setupWifi();
  }
}

void handleWifiConnected() {
  serviceIp = WiFi.localIP();
  Serial.printf("[WIFI] Connected. IP: %s\n", serviceIp.toString().c_str());
  if (webserverInitialized) {
    // Rejoin the discovery multicast group using the current IP.
    fauxmo.enable(false);
    fauxmo.enable(true);
    return;
  }

  const char* deviceList[] = { VIRTUAL_DEVICE_01, nullptr };
  setupWebserver(deviceList, virtualDeviceStateChangeCallback);
  webserverInitialized = true;

  // start OTA service so we can upload firmware over WiFi
  initOTA();

  animo.removeAllAnimationChains(false);
  delete initAnim;
  initAnim = nullptr;

  setBrightness(255);
  setRGB(0, 0, 255, 0, true);
  delay(800);
  setRGB(0, 0, 0);
  setBrightness(0, true);
}

void loop() {
  const bool wifiConnected = isWifiConnected();
  if (wifiConnected) {
    if (!wifiWasConnected || serviceIp != WiFi.localIP()) {
      handleWifiConnected();
    }
    webserverListen();
    handleOTA();
  } else if (wifiWasConnected) {
    Serial.println("[WIFI] Disconnected");
  }
  wifiWasConnected = wifiConnected;

  alexaCommands.advance();
  animo.advanceAnimations();

  // testing
  if ((TEST_MODE && (SET_UP_WIFI_AND_SERVER && isWifiConnected() && webserverInitialized)) || (TEST_MODE && !SET_UP_WIFI_AND_SERVER)) {
    test();
  }

  advanceAllAnims();
}

void virtualDeviceStateChangeCallback(unsigned char device_id, const char * device_name, bool state, unsigned char value) {
  if (strcmp(device_name, VIRTUAL_DEVICE_01) != 0) {
    return;
  }

  const uint8_t percent = map(value, 0, 255, 0, 100);
  // The TCP callback can run while the LED driver yields. Change modes from the main loop.
  schedule_function([device_id, state, percent]() {
    Serial.printf("[MAIN] Device #%d (%s) state: %s value: %d\n",
      device_id, VIRTUAL_DEVICE_01, state ? "ON" : "OFF", percent);

    alexaCommands.receive(state, percent);
  });
}



bool sw = true;
void test() {
  // delay(300);
  if (sw) {
    handleChristmasMood();

    sw = false;
  } 
}

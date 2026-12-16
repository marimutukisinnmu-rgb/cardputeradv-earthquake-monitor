#include <M5Cardputer.h>
#include <WiFi.h>
#include "config.h"
#include "app_state.h"
#include "sensor/bmi270_monitor.h"
#include "network/p2p_client.h"
#include "ui/app_ui.h"
#if __has_include("secrets.h")
#include "secrets.h"
#else
#define WIFI_SSID ""
#define WIFI_PASSWORD ""
#endif

static Page currentPage=Page::Home;
static SensorSnapshot sensor;
static QuakeSummary latestQuake;
static uint32_t lastUi=0;
static bool wifiConfigured=false;

void setup() {
  auto cfg=M5.config();
  M5Cardputer.begin(cfg,true);
  M5Cardputer.Display.setRotation(1);
  M5Cardputer.Display.setBrightness(110);
  M5Cardputer.Display.fillScreen(TFT_BLACK);
  SensorMonitor::begin();
  P2PClient::begin();
  if (strlen(WIFI_SSID)>0) {
    WiFi.mode(WIFI_STA);
    WiFi.begin(WIFI_SSID,WIFI_PASSWORD);
    wifiConfigured=true;
  }
  AppUI::begin();
  AppUI::draw(currentPage,sensor,latestQuake,false);
}
void loop() {
  M5Cardputer.update();
  const uint32_t now=millis();
  SensorMonitor::update(sensor);
  if (wifiConfigured && WiFi.status()==WL_CONNECTED) P2PClient::update(latestQuake);
  if (M5Cardputer.Keyboard.isChange() && M5Cardputer.Keyboard.isPressed()) {
    auto key=M5Cardputer.Keyboard.keysState();
    if (key.word.length()) {
      const char c=key.word[0];
      if(c=='1') currentPage=Page::Home;
      else if(c=='2') currentPage=Page::Earthquake;
      else if(c=='3') currentPage=Page::SensorLab;
      else if(c=='4') currentPage=Page::About;
      else if(c=='r'||c=='R') P2PClient::requestRefresh();
    }
    if(key.enter) currentPage=(currentPage==Page::Home)?Page::Earthquake:Page::Home;
    AppUI::invalidate();
  }
  if(now-lastUi>=Config::UI_INTERVAL_MS) {
    lastUi=now;
    AppUI::draw(currentPage,sensor,latestQuake,wifiConfigured && WiFi.status()==WL_CONNECTED);
  }
  delay(1);
}

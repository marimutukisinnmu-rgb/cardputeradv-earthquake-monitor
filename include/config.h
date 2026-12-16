#pragma once
#include <Arduino.h>
namespace Config {
constexpr uint32_t SENSOR_INTERVAL_MS = 20;
constexpr uint32_t UI_INTERVAL_MS = 250;
constexpr uint32_t P2P_POLL_INTERVAL_MS = 15000;
constexpr char P2P_HISTORY_URL[] = "https://api.p2pquake.net/v2/history?codes=551&limit=10";
constexpr char P2P_USER_AGENT[] = "CardputerAdv-EarthquakeMonitor/0.1";
}

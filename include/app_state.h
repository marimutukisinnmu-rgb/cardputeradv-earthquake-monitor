#pragma once
#include <Arduino.h>
enum class Page : uint8_t { Home, Earthquake, SensorLab, About };
struct SensorSnapshot {
  float ax=0, ay=0, az=0, magnitudeG=0, dynamicG=0;
  uint32_t updatedAt=0;
  bool valid=false;
};
struct QuakeSummary {
  char id[40]={}, time[32]={}, hypocenter[48]={}, magnitude[12]={}, depth[12]={};
  int maxScale=-1;
  bool valid=false;
};

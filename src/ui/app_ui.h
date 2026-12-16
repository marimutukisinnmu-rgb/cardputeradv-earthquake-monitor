#pragma once
#include "app_state.h"
namespace AppUI {
void begin();
void invalidate();
void draw(Page page,const SensorSnapshot& sensor,const QuakeSummary& quake,bool wifiConnected);
}

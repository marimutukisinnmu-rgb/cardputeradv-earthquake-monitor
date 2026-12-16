#include "app_ui.h"
#include <M5Cardputer.h>
namespace AppUI {
static bool dirty=true;
static Page lastPage=static_cast<Page>(255);
static uint32_t lastSensorDraw=0;
void begin(){dirty=true;}
void invalidate(){dirty=true;}
static const char* scaleText(int scale) {
  if(scale<0) return "--";
  if(scale<45) { static char b[8]; snprintf(b,sizeof(b),"%d",scale/10); return b; }
  if(scale==45) return "5-"; if(scale==50) return "5+";
  if(scale==55) return "6-"; if(scale==60) return "6+";
  return "7";
}
void draw(Page page,const SensorSnapshot& s,const QuakeSummary& q,bool wifi) {
  auto& d=M5Cardputer.Display; const uint32_t now=millis();
  const bool changed=page!=lastPage;
  const bool sensorDue=page==Page::SensorLab && now-lastSensorDraw>=250;
  if(!dirty && !changed && !sensorDue) return;
  if(changed || dirty) {
    d.fillScreen(TFT_BLACK); d.setTextSize(1);
    d.setTextColor(TFT_CYAN,TFT_BLACK); d.setCursor(4,3);
    d.print("JOTO / EARTHQUAKE MONITOR");
    d.drawFastHLine(4,17,232,TFT_DARKGREY); d.setTextColor(TFT_WHITE,TFT_BLACK);
  }
  if(page==Page::Home) {
    d.setCursor(4,25); d.printf("Wi-Fi: %s",wifi?"CONNECTED":"OFFLINE");
    d.setCursor(4,43); d.print("Latest earthquake");
    d.setCursor(4,59); d.print(q.valid?q.hypocenter:"Waiting for P2P data...");
    d.setCursor(4,76); d.printf("M %s  Max intensity %s",q.valid?q.magnitude:"--",q.valid?scaleText(q.maxScale):"--");
    d.setCursor(4,96); d.printf("Local vibration: %.4f g",s.valid?s.dynamicG:0.0f);
    d.setCursor(4,119); d.print("1 Home 2 Quake 3 Sensor 4 About");
  } else if(page==Page::Earthquake) {
    d.setCursor(4,27); d.print("P2P / JMA EARTHQUAKE");
    d.setCursor(4,47); d.printf("Place: %s",q.valid?q.hypocenter:"--");
    d.setCursor(4,65); d.printf("Time: %s",q.valid?q.time:"--");
    d.setCursor(4,83); d.printf("Magnitude: %s",q.valid?q.magnitude:"--");
    d.setCursor(4,101); d.printf("Max intensity: %s",q.valid?scaleText(q.maxScale):"--");
    d.setCursor(4,120); d.print("ENTER: Home  R: Refresh");
  } else if(page==Page::SensorLab) {
    lastSensorDraw=now;
    d.setCursor(4,27); d.print("BMI270 LIVE DATA (g)");
    d.setCursor(4,46); d.printf("X % .3f  Y % .3f",s.ax,s.ay);
    d.setCursor(4,64); d.printf("Z % .3f",s.az);
    d.setCursor(4,83); d.printf("|a| %.4f g",s.magnitudeG);
    d.setCursor(4,101); d.printf("Dynamic %.5f g",s.dynamicG);
    d.setCursor(4,120); d.print("Experimental / NOT JMA Shindo");
  } else {
    d.setCursor(4,28); d.print("ABOUT");
    d.setCursor(4,48); d.print("Cardputer-Adv / BMI270");
    d.setCursor(4,66); d.print("P2P Earthquake Information");
    d.setCursor(4,88); d.print("Local values are experimental.");
    d.setCursor(4,105); d.print("Use official alerts for safety.");
    d.setCursor(4,122); d.print("ENTER: Home");
  }
  lastPage=page; dirty=false;
}
}

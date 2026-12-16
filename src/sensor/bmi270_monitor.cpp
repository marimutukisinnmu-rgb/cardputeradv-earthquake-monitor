#include "bmi270_monitor.h"
#include <M5Cardputer.h>
#include <math.h>
#include "config.h"
namespace SensorMonitor {
static uint32_t lastSample=0;
static float baseline=1.0f;
bool begin() { return M5.Imu.isEnabled(); }
void update(SensorSnapshot& out) {
  const uint32_t now=millis();
  if(now-lastSample<Config::SENSOR_INTERVAL_MS) return;
  lastSample=now;
  M5.Imu.update();
  const auto data=M5.Imu.getImuData();
  out.ax=data.accel.x; out.ay=data.accel.y; out.az=data.accel.z;
  out.magnitudeG=sqrtf(out.ax*out.ax+out.ay*out.ay+out.az*out.az);
  baseline=0.995f*baseline+0.005f*out.magnitudeG;
  out.dynamicG=fabsf(out.magnitudeG-baseline);
  out.updatedAt=now; out.valid=true;
}
}

#include "p2p_client.h"
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include "config.h"
#include <cstring>
namespace P2PClient {
static uint32_t lastRequest=0;
static bool forceRequest=true;
void begin() {}
void requestRefresh() { forceRequest=true; }
static void copyText(char* dst,size_t cap,const char* src) {
  if(!cap) return; if(!src) src="";
  strncpy(dst,src,cap-1); dst[cap-1]='\0';
}
void update(QuakeSummary& latest) {
  const uint32_t now=millis();
  if(!forceRequest && now-lastRequest<Config::P2P_POLL_INTERVAL_MS) return;
  forceRequest=false; lastRequest=now;
  WiFiClientSecure client;
  // Prototype only: replace with CA certificate validation before public release.
  client.setInsecure();
  HTTPClient http;
  http.setUserAgent(Config::P2P_USER_AGENT);
  http.setTimeout(5000);
  if(!http.begin(client,Config::P2P_HISTORY_URL)) return;
  const int status=http.GET();
  if(status==HTTP_CODE_OK) {
    JsonDocument doc;
    const auto err=deserializeJson(doc,http.getStream());
    if(!err && doc.is<JsonArray>() && doc.size()>0) {
      for(JsonObject item:doc.as<JsonArray>()) {
        if((item["code"]|0)!=551) continue;
        const char* id=item["id"]|"";
        if(strlen(id) && strcmp(id,latest.id)==0) break;
        copyText(latest.id,sizeof(latest.id),id);
        copyText(latest.time,sizeof(latest.time),item["time"]|"");
        JsonObject quake=item["earthquake"];
        JsonObject hypo=quake["hypocenter"];
        copyText(latest.hypocenter,sizeof(latest.hypocenter),hypo["name"]|"震源情報なし");
        if(quake["magnitude"].is<float>())
          snprintf(latest.magnitude,sizeof(latest.magnitude),"%.1f",quake["magnitude"].as<float>());
        else copyText(latest.magnitude,sizeof(latest.magnitude),quake["magnitude"]|"--");
        if(hypo["depth"].is<float>())
          snprintf(latest.depth,sizeof(latest.depth),"%.0f km",hypo["depth"].as<float>());
        else copyText(latest.depth,sizeof(latest.depth),hypo["depth"]|"--");
        latest.maxScale=quake["maxScale"]|-1;
        latest.valid=true;
        break;
      }
    }
  }
  http.end();
}
}

#include <M5Unified.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>

#include "wifi_setup.h"
#include "secrets/nature_remo.h"

JsonDocument doc;

void setup(void)
{
  delay(100);

  auto cfg = M5.config();

  M5.begin(cfg);
  M5.Display.setRotation(1);
  M5.Display.setFont(&lgfxJapanGothicP_12);
  M5.Display.setTextSize(2);

  setupWiFi();
}

void loop(void)
{
  String url = "https://api.nature.global/1/devices";
  HTTPClient httpClient;
  httpClient.begin(url);
  httpClient.addHeader("Authorization", String("Bearer ") + String(NATURE_REMO_API_TOKEN));

  M5.Log.println("client get");
  int status_code = httpClient.GET();

  if(status_code == 200){
    String response = httpClient.getString();
    M5.Log.println("response:");
    M5.Log.printf("%s\n", response.c_str());

    DeserializationError error = deserializeJson(doc, response);
    if (!error) {
      String humi = doc[0]["newest_events"]["hu"]["val"];
      String temp = doc[0]["newest_events"]["te"]["val"];

      M5.Log.printf("温度: %s\n", temp.c_str());
      M5.Log.printf("湿度: %s\n", humi.c_str());

      M5.Display.clear();
      M5.Display.setCursor(0, 0);
      M5.Display.printf("温度:%s\n", temp.c_str());
      M5.Display.printf("湿度:%s\n", humi.c_str());
    } else {
      M5.Log.print("JSONのdeserializeに失敗: ");
      M5.Log.println(error.c_str());
    }
  } else {
    String response = httpClient.getString();
    M5.Log.printf("failed: %d\n", status_code);
    M5.Log.printf("%s\n", response.c_str());
  }

  M5.Log.println("client end");
  httpClient.end();

  sleep(60);
}

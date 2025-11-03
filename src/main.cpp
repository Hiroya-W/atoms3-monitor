#include <M5Unified.h>
#include <HTTPClient.h>

#include "wifi_setup.h"
#include "secrets/nature_remo.h"

void setup(void)
{
  delay(100);

  auto cfg = M5.config();

  M5.begin(cfg);
  setupWiFi();

  M5.Displays(0).setTextSize(1);

  int display_width = M5.Displays(0).width();
  int display_height = M5.Displays(0).height();
  M5.Displays(0).printf("width: %d\n", display_width);
  M5.Displays(0).printf("height: %d\n", display_height);
}

void loop(void)
{
  String url = "https://api.nature.global/1/devices";
  HTTPClient httpClient;
  httpClient.begin(url);
  httpClient.addHeader("Authorization", String("Bearer ") + String(NATURE_REMO_API_TOKEN));

  M5.Log.println("client get");
  int status_code = httpClient.GET();
  if( status_code == 200 ){
    String response = httpClient.getString();
    M5.Log.println("response:");
    M5.Log.printf("%s\n", response.c_str());
  }else {
    String response = httpClient.getString();
    M5.Log.printf("failed: %d\n", status_code);
    M5.Log.printf("%s\n", response.c_str());
  }

  M5.Log.println("client end");
  httpClient.end();

  sleep(60);
}

#include <M5Unified.h>

#include "wifi_setup.h"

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
  sleep(1);
}

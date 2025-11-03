#include <Arduino.h>
#include <M5Unified.h>


void setup(void)
{
  auto cfg = M5.config();
  M5.begin(cfg);

  int textsize = M5.Displays(0).height() / 60;
  M5.Displays(0).setTextSize(textsize);

  int display_width = M5.Displays(0).width();
  int display_height = M5.Displays(0).height();
  M5.Displays(0).printf("width: %d\n", display_width);
  M5.Displays(0).printf("height: %d\n", display_height);
}

void loop(void)
{
  sleep(1);
}

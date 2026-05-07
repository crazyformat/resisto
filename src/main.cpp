#include <Arduino.h>
#include <WiFiManager.h>
#include <Wifi.h>
#include <NTPClient.h>
#include <WiFiUdp.h>
#include <Button2.h>

#include "Display.h"
#include "Counter.h"

#define BUTTON_PIN 12
#define FMO9 &FreeMono9pt7b

void setup_wifi();

WiFiUDP ntpUDP;
NTPClient timeClient(ntpUDP, "europe.pool.ntp.org", 0, 60000);
Display display = Display();
Counter counter = Counter();
Button2 button;

void setup()
{
  Serial.begin(115200);
  setup_wifi();
  timeClient.begin();
  counter.setup();
  button.begin(BUTTON_PIN);
  display.setup();
  display.hello();
  button.waitForClick();
  display.frame();
}

void loop()
{
  button.loop();
  if (button.wasPressed())
  {
    counter.incCounter(timeClient.getEpochTime());
  }

  timeClient.update();
  int hour = timeClient.getHours();
  int minute = timeClient.getMinutes();
  display.update(counter.get_count(), hour, minute);
  delay(1000);
}

void setup_wifi()
{
  Serial.println("Setting up wifi..");
  // Wifi manager setup, see https://github.com/tzapu/WiFiManager
  WiFiManager wm;
  WiFi;
  bool res;
  res = wm.autoConnect("RersisoAP", "RersistO");
  if (!res)
  {
    Serial.println(
        "Failed to connect or create AP, try restarting Rersisto");
  }
  else
  {
    Serial.println("Wifi connection established");
    Serial.println(WiFi.localIP());
  }
}

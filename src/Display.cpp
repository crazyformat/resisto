#include "Display.h"

Display::Display()
{
    TFT_eSPI tft = TFT_eSPI();
}

void Display::setup()
{
    tft.init();
    tft.fillScreen(TFT_BLACK);
    tft.setTextColor(TFT_WHITE, TFT_BLACK);
    tft.setRotation(1);
}

void Display::hello()
{
    // print welcome sequence
    tft.setFreeFont(&FreeMonoBold18pt7b);
    tft.setTextSize(3);
    tft.setCursor(50, 100);
    tft.print("Hi!");
    delay(2000);

    tft.fillScreen(TFT_BLACK);
    tft.setCursor(50, 80);
    tft.setTextSize(1);
    tft.println("I'm\nResistO");
    delay(3000);

    tft.fillScreen(TFT_BLACK);
    tft.setTextSize(1);
    tft.setCursor(20, 50);
    tft.println("I will help\n you to resist\nthe\ntemptation");
    delay(3000);

    tft.fillScreen(TFT_BLACK);
    tft.setCursor(40, 80);
    tft.println("Push the \nbutton to\nstart!");
}

void Display::frame()
{
    tft.fillScreen(TFT_BLACK);
    tft.drawSmoothRoundRect(10, 70, 20, 16, 260, 155, BORDER_COLOR, BG_COLOR);
    tft.drawSmoothRoundRect(10, 10, 15, 12, 140, 45, BORDER_COLOR, BG_COLOR);
    tft.drawSmoothRoundRect(160, 10, 15, 12, 110, 45, CLOCK_BORDER_COLOR, BG_COLOR);
}

void Display::update(uint8_t count, int hour, int min)
{
    // display current counter value
    tft.setTextColor(TFT_WHITE);
    tft.setTextFont(4);
    tft.setTextSize(1);
    char counter_str[10];
    sprintf(counter_str, "count: %02d", count);
    tft.drawString(counter_str, 30, 21);

    // show current time
    char time_str[6];
    sprintf(time_str, "%02d:%02d", hour, min);
    tft.setTextFont(4);
    tft.setTextSize(1);
    tft.drawString(time_str, 185, 21);

    // show time from last update
    tft.setTextFont(8);
    tft.setTextSize(1);
    tft.setTextColor(TIMER_COLOR);
    tft.drawString("16:20", 15, 105);
}
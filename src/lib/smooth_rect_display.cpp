#include "smooth_rect_display.h"

void SmoothRectStyle::drawFrame(TFT_eSPI &tft)
{
    tft.fillScreen(TFT_BLACK);
    tft.drawSmoothRoundRect(10, 70, 20, 16, 260, 155, getBorderColor(), getBgColor());
    tft.drawSmoothRoundRect(10, 10, 15, 12, 140, 45, getBorderColor(), getBgColor());
    tft.drawSmoothRoundRect(160, 10, 15, 12, 110, 45, getTimeColor(), getBgColor());
    tft.setTextPadding(10);
}

void SmoothRectStyle::updateText(TFT_eSPI &tft, int count, int hours, int minutes, long timer)
{
    // Convert timer (seconds) to minutes and seconds
    int timerMinutes = timer / 60;
    int timerSeconds = timer % 60;

    // display current counter value
    tft.setTextColor(getCountColor());
    tft.setTextSize(1);
    tft.setFreeFont(&getMainFont());
    char counter_str[10];
    sprintf(counter_str, "count: %02d", count);
    tft.drawString(counter_str, 30, 21);

    // show current time
    char time_str[6];
    sprintf(time_str, "%02d:%02d", timerMinutes, timerSeconds);
    tft.drawString(time_str, 185, 21);

    // show time from last update
    tft.setTextColor(getTimeColor());
    tft.setFreeFont(&getTimerFont());
    tft.drawString("16:20", 25, 105);

    // // Clear previous values
    // tft.fillRect(25, 30, 90, 25, getBgColor());
    // tft.fillRect(165, 30, 90, 25, getBgColor());
    // tft.fillRect(60, 95, 160, 60, getBgColor());
}
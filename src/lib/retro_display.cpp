#include "retro_display.h"

void RetroDigitalDashboardStyle::drawFrame(TFT_eSPI &tft)
{
    // Gradient background (approximated with bands)
    for (int i = 0; i < 240; i += 8)
    {
        uint8_t blue = map(i, 0, 240, 51, 0);
        tft.fillRect(0, i, 280, 8, tft.color565(0, 0, blue));
    }

    // Grid lines for retro effect
    tft.drawLine(0, 80, 280, 80, getGridColor());
    tft.drawLine(0, 160, 280, 160, getGridColor());
    tft.drawLine(70, 0, 70, 240, getGridColor());
    tft.drawLine(210, 0, 210, 240, getGridColor());

    // Stylized border for timer
    tft.drawRoundRect(55, 90, 170, 70, 5, getBorderColor());

    // Counter with container
    tft.drawRoundRect(20, 20, 100, 40, 20, getCountColor());

    // Time with container
    tft.drawRoundRect(160, 20, 100, 40, 20, getTimeColor());

    // Retro decorative elements
    tft.drawRoundRect(10, 190, 260, 30, 5, getBorderColor());
    tft.setTextColor(getBorderColor());
    tft.drawString("TIMER ACTIVE", 140 - (tft.textWidth("TIMER ACTIVE", 2) / 2), 200, 2);
}

void RetroDigitalDashboardStyle::updateText(TFT_eSPI &tft, int count, int hours, int minutes, long timer)
{
    // Convert timer (seconds) to minutes and seconds
    int timerMinutes = timer / 60;
    int timerSeconds = timer % 60;

    // Clear previous values
    tft.fillRect(25, 30, 90, 25, TFT_BLACK);
    tft.fillRect(165, 30, 90, 25, TFT_BLACK);
    tft.fillRect(60, 95, 160, 60, TFT_BLACK);

    // Counter value
    tft.setTextColor(getCountColor());
    tft.setFreeFont(&getMainFont());
    char countText[15];
    sprintf(countText, "CNT: %d", count);
    tft.drawString(countText, 30, 33);

    // Time value
    tft.setTextColor(getTimeColor());
    char timeStr[10];
    sprintf(timeStr, "%02d:%02d", hours, minutes);
    int16_t timeWidth = tft.textWidth(timeStr);
    tft.drawString(timeStr, 210 - (timeWidth / 2), 33);

    // Timer value with glow effect (approximated)
    tft.setTextColor(getTimerColor());
    tft.setFreeFont(&getTimerFont());
    char timerStr[10];
    sprintf(timerStr, "%02d:%02d", timerMinutes, timerSeconds);
    int16_t timerWidth = tft.textWidth(timerStr, 6);
    tft.drawString(timerStr, 140 - (timerWidth / 2), 110, 6);
}
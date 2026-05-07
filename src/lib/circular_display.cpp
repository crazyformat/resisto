
#include "circular_display.h"

void CircularOrbitalStyle::drawFrame(TFT_eSPI &tft)
{
    // Black background
    tft.fillScreen(getBgColor());

    // Main circular timer display
    drawBoldCircle(tft, 140, 150, 78, 8, getTimerColor());

    // Counter circular container
    drawBoldCircle(tft, 40, 40, 28, 4, getCountColor());

    // Time circular container
    drawBoldCircle(tft, 237, 40, 36, 4, getTimeColor());

    // Connecting lines for visual integration
    drawDashedLine(tft, 65, 70, 83, 85, getCountColor());
    drawDashedLine(tft, 208, 75, 197, 85, getTimeColor());

    tft.setTextPadding(5);
}

void CircularOrbitalStyle::updateText(TFT_eSPI &tft, int count, int hours, int minutes, long timer)
{
    // Convert timer (seconds) to minutes and seconds
    int timerMinutes = timer / 60;
    int timerSeconds = timer % 60;

    // Draw counter value
    tft.setTextColor(getCountColor());
    tft.setTextSize(1);
    char countStr[10];
    sprintf(countStr, "%d", count);
    tft.setFreeFont(&getMainFont());
    int16_t countWidth = tft.textWidth(countStr);
    tft.drawString(countStr, 39 - (countWidth / 2), 30);

    // Draw time value
    tft.setTextColor(getTimeColor());
    char timeStr[10];
    sprintf(timeStr, "%02d:%02d", hours, minutes);
    int16_t timeWidth = tft.textWidth(timeStr);
    tft.drawString(timeStr, 237 - (timeWidth / 2), 30);

    // Draw timer value
    tft.setTextColor(getTimerColor());
    char timerStr[10];
    tft.setFreeFont(&getTimerFont());
    sprintf(timerStr, "%02d:%02d", timerMinutes, timerSeconds);
    int16_t timerWidth = tft.textWidth(timerStr);
    tft.drawString(timerStr, 140 - (timerWidth / 2), 126);
}

void CircularOrbitalStyle::drawDashedLine(TFT_eSPI &tft, int x0, int y0, int x1, int y1, uint16_t color)
{
    int dx = x1 - x0;
    int dy = y1 - y0;
    int steps = max(abs(dx), abs(dy));
    float xInc = (float)dx / steps;
    float yInc = (float)dy / steps;

    bool draw = true;
    for (int i = 0; i <= steps; i += 4)
    {
        if (draw)
        {
            tft.drawSpot(x0 + i * xInc, y0 + i * yInc, 2, color, getBgColor());
        }
        draw = !draw;
    }
}

void CircularOrbitalStyle::drawBoldCircle(TFT_eSPI &tft, int x, int y, int r, int w, uint16_t color)
{
    for (int i = 0; i < w; i++)
    {
        tft.drawCircle(x, y, r + i, color);
    }
}
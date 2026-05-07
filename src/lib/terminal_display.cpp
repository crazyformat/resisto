#include "terminal_display.h"

void ComputerTerminalStyle::drawFrame(TFT_eSPI &tft)
{
    // Terminal background
    tft.fillScreen(getBgColor());

    // Terminal title bar
    tft.fillRect(5, 5, 270, 20, getTitleBarColor());
    tft.setTextColor(getTitleBarTextColor());
    tft.drawString(
        "SYSTEM MONITOR v1.0",
        140 - (tft.textWidth("SYSTEM MONITOR v1.0", 2) / 2), 10, 2);

    // Terminal main content area
    tft.drawRect(5, 25, 270, 210, getBorderColor());

    // Status bar with segments
    tft.fillRect(10, 35, 260, 25, getBarColor());
    tft.drawLine(140, 35, 140, 60, tft.color565(0, 68, 0));

    // Divider line
    drawDashedLine(tft, 10, 70, 270, 70, getBorderColor());

    // Main timer section styled like terminal output
    tft.fillRect(30, 85, 220, 110, getTerminalColor());

    // Timer command prompt
    tft.setTextColor(getPromtColor());
    tft.drawString("$ timer.status", 40, 95, 2);

    // Terminal footer and command line
    tft.fillRect(10, 205, 260, 20, getBarColor());
    tft.drawString(">", 15, 210, 2);
    drawDashedLine(tft, 25, 215, 255, 215, getPromtColor());
    tft.fillRect(255, 211, 8, 12, getPromtColor()); // cursor
}

void ComputerTerminalStyle::updateText(TFT_eSPI &tft, int count, int hours, int minutes, long timer)
{
    // Convert timer (seconds) to minutes and seconds
    int timerMinutes = timer / 60;
    int timerSeconds = timer % 60;

    // Clear previous values
    tft.fillRect(70, 40, 60, 20, getBarColor());
    tft.fillRect(150, 40, 110, 20, getBarColor());
    tft.fillRect(50, 120, 180, 60, tft.color565(0, 17, 0));

    // Counter with terminal style
    tft.setTextColor(getPromtColor());
    tft.setFreeFont(&getMainFont());
    tft.drawString("COUNT:", 15, 45, 2);
    tft.setTextColor(getValueColor());
    char countStr[10];
    tft.setTextColor(SMOOTH_ORANGE);
    sprintf(countStr, "%d", count);
    tft.drawString(countStr, 80, 45, 2);

    // Time in terminal style
    tft.setTextColor(getValueColor());
    char timeStr[10];
    sprintf(timeStr, "%02d:%02d", hours, minutes);
    int16_t timeWidth = tft.textWidth(timeStr, 2);
    tft.drawString(timeStr, 250 - timeWidth, 45, 2);

    // Main timer display with orange color for visibility
    tft.setTextColor(getValueColor());
    tft.setFreeFont(&getTimerFont());
    char timerStr[10];
    sprintf(timerStr, "%02d:%02d", timerMinutes, timerSeconds);
    int16_t timerWidth = tft.textWidth(timerStr);
    tft.drawString(timerStr, 140 - (timerWidth / 2), 140);
}

void ComputerTerminalStyle::drawDashedLine(TFT_eSPI &tft, int x0, int y0, int x1, int y1, uint16_t color)
{
    int dx = x1 - x0;
    int dy = y1 - y0;
    int steps = max(abs(dx), abs(dy));
    float xInc = (float)dx / steps;
    float yInc = (float)dy / steps;

    for (int i = 0; i <= steps; i += 4)
    {
        tft.drawLine(
            x0 + i * xInc,
            y0 + i * yInc,
            x0 + min(i + 2, steps) * xInc,
            y0 + min(i + 2, steps) * yInc,
            color);
    }
}
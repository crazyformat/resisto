#include <TFT_eSPI.h>

#ifndef DISPLAY_STYLE_H
#define DISPLAY_STYLE_H

class DisplayStyle
{
public:
    virtual void drawFrame(TFT_eSPI &tft) = 0;
    virtual void updateText(TFT_eSPI &tft, int count, int hours, int minutes, long timer) = 0;
    virtual ~DisplayStyle() {}
};

#endif // DISPLAY_STYLE_H
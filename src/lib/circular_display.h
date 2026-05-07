#include <TFT_eSPI.h>
#include "display_style.h"
#include "fonts/BlexMonoNerdFont_Medium12pt7b.h"
#include "fonts/RecMonoSmCasualNerdFontMono_Regular24pt7b.h"

// avoid re-definitiion of circular class when included in other
// classes (i.e. circular_dark.h)
#ifndef CICULAR_STYLE
#define CICULAR_STYLE

class CircularOrbitalStyle : public DisplayStyle
{
public:
    void drawFrame(TFT_eSPI &tft) override;
    void updateText(TFT_eSPI &tft, int count, int hours, int minutes, long timer) override;

protected:
    void drawDashedLine(TFT_eSPI &tft, int x0, int y0, int x1, int y1, uint16_t color);
    void drawBoldCircle(TFT_eSPI &tft, int x, int y, int r, int w, uint16_t color);
    virtual int getTimerColor() const { return 0x249f; } // orange red
    virtual int getBgColor() const { return 0xf7be; }    // whitesmoke
    virtual int getCountColor() const { return 0xfbea; } // coral
    virtual int getTimeColor() const { return 0x3666; }  // lime green
    virtual const GFXfont &getMainFont() const { return BlexMonoNerdFont_Medium12pt7b; }
    virtual const GFXfont &getTimerFont() const { return RecMonoSmCasualNerdFontMono_Regular24pt7b; }
};

#endif // CICULAR_STYLE
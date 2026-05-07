#include <TFT_eSPI.h>
#include "circular_display.h"
#include "fonts/RecMonoSmCasualNerdFontMono_Regular10pt7b.h"

class CircularDarkStyle : public CircularOrbitalStyle
{

protected:
    virtual int getTimerColor() const { return TFT_GOLD; }
    virtual int getBgColor() const { return TFT_BLACK; }
    virtual int getCountColor() const { return 0x439d; }
    virtual int getTimeColor() const { return 0x1eef; }
    virtual const GFXfont &getMainFont() const { return RecMonoSmCasualNerdFontMono_Regular10pt7b; }
    virtual const GFXfont &getTimerFont() const { return RecMonoSmCasualNerdFontMono_Regular24pt7b; }
};

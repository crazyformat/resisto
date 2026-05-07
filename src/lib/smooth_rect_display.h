#include <TFT_eSPI.h>
#include "display_style.h"
#include "fonts/RecMonoSmCasualNerdFontMono_Regular10pt7b.h"
#include "fonts/RecMonoSmCasualNerdFontMono_Regular38pt7b.h"

class SmoothRectStyle : public DisplayStyle
{
public:
    void drawFrame(TFT_eSPI &tft) override;
    void updateText(TFT_eSPI &tft, int count, int hours, int minutes, long timer) override;

private:
    virtual int getBorderColor() const { return TFT_GOLD; }
    virtual int getBgColor() const { return TFT_BLACK; }
    virtual int getCountColor() const { return TFT_WHITE; }
    virtual int getTimeColor() const { return TFT_SKYBLUE; }
    virtual const GFXfont &getMainFont() const { return RecMonoSmCasualNerdFontMono_Regular10pt7b; }
    virtual const GFXfont &getTimerFont() const { return RecMonoSmCasualNerdFontMono_Regular38pt7b; }
};

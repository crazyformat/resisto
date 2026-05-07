#include <TFT_eSPI.h>
#include "display_style.h"
#include "fonts/NerdFont3270Mono_Regular32pt7b.h"
#include "fonts/NerdFont3270Mono_Regular12pt7b.h"

class ComputerTerminalStyle : public DisplayStyle
{
public:
    void drawFrame(TFT_eSPI &tft) override;
    void updateText(TFT_eSPI &tft, int count, int hours, int minutes, long timer) override;

protected:
    virtual int getBgColor() const { return TFT_BLACK; }
    virtual int getTitleBarColor() const { return 0x4d6c; } // smooth green
    virtual int getTitleBarTextColor() const { return TFT_WHITE; }
    virtual int getBorderColor() const { return 0x0540; }
    virtual int getBarColor() const { return 0x0100; } // very dark green
    virtual int getTerminalColor() const { return 0x0080; }
    virtual int getPromtColor() const { return 0x07e0; }
    virtual int getValueColor() const { return 0xaff5; }
    virtual const GFXfont &getMainFont() const
    {
        return NerdFont3270Mono_Regular12pt7b;
    }
    virtual const GFXfont &getTimerFont() const { return NerdFont3270Mono_Regular32pt7b; }

private:
    void drawDashedLine(TFT_eSPI &tft, int x0, int y0, int x1, int y1, uint16_t color);
    int SMOOTH_GREEN = 0x4d6c;
    int SMOOTH_ORANGE = 0xec85;
};

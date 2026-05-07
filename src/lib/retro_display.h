#include <TFT_eSPI.h>
#include "display_style.h"
#include "fonts/NerdFont3270Mono_Condensed12pt7b.h"
#include "fonts/BlexMonoNerdFont_Medium28pt7b.h"

class RetroDigitalDashboardStyle : public DisplayStyle
{
public:
    void drawFrame(TFT_eSPI &tft) override;
    void updateText(TFT_eSPI &tft, int count, int hours, int minutes, long timer) override;

protected:
    virtual int getGridColor() const { return 0x31ac; }   // dark blue
    virtual int getBorderColor() const { return 0x633f; } // light blue
    virtual int getCountColor() const { return 0x665f; }
    virtual int getTimeColor() const { return 0x67f9; }
    virtual const int getTimerColor() const { return 0x05ff; } // sky blue
    virtual const GFXfont &getMainFont() const { return NerdFont3270Mono_Condensed12pt7b; }
    virtual const GFXfont &getTimerFont() const { return BlexMonoNerdFont_Medium28pt7b; }
};

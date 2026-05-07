#include <TFT_eSPI.h>
#include "display_style.h"
#include "circular_display.h"
#include "circular_dark.h"
#include "retro_display.h"
#include "smooth_rect_display.h"
#include "terminal_display.h"

class DisplayManager
{
public:
    enum Style
    {
        CIRCULAR_ORBITAL = 0,
        RETRO_DASHBOARD = 1,
        COMPUTER_TERMINAL = 2,
        CIRCULAR_DARK = 3,
        SMOOTH_RECT = 4
    };
    int styles_num = 5;
    DisplayManager(TFT_eSPI &tft);
    ~DisplayManager();
    void drawFrame();
    void setStyle(Style style);
    Style getStyle() const;
    void updateText(int count, int hours, int minutes, long timer);
    bool addStyle(DisplayStyle *newStyle, int index);

private:
    static const int MAX_STYLES = 10; // Allow up to 10 different styles
    TFT_eSPI &tft;
    DisplayStyle *currentStyle;
    DisplayStyle *styles[MAX_STYLES] = {nullptr};
    int styleIndex;
};

#include <Arduino.h>
#include <TFT_eSPI.h>

#define BORDER_COLOR TFT_GOLD
#define BG_COLOR TFT_BLACK
#define CLOCK_BORDER_COLOR TFT_SKYBLUE
#define TIMER_COLOR TFT_WHITE

class Display
{
public:
    Display();

    void setup();
    void hello();
    void frame();
    void update(uint8_t count, int hour, int min);

private:
    TFT_eSPI tft;
};

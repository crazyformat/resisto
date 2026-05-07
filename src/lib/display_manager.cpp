#include "display_manager.h"

DisplayManager::DisplayManager(TFT_eSPI &tft) : tft(tft), currentStyle(nullptr), styleIndex(0)
{
    // Initialize the style options
    styles[0] = new CircularOrbitalStyle();
    styles[1] = new RetroDigitalDashboardStyle();
    styles[2] = new ComputerTerminalStyle();
    styles[3] = new CircularDarkStyle();
    styles[4] = new SmoothRectStyle();

    // Set default style
    currentStyle = styles[0];
}

DisplayManager::~DisplayManager()
{
    // Clean up styles
    for (int i = 0; i < MAX_STYLES; i++)
    {
        if (styles[i] != nullptr)
        {
            delete styles[i];
        }
    }
}

void DisplayManager::setStyle(DisplayManager::Style style)
{
    if (style >= 0 && style < MAX_STYLES && styles[style] != nullptr)
    {
        styleIndex = style;
        currentStyle = styles[style];
        drawFrame();
    }
}

DisplayManager::Style DisplayManager::getStyle() const
{
    return static_cast<Style>(styleIndex);
}

void DisplayManager::drawFrame()
{
    if (currentStyle)
    {
        currentStyle->drawFrame(tft);
    }
}

void DisplayManager::updateText(int count, int hours, int minutes, long timer)
{
    if (currentStyle)
    {
        currentStyle->updateText(tft, count, hours, minutes, timer);
    }
}

// Method to add a new style (for extensibility)
bool DisplayManager::addStyle(DisplayStyle *newStyle, int index)
{
    if (index >= 0 && index < MAX_STYLES)
    {
        if (styles[index] != nullptr)
        {
            delete styles[index]; // Clean up existing style
        }
        styles[index] = newStyle;
        return true;
    }
    return false;
}
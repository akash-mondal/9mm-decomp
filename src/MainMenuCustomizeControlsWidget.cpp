#include "game/MainMenuCustomizeControlsWidget.h"

extern void *g_005145b4;

MainMenuCustomizeControlsWidget::~MainMenuCustomizeControlsWidget()
{
}

MainMenuCustomizeControlsWidget::MainMenuCustomizeControlsWidget()
    : MenuWidget("widgetMMCustomizeKeyboard")
{
    *reinterpret_cast<void **>(this) = reinterpret_cast<char *>(g_005145b4) + 8;
}


#include "game/MainMenuDisplayWidget.h"

extern void *g_005145d0;

MainMenuDisplayWidget::MainMenuDisplayWidget()
    : MenuWidget(0)
{
    *reinterpret_cast<void**>(this) =
        reinterpret_cast<void*>(
            reinterpret_cast<char*>(g_005145d0) + 8);
}

MainMenuDisplayWidget::~MainMenuDisplayWidget()
{
}

#include "game/MultiplayerWidget.h"

MultiplayerWidget::MultiplayerWidget()
    : MenuWidget(0)
{
    *reinterpret_cast<volatile int *>(0x12345678) = 1;
}

MultiplayerWidget::~MultiplayerWidget()
{
}

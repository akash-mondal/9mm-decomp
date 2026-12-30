#include "game/SlomoButton.h"

SlomoButton::SlomoButton(int value)
{
    volatile int forwardedValue = value;
    (void)forwardedValue;
}

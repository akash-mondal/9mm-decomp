#include "glitch/ps/PSConstants.h"
#include "game/TouchScreenMacOSX.h"
#include "glitch/SEvent.h"
#include "glitch/core/position2d.h"
#include "glitch/core/rect.h"
#include <stdio.h>

bool TouchScreenMacOSX::isDown = false;
TouchScreenMacOSX *TouchScreenMacOSX::Singleton[7] = {};

bool TouchScreenMacOSX::onEvent(const glitch::SEvent &event)
{
    const int x = event.m_mouseX;
    const int y = event.m_mouseY;
    if (event.m_unk_0 != 1)
        return false;

    glitch::core::position2d<short> position(x, y);
    if (position.X < m_rect.UpperLeftCorner.X || position.Y < m_rect.UpperLeftCorner.Y || position.X > m_rect.LowerRightCorner.X || position.Y > m_rect.LowerRightCorner.Y) {
        if (isDown) {
            isDown = false;
            touchEnded(glitch::core::position2d<short>(x, y), 1);
        }
        return false;
    }

    switch (event.m_mouseEvent) {
    case 0:
        isDown = true;
        touchBegan(glitch::core::position2d<short>(x, y), 1);
        return true;

    case 3:
        isDown = false;
        touchEnded(glitch::core::position2d<short>(x, y), 1);
        return true;

    case 6:
        if (!isDown)
            return false;
        touchMoved(glitch::core::position2d<short>(x, y), 1);
        return true;
    }

    return false;
}

TouchScreenMacOSX::TouchScreenMacOSX(glitch::core::rect<short> rect)
    : TouchScreenBase(ET_0)
{
    if (Singleton[0])
        printf("assert %s failed(%d) %s\n", "0 == Singleton", 0x1a,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/IO/TouchScreen/TouchScreenMacOSX.cpp");

    Singleton[0] = this;

    m_rect = rect;
}

TouchScreenMacOSX::~TouchScreenMacOSX()
{
    if (!Singleton[0])
        printf("assert %s failed(%d) %s\n", "Singleton", 0x20,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/IO/TouchScreen/TouchScreenMacOSX.cpp");

    Singleton[0] = 0;
}

void TouchScreenMacOSX::OnInterrupt()
{
    isDown = false;
}

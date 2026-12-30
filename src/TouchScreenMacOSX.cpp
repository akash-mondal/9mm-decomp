#include "game/TouchScreenMacOSX.h"
#include "glitch/SEvent.h"
#include "glitch/core/position2d.h"
#include "glitch/core/rect.h"
#include <stdio.h>

extern char vt_0052af08[];
extern char vt_0052af40[];

bool TouchScreenMacOSX::isDown = false;
TouchScreenMacOSX *TouchScreenMacOSX::Singleton[7] = {};

void TouchScreenMacOSX::OnInterrupt()
{
    isDown = false;
}

TouchScreenMacOSX::TouchScreenMacOSX(glitch::core::rect<short> rect)
    : TouchScreenBase(ET_0)
{
    *reinterpret_cast<void **>(this) = vt_0052af08;
    *reinterpret_cast<void **>(static_cast<glitch::IEventReceiver *>(this)) = vt_0052af40;

    if (Singleton[0])
        printf("assert %s failed(%d) %s\n", "0 == Singleton", 0x1a,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/IO/TouchScreen/TouchScreenMacOSX.cpp");

    Singleton[0] = this;

    m_rect = rect.m_unk_0;
    m_unk_A = rect.m_unk_4;
    m_unk_C = rect.m_unk_8;
    m_unk_E = rect.m_unk_C;
}

TouchScreenMacOSX::~TouchScreenMacOSX()
{
    if (!Singleton[0])
        printf("assert %s failed(%d) %s\n", "Singleton", 0x20,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/IO/TouchScreen/TouchScreenMacOSX.cpp");

    Singleton[0] = 0;
}

bool TouchScreenMacOSX::onEvent(const glitch::SEvent &event)
{
    if (event.m_unk_0 != 1)
        return false;

    const glitch::core::position2d<short> position(event.m_mouseX, event.m_mouseY);
    if (position.X >= m_rect && position.Y >= m_unk_A &&
        position.X <= m_unk_C && position.Y <= m_unk_E) {
        switch (event.m_mouseEvent) {
        case 0:
            isDown = true;
            touchBegan(position, 1);
            return true;

        case 3:
            isDown = false;
            touchEnded(position, 1);
            return true;

        case 6:
            if (!isDown)
                return false;
            touchMoved(position, 1);
            return true;

        default:
            return false;
        }
    }

    if (isDown) {
        isDown = false;
        touchEnded(position, 1);
    }

    return false;
}

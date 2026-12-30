#include "game/RotateJoystick.h"
#include "game/EvAcceleration.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"
#include "game/GlobalEventManager.h"

void RotateJoystick::onEvent(float x, float y, float z, float gx, float gy, float gz)
{
    float diffX = m_unk_14 - x;
    if (diffX < 0.0f) {
        diffX = -diffX;
    }
    if (static_cast<double>(diffX) > 0.02) {
        m_unk_14 = x;
    }

    float diffY = m_unk_18 - y;
    if (diffY < 0.0f) {
        diffY = -diffY;
    }
    if (static_cast<double>(diffY) > 0.02) {
        m_unk_18 = y;
    }

    float diffZ = m_unk_1C - z;
    if (diffZ < 0.0f) {
        diffZ = -diffZ;
    }
    if (static_cast<double>(diffZ) > 0.02) {
        m_unk_1C = z;
    }

    if (this == FlashManager::GetInstance()->GetEvManager()->GetObject(5)) {
        EvAcceleration ev;
        ev.m_unk_4 = 0x10;
        ev.m_unk_8 = m_unk_14;
        ev.m_unk_C = m_unk_18;
        ev.m_unk_10 = m_unk_1C;
        ev.m_unk_14 = gx;
        ev.m_unk_18 = gy;
        ev.m_unk_1C = gz;

        if (!GlobalEventManager::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b,
                   "../../src/Gameplay/Core/EventsManager/EventManager.h");
        }
        GlobalEventManager::Singleton->raiseAsync(ev);
    }
}

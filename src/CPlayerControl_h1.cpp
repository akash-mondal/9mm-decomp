#include "game/CPlayerControl.h"
#include "game/GlobalEventManager.h"
#include <cstdio>

void CPlayerControl::EnablePlayerControl(bool enabled)
{
    EnablePlayerRotate(enabled);
    const unsigned int events[] = {0, 1, 2, 13, 14, 7, 23, 24, 25, 26, 27, 15, 5, 3, 4};
    for (unsigned int index = 0; index < sizeof(events) / sizeof(events[0]); ++index) {
        if (!GlobalEventManager::Singleton) {
            std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 107,
                        "../../src/Gameplay/Core/EventsManager/EventManager.h");
        }
        if (enabled)
            GlobalEventManager::Singleton->attach(events[index], this);
        else
            GlobalEventManager::Singleton->detach(events[index], this);
    }
}

#include "game/CPlayerControl.h"
#include "game/GlobalEventManager.h"
#include <cstdio>
#include "game/EventManager.h"
#include "functions.h"
#include "globals.h"

void CPlayerControl::EnablePlayerControl(bool enabled)
{
    EnablePlayerRotate(enabled);
    GlobalEventManager **globalEventManager = static_cast<GlobalEventManager **>(&GlobalEventManager::Singleton);
    if (enabled) {
        if (!GlobalEventManager::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b, "../../src/Gameplay/Core/EventsManager/EventManager.h");
        }
        (*globalEventManager)->attach(0, this);
        if (!*globalEventManager) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b, "../../src/Gameplay/Core/EventsManager/EventManager.h");
        }
        (*globalEventManager)->attach(1, this);
        if (!*globalEventManager) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b, "../../src/Gameplay/Core/EventsManager/EventManager.h");
        }
        (*globalEventManager)->attach(2, this);
        if (!*globalEventManager) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b, "../../src/Gameplay/Core/EventsManager/EventManager.h");
        }
        (*globalEventManager)->attach(0xd, this);
        if (!*globalEventManager) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b, "../../src/Gameplay/Core/EventsManager/EventManager.h");
        }
        (*globalEventManager)->attach(0xe, this);
        if (!*globalEventManager) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b, "../../src/Gameplay/Core/EventsManager/EventManager.h");
        }
        (*globalEventManager)->attach(7, this);
        if (!*globalEventManager) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b, "../../src/Gameplay/Core/EventsManager/EventManager.h");
        }
        (*globalEventManager)->attach(0x17, this);
        if (!*globalEventManager) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b, "../../src/Gameplay/Core/EventsManager/EventManager.h");
        }
        (*globalEventManager)->attach(0x18, this);
        if (!*globalEventManager) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b, "../../src/Gameplay/Core/EventsManager/EventManager.h");
        }
        (*globalEventManager)->attach(0x19, this);
        if (!*globalEventManager) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b, "../../src/Gameplay/Core/EventsManager/EventManager.h");
        }
        (*globalEventManager)->attach(0x1a, this);
        if (!*globalEventManager) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b, "../../src/Gameplay/Core/EventsManager/EventManager.h");
        }
        (*globalEventManager)->attach(0x1b, this);
        if (!*globalEventManager) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b, "../../src/Gameplay/Core/EventsManager/EventManager.h");
        }
        (*globalEventManager)->attach(0xf, this);
        if (!*globalEventManager) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b, "../../src/Gameplay/Core/EventsManager/EventManager.h");
        }
        (*globalEventManager)->attach(5, this);
        if (!*globalEventManager) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b, "../../src/Gameplay/Core/EventsManager/EventManager.h");
        }
        (*globalEventManager)->attach(3, this);
        if (!*globalEventManager) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b, "../../src/Gameplay/Core/EventsManager/EventManager.h");
        }
        (*globalEventManager)->attach(4, this);
        return;
    }
    if (!GlobalEventManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b, "../../src/Gameplay/Core/EventsManager/EventManager.h");
    }
    (*globalEventManager)->detach(0, this);
    if (!*globalEventManager) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b, "../../src/Gameplay/Core/EventsManager/EventManager.h");
    }
    (*globalEventManager)->detach(1, this);
    if (!*globalEventManager) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b, "../../src/Gameplay/Core/EventsManager/EventManager.h");
    }
    (*globalEventManager)->detach(2, this);
    if (!*globalEventManager) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b, "../../src/Gameplay/Core/EventsManager/EventManager.h");
    }
    (*globalEventManager)->detach(0xd, this);
    if (!*globalEventManager) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b, "../../src/Gameplay/Core/EventsManager/EventManager.h");
    }
    (*globalEventManager)->detach(0xe, this);
    if (!*globalEventManager) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b, "../../src/Gameplay/Core/EventsManager/EventManager.h");
    }
    (*globalEventManager)->detach(7, this);
    if (!*globalEventManager) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b, "../../src/Gameplay/Core/EventsManager/EventManager.h");
    }
    (*globalEventManager)->detach(0x17, this);
    if (!*globalEventManager) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b, "../../src/Gameplay/Core/EventsManager/EventManager.h");
    }
    (*globalEventManager)->detach(0x18, this);
    if (!*globalEventManager) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b, "../../src/Gameplay/Core/EventsManager/EventManager.h");
    }
    (*globalEventManager)->detach(0x19, this);
    if (!*globalEventManager) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b, "../../src/Gameplay/Core/EventsManager/EventManager.h");
    }
    (*globalEventManager)->detach(0x1a, this);
    if (!*globalEventManager) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b, "../../src/Gameplay/Core/EventsManager/EventManager.h");
    }
    (*globalEventManager)->detach(0x1b, this);
    if (!*globalEventManager) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b, "../../src/Gameplay/Core/EventsManager/EventManager.h");
    }
    (*globalEventManager)->detach(0xf, this);
    if (!*globalEventManager) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b, "../../src/Gameplay/Core/EventsManager/EventManager.h");
    }
    (*globalEventManager)->detach(5, this);
    if (!*globalEventManager) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b, "../../src/Gameplay/Core/EventsManager/EventManager.h");
    }
    (*globalEventManager)->detach(3, this);
    if (!*globalEventManager) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b, "../../src/Gameplay/Core/EventsManager/EventManager.h");
    }
    (*globalEventManager)->detach(4, this);
}

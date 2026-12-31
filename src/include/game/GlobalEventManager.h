#pragma once
#include "std.h"
#include "fwd.h"
#include "game/SourceRoot.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/EventManager.h"
#include "game/IUpdatable.h"

// the spelling of the include decides how __FILE__ looks in the assertion
#ifndef EVENT_MANAGER_FILE
#define EVENT_MANAGER_FILE SOURCE_ROOT "../../src/Gameplay/Core/EventsManager/EventManager.h"
#endif

// size 0x44
struct GlobalEventManager : EventManager, IUpdatable {
    virtual ~GlobalEventManager(); // slot +0x00 0xe734e
    HEADER_INLINE virtual void update(float); // slot +0x10 0xe82aa

    GlobalEventManager(); // 0xe73d6

    static GlobalEventManager *Singleton; // 0x518c18
    static GlobalEventManager *GetInstance()
    {
        if (!Singleton)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 107, EVENT_MANAGER_FILE);
        return Singleton;
    }
};
SIZE_IS(GlobalEventManager, 0x44);

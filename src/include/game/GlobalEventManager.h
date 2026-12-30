#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/EventManager.h"
#include "game/IUpdatable.h"

// size 0x44
struct GlobalEventManager : EventManager, IUpdatable {
    virtual ~GlobalEventManager(); // slot +0x00 0xe734e
    virtual void update(float); // slot +0x10 0xe82aa

    GlobalEventManager(); // 0xe73d6

    static GlobalEventManager *Singleton; // 0x518c18
};
SIZE_IS(GlobalEventManager, 0x44);

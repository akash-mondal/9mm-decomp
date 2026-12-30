#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/GameObjectState.h"

// size 0x24
struct IdleState : GameObjectState {
    virtual ~IdleState(); // slot +0x00 0xdb76a
    virtual void FreeData(); // slot +0x08 0xdb794

    IdleState(StateAutomat &, const Structs::IdleState &, CGameObject *); // 0xdb7d0
};
SIZE_IS(IdleState, 0x24);

#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/StateAutomat.h"

// size 0x24
struct GameObjectState : StateAutomat::State {
    virtual ~GameObjectState(); // slot +0x00 0xdb72e
    virtual void FreeData(); // slot +0x08 0xdb6fe

    GameObjectState(StateAutomat &, const Structs::GameObjectState &, CGameObject *); // 0xdb79e

    CGameObject *m_gameObject; // +0x20
};
SIZE_IS(GameObjectState, 0x24);
AT(GameObjectState, m_gameObject, 0x20);

#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponent.h"
#include "game/IEventRecv.h"

// size 0x1C
struct CActorsCollisionComponent : IComponent, IEventRecv {
    virtual ~CActorsCollisionComponent(); // slot +0x00 0x827f2
    virtual void OnEvent(int, const void *); // slot +0x08 0x826ba
    virtual int GetType() const; // slot +0x0C 0x826aa
    virtual void Load(CMemoryStream *); // slot +0x10 0x82832
    virtual void Init(); // slot +0x14 0x82786
    virtual void Update(int); // slot +0x20 0x826b4
    virtual void onEvent(const IEvent *, const EventManager *); // slot +0x3C 0x826ca

    CActorsCollisionComponent(CGameObject *); // 0x82882
    float GetRadius() const; // 0x826d0
    float GetHeight() const; // 0x826de
    void SetCrouching(bool); // 0x826fa

    CComponentActorsCollision *m_componentActorsCollision; // +0x14
    bool m_unk_18; // +0x18
};
SIZE_IS(CActorsCollisionComponent, 0x1C);
AT(CActorsCollisionComponent, m_componentActorsCollision, 0x14);
AT(CActorsCollisionComponent, m_unk_18, 0x18);

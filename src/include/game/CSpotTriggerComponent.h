#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponent.h"

// size 0x24
struct CSpotTriggerComponent : IComponent {
    virtual ~CSpotTriggerComponent(); // slot +0x00 0xdb224
    HEADER_INLINE virtual int GetType() const; // slot +0x0C 0xdb606
    virtual void Load(CMemoryStream *); // slot +0x10 0xdb260
    virtual void Init(); // slot +0x14 0xdb48e
    virtual void ReInit(); // slot +0x18 0xdb1a4
    virtual void ResetComponent(); // slot +0x1C 0xdb1c8
    virtual void Update(int); // slot +0x20 0xdb3d8
    HEADER_INLINE virtual void Enable(bool); // slot +0x38 0xdb610

    CSpotTriggerComponent(CGameObject *); // 0xdb2e4
    void ExecuteOnExitScript(); // 0xdb308
    void ExecuteOnEnterScript(); // 0xdb370

    int m_unk_10; // +0x10
    int m_unk_14; // +0x14
    int m_unk_18; // +0x18
    bool m_unk_1C; // +0x1C
    CComponentSpotTrigger *m_componentSpotTrigger; // +0x20
};
SIZE_IS(CSpotTriggerComponent, 0x24);
AT(CSpotTriggerComponent, m_unk_10, 0x10);
AT(CSpotTriggerComponent, m_unk_18, 0x18);
AT(CSpotTriggerComponent, m_componentSpotTrigger, 0x20);

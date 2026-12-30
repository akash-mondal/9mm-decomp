#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponent.h"

// size 0x14
struct CAffectableComponent : IComponent {
    virtual ~CAffectableComponent(); // slot +0x00 0x829b0
    HEADER_INLINE virtual int GetType() const; // slot +0x0C 0x82b26
    virtual void Load(CMemoryStream *); // slot +0x10 0x829ec
    virtual void Init(); // slot +0x14 0x82950
    virtual void ReInit(); // slot +0x18 0x82956
    virtual void ResetComponent(); // slot +0x1C 0x82964
    virtual void Update(int); // slot +0x20 0x82972
    HEADER_INLINE virtual void Enable(bool); // slot +0x38 0x82b30

    CAffectableComponent(CGameObject *); // 0x82b02
    void GetHit(); // 0x82a6a

    CComponentAffectable *m_componentAffectable; // +0x10
};
SIZE_IS(CAffectableComponent, 0x14);
AT(CAffectableComponent, m_componentAffectable, 0x10);

#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponent.h"

// size 0x1C
struct CDecalComponent : IComponent {
    virtual ~CDecalComponent(); // slot +0x00 0x96ee6
    HEADER_INLINE virtual int GetType() const; // slot +0x0C 0x9707c
    virtual void Load(CMemoryStream *); // slot +0x10 0x96f22
    virtual void Init(); // slot +0x14 0x96dcc
    virtual void ReInit(); // slot +0x18 0x96db0
    virtual void ResetComponent(); // slot +0x1C 0x96dbe
    virtual void Update(int); // slot +0x20 0x96ffe
    HEADER_INLINE virtual void Enable(bool); // slot +0x38 0x97086

    CDecalComponent(CGameObject *); // 0x97050
    void Activate(); // 0x96e02
    void SetScaleTarget(float); // 0x96e76

    CComponentDecal *m_componentDecal; // +0x10
    float m_unk_14; // +0x14
    float m_unk_18; // +0x18
};
SIZE_IS(CDecalComponent, 0x1C);
AT(CDecalComponent, m_componentDecal, 0x10);
AT(CDecalComponent, m_unk_18, 0x18);

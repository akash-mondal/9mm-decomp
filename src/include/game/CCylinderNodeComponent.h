#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/CComponentBuiltinCylinder.h"
#include "game/IComponent.h"

// size 0x44
struct CCylinderNodeComponent : IComponent {
    virtual ~CCylinderNodeComponent(); // slot +0x00 0x956ca
    HEADER_INLINE virtual int GetType() const; // slot +0x0C 0x957d0
    virtual void Load(CMemoryStream *); // slot +0x10 0x95696
    virtual void Init(); // slot +0x14 0x9565c
    virtual void ReInit(); // slot +0x18 0x953fe
    virtual void Update(int); // slot +0x20 0x953f8

    CCylinderNodeComponent(CGameObject *); // 0x956ee

    CComponentBuiltinCylinder m_componentBuiltinCylinder; // +0x10
};
SIZE_IS(CCylinderNodeComponent, 0x44);
AT(CCylinderNodeComponent, m_componentBuiltinCylinder, 0x10);

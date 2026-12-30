#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/CComponentBuiltinPlane.h"
#include "game/IComponent.h"

// size 0x24
struct CPlaneNodeComponent : IComponent {
    virtual ~CPlaneNodeComponent(); // slot +0x00 0x96bd0
    HEADER_INLINE virtual int GetType() const; // slot +0x0C 0x96cde
    virtual void Load(CMemoryStream *); // slot +0x10 0x96b9c
    virtual void Init(); // slot +0x14 0x96a16
    virtual void Update(int); // slot +0x20 0x96a10

    CPlaneNodeComponent(CGameObject *); // 0x96bf4

    CComponentBuiltinPlane m_componentBuiltinPlane; // +0x10
};
SIZE_IS(CPlaneNodeComponent, 0x24);
AT(CPlaneNodeComponent, m_componentBuiltinPlane, 0x10);

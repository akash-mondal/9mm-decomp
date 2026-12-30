#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/CComponentBuiltinBox.h"
#include "game/IComponent.h"

// size 0x50
struct CBoxNodeComponent : IComponent {
    virtual ~CBoxNodeComponent(); // slot +0x00 0x94cf6
    HEADER_INLINE virtual int GetType() const; // slot +0x0C 0x94e08
    virtual void Load(CMemoryStream *); // slot +0x10 0x94cc2
    virtual void Init(); // slot +0x14 0x949b8
    virtual void Update(int); // slot +0x20 0x949b2

    CBoxNodeComponent(CGameObject *); // 0x94d1a

    CComponentBuiltinBox m_componentBuiltinBox; // +0x10
};
SIZE_IS(CBoxNodeComponent, 0x50);
AT(CBoxNodeComponent, m_componentBuiltinBox, 0x10);

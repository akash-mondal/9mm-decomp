#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponent.h"

// size 0x14
struct CItemsDroppableComponent : IComponent {
    virtual ~CItemsDroppableComponent(); // slot +0x00 0xa7bd0
    HEADER_INLINE virtual int GetType() const; // slot +0x0C 0xa7dd8
    virtual void Load(CMemoryStream *); // slot +0x10 0xa7c0c
    virtual void Init(); // slot +0x14 0xa7ace
    virtual void ReInit(); // slot +0x18 0xa7ad4
    virtual void ResetComponent(); // slot +0x1C 0xa7ada
    virtual void Update(int); // slot +0x20 0xa7ae0
    HEADER_INLINE virtual void Enable(bool); // slot +0x38 0xa7de2

    CItemsDroppableComponent(CGameObject *); // 0xa7db4
    void DropItem(int) const; // 0xa7ae6
    void DropItems(); // 0xa7c98

    CComponentItemsDroppable *m_componentItemsDroppable; // +0x10
};
SIZE_IS(CItemsDroppableComponent, 0x14);
AT(CItemsDroppableComponent, m_componentItemsDroppable, 0x10);

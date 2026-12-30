#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponent.h"

// size 0x14
struct CLensFlareComponent : IComponent {
    virtual ~CLensFlareComponent(); // slot +0x00 0xa8cb0
    virtual void OnEvent(int, const void *); // slot +0x08 0xa8c78
    HEADER_INLINE virtual int GetType() const; // slot +0x0C 0xa8d6a
    virtual void Load(CMemoryStream *); // slot +0x10 0xa8d04
    virtual void Update(int); // slot +0x20 0xa8c72

    CLensFlareComponent(CGameObject *); // 0xa8ce0

    CComponentLensFlare *m_componentLensFlare; // +0x10
};
SIZE_IS(CLensFlareComponent, 0x14);
AT(CLensFlareComponent, m_componentLensFlare, 0x10);

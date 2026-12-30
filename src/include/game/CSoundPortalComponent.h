#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponent.h"
#include "glitch/core/plane3d.h"

// size 0x24
struct CSoundPortalComponent : IComponent {
    virtual ~CSoundPortalComponent(); // slot +0x00 0x12c202
    HEADER_INLINE virtual int GetType() const; // slot +0x0C 0x12c3aa
    virtual void Load(CMemoryStream *); // slot +0x10 0x12c32e
    virtual void Init(); // slot +0x14 0x12c0f8
    virtual void ReInit(); // slot +0x18 0x12bfa8
    virtual void ResetComponent(); // slot +0x1C 0x12bfae
    virtual void Update(int); // slot +0x20 0x12c23e
    HEADER_INLINE virtual void Enable(bool); // slot +0x38 0x12c3b4

    CSoundPortalComponent(CGameObject *); // 0x12bf60
    int PlayerHasPassedThrough() const; // 0x12bfb4

    glitch::core::plane3df m_unk_10; // +0x10
    CComponentSoundPortal *m_componentSoundPortal; // +0x20
};
SIZE_IS(CSoundPortalComponent, 0x24);
AT(CSoundPortalComponent, m_unk_10, 0x10);
AT(CSoundPortalComponent, m_componentSoundPortal, 0x20);

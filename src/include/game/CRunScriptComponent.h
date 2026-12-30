#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponent.h"

// size 0x18
struct CRunScriptComponent : IComponent {
    virtual ~CRunScriptComponent(); // slot +0x00 0xdae56
    virtual void OnEvent(int, const void *); // slot +0x08 0xdaf42
    HEADER_INLINE virtual int GetType() const; // slot +0x0C 0xdb0f8
    virtual void Load(CMemoryStream *); // slot +0x10 0xdae86
    virtual void Init(); // slot +0x14 0xdae10
    virtual void ReInit(); // slot +0x18 0xdafb4
    virtual void ResetComponent(); // slot +0x1C 0xdae00
    virtual void Update(int); // slot +0x20 0xdae1e

    CRunScriptComponent(CGameObject *); // 0xdb0ce

    CComponentRunScript *m_componentRunScript; // +0x10
    int m_unk_14; // +0x14
};
SIZE_IS(CRunScriptComponent, 0x18);
AT(CRunScriptComponent, m_componentRunScript, 0x10);
AT(CRunScriptComponent, m_unk_14, 0x14);

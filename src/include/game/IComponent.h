#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponentEventListener.h"

// size about 0x10 (never allocated alone)
struct IComponent : IComponentEventListener {
    IComponent(CGameObject *gameObject) : m_gameObject(gameObject), m_unk_8(0), m_unk_C(0), m_unk_D(1) {}
    HEADER_INLINE virtual ~IComponent() HEADER_EMPTY_BODY // slot +0x00 0x6570c
    HEADER_INLINE virtual void OnEvent(int, const void *); // slot +0x08 0x65426
    HEADER_INLINE virtual void Load(CMemoryStream *); // slot +0x10 0x6540e
    HEADER_INLINE virtual void Init(); // slot +0x14 0x65414
    HEADER_INLINE virtual void ReInit(); // slot +0x18 0x6541a
    HEADER_INLINE virtual void ResetComponent(); // slot +0x1C 0x65420
    virtual void Update(int) = 0; // slot +0x20
    HEADER_INLINE virtual void SetVisible(bool); // slot +0x24 0x6542c
    HEADER_INLINE virtual bool CanBeParalyzed(); // slot +0x28 0x65432
    HEADER_INLINE virtual void SaveSave(CMemoryStream *); // slot +0x2C 0x65592
    HEADER_INLINE virtual void SaveLoad(CMemoryStream *); // slot +0x30 0x6557a
    HEADER_INLINE virtual void RenderDebug(); // slot +0x34 0x6543c
    HEADER_INLINE virtual void Enable(bool); // slot +0x38 0x65442

    CGameObject *m_gameObject; // +0x4
    void *m_unk_8; // +0x8
    unsigned char m_unk_C; // +0xC
    bool m_unk_D; // +0xD
    bool m_immortal; // +0xE
    char pad_F[1]; // +0xF
};
SIZE_IS(IComponent, 0x10); // estimated
AT(IComponent, m_gameObject, 0x4);
AT(IComponent, m_unk_C, 0xC);
AT(IComponent, m_immortal, 0xE);

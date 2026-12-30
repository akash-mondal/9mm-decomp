#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/CComponentListenerArray.h"
#include "game/IComponent.h"
#include "glitch/core/vector3d.h"

// size 0xD0
struct CJumpComponent : IComponent {
    virtual ~CJumpComponent(); // slot +0x00 0xa821c
    virtual void OnEvent(int, const void *); // slot +0x08 0xa8216
    HEADER_INLINE virtual int GetType() const; // slot +0x0C 0xa86ec
    virtual void Load(CMemoryStream *); // slot +0x10 0xa8572
    virtual void Init(); // slot +0x14 0xa80e0
    virtual void Update(int); // slot +0x20 0xa8256

    CJumpComponent(CGameObject *); // 0xa84ae
    void GetNextPoint(glitch::core::vector3df &, float); // 0xa8104

    int m_unk_10; // +0x10
    CComponentListenerArray m_componentListenerArray; // +0x14
    CComponentJump *m_componentJump; // +0x48
    float m_unk_4C; // +0x4C
    float m_unk_50; // +0x50
    float m_unk_54; // +0x54
    float m_unk_58; // +0x58
    float m_unk_5C; // +0x5C
    float m_unk_60; // +0x60
    float m_unk_64; // +0x64
    float m_unk_68; // +0x68
    int m_unk_6C; // +0x6C
    int m_unk_70; // +0x70
    int m_unk_74; // +0x74
    float m_unk_78; // +0x78
    float m_unk_7C; // +0x7C
    float m_unk_80; // +0x80
    float m_unk_84; // +0x84
    float m_unk_88; // +0x88
    float m_unk_8C; // +0x8C
    float m_unk_90; // +0x90
    float m_unk_94; // +0x94
    float m_unk_98; // +0x98
    glitch::core::vector3df m_unk_9C; // +0x9C
    glitch::core::vector3df m_unk_A8; // +0xA8
    glitch::core::vector3df m_unk_B4; // +0xB4
    glitch::core::vector3df m_unk_C0; // +0xC0
    bool m_unk_CC; // +0xCC
};
SIZE_IS(CJumpComponent, 0xD0);
AT(CJumpComponent, m_unk_10, 0x10);
AT(CJumpComponent, m_unk_78, 0x78);
AT(CJumpComponent, m_unk_CC, 0xCC);

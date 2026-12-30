#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponent.h"
#include "glitch/core/vector3d.h"

// size 0x8C
struct CDebugDrawComponent : IComponent {
    struct DebugCapsule;
    // size 0x90
    struct DebugCapsule {
        HEADER_INLINE DebugCapsule(const CDebugDrawComponent::DebugCapsule &); // 0x961de
        HEADER_INLINE void operator=(const CDebugDrawComponent::DebugCapsule &); // 0x962d8

        int m_unk_0; // +0x0
        int m_unk_4; // +0x4
        int m_unk_8; // +0x8
        int m_unk_C; // +0xC
        int m_unk_10; // +0x10
        int m_unk_14; // +0x14
        int m_unk_18; // +0x18
        int m_unk_1C; // +0x1C
        int m_unk_20; // +0x20
        int m_unk_24; // +0x24
        int m_unk_28; // +0x28
        int m_unk_2C; // +0x2C
        int m_unk_30; // +0x30
        int m_unk_34; // +0x34
        int m_unk_38; // +0x38
        int m_unk_3C; // +0x3C
        int m_unk_40; // +0x40
        int m_unk_44; // +0x44
        int m_unk_48; // +0x48
        int m_unk_4C; // +0x4C
        int m_unk_50; // +0x50
        int m_unk_54; // +0x54
        int m_unk_58; // +0x58
        int m_unk_5C; // +0x5C
        int m_unk_60; // +0x60
        int m_unk_64; // +0x64
        int m_unk_68; // +0x68
        int m_unk_6C; // +0x6C
        int m_unk_70; // +0x70
        int m_unk_74; // +0x74
        int m_unk_78; // +0x78
        int m_unk_7C; // +0x7C
        int m_unk_80; // +0x80
        int m_unk_84; // +0x84
        int m_unk_88; // +0x88
        int m_unk_8C; // +0x8C
    };
    virtual ~CDebugDrawComponent(); // slot +0x00 0x95a4c
    virtual void OnEvent(int, const void *); // slot +0x08 0x95a46
    HEADER_INLINE virtual int GetType() const; // slot +0x0C 0x961d4
    virtual void Load(CMemoryStream *); // slot +0x10 0x95ac6
    virtual void Init(); // slot +0x14 0x9601c
    virtual void Update(int); // slot +0x20 0x95b18

    CDebugDrawComponent(CGameObject *); // 0x95960
    void SetVisiblityCircle(float, float); // 0x959f8
    void SetMeleeCircle(float, float); // 0x95a26
    void Draw(); // 0x95c4e

    CComponentDebugDraw *m_componentDebugDraw; // +0x10
    glitch::core::vector3df m_unk_14; // +0x14
    int m_unk_20; // +0x20
    int m_unk_24; // +0x24
    float m_unk_28; // +0x28
    glitch::core::vector3df m_unk_2C; // +0x2C
    float m_unk_38; // +0x38
    float m_unk_3C; // +0x3C
    float m_unk_40; // +0x40
    glitch::core::vector3df m_unk_44; // +0x44
    int m_unk_50; // +0x50
    int m_unk_54; // +0x54
    float m_unk_58; // +0x58
    int m_unk_5C; // +0x5C
    int m_unk_60; // +0x60
    int m_unk_64; // +0x64
    float m_unk_68; // +0x68
    char pad_6C[4]; // +0x6C
    float m_unk_70; // +0x70
    std::vector<CDebugDrawComponent::DebugCapsule> m_unk_74; // +0x74
    std::vector<glitch::core::line3df> m_unk_80; // +0x80
};
SIZE_IS(CDebugDrawComponent, 0x8C);
AT(CDebugDrawComponent, m_componentDebugDraw, 0x10);
AT(CDebugDrawComponent, m_unk_50, 0x50);
AT(CDebugDrawComponent, m_unk_80, 0x80);
SIZE_IS(CDebugDrawComponent::DebugCapsule, 0x90);
AT(CDebugDrawComponent::DebugCapsule, m_unk_0, 0x0);
AT(CDebugDrawComponent::DebugCapsule, m_unk_48, 0x48);
AT(CDebugDrawComponent::DebugCapsule, m_unk_8C, 0x8C);

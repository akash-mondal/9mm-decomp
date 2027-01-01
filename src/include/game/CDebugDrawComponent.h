#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponent.h"
#include "game/Circle.h"
#include "glitch/core/vector3d.h"

// size 0x8C
struct CDebugDrawComponent : IComponent {
    struct DebugCapsule;
    // size 0x90
    struct DebugCapsule {
        // copy constructor (0x961de) and assignment (0x962d8) are the generated ones
        Circle m_unk_0; // +0x0
        Circle m_unk_30; // +0x30
        Circle m_unk_60; // +0x60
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
    void AddLine(const glitch::core::line3df &line); // not in the program: unused, removed by the linker

    CComponentDebugDraw *m_componentDebugDraw; // +0x10
    Circle m_unk_14; // +0x14
    Circle m_unk_44; // +0x44
    std::vector<CDebugDrawComponent::DebugCapsule> m_unk_74; // +0x74
    std::vector<glitch::core::line3df> m_unk_80; // +0x80
};
SIZE_IS(CDebugDrawComponent, 0x8C);
AT(CDebugDrawComponent, m_componentDebugDraw, 0x10);
AT(CDebugDrawComponent, m_unk_44, 0x44);
AT(CDebugDrawComponent, m_unk_80, 0x80);
SIZE_IS(CDebugDrawComponent::DebugCapsule, 0x90);
AT(CDebugDrawComponent::DebugCapsule, m_unk_60, 0x60);

#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/CComponentListenerArray.h"
#include "game/IComponent.h"
#include "glitch/core/line3d.h"
#include "glitch/core/triangle3d.h"
#include "glitch/core/vector3d.h"

// size 0xB4
struct CAwarenessComponent : IComponent {
    virtual ~CAwarenessComponent(); // slot +0x00 0x85f6a
    virtual void OnEvent(int, const void *); // slot +0x08 0x85cf2
    virtual int GetType() const; // slot +0x0C 0x85cda
    virtual void Load(CMemoryStream *); // slot +0x10 0x85fa4
    virtual void Init(); // slot +0x14 0x85ce4
    virtual void ReInit(); // slot +0x18 0x85f46
    virtual void ResetComponent(); // slot +0x1C 0x85db0
    virtual IComponentBase *Update(int); // slot +0x20 0x867e2

    CAwarenessComponent(CGameObject *); // 0x867fe
    float GetMeleeRange(); // 0x85cf8
    void SetCurrentTarget(CGameObject *); // 0x85d06
    void Alert(bool, bool); // 0x85df0
    bool IsFacingTarget(CGameObject *); // 0x86058
    void DetectTarget(CTarget &); // 0x86120
    void DetectTarget(); // 0x86502

    glitch::core::triangle3df m_unk_10; // +0x10
    glitch::core::line3df m_unk_34; // +0x34
    CComponentAwareness *m_componentAwareness; // +0x4C
    int m_unk_50; // +0x50
    bool m_unk_54; // +0x54
    bool m_unk_55; // +0x55
    bool m_unk_56; // +0x56
    bool m_unk_57; // +0x57
    bool m_unk_58; // +0x58
    bool m_unk_59; // +0x59
    bool m_unk_5A; // +0x5A
    float m_unk_5C; // +0x5C
    float m_unk_60; // +0x60
    int m_unk_64; // +0x64
    glitch::core::vector3df m_unk_68; // +0x68
    CZone *m_zone; // +0x74
    CGameObject *m_unk_78; // +0x78
    CGameObject *m_unk_7C; // +0x7C
    CComponentListenerArray m_componentListenerArray; // +0x80
};
SIZE_IS(CAwarenessComponent, 0xB4);
AT(CAwarenessComponent, m_unk_10, 0x10);
AT(CAwarenessComponent, m_unk_59, 0x59);
AT(CAwarenessComponent, m_componentListenerArray, 0x80);

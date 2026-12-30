#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponent.h"

// size 0x20
struct CJumpZoneComponent : IComponent {
    virtual ~CJumpZoneComponent(); // slot +0x00 0x12aad4
    virtual int GetType() const; // slot +0x0C 0x12a9a4
    virtual void Load(CMemoryStream *); // slot +0x10 0x12ab1e
    virtual void Init(); // slot +0x14 0x12aa20
    virtual IComponentBase *Update(int); // slot +0x20 0x12a9ae
    virtual void SaveSave(CMemoryStream *); // slot +0x2C 0x12aa08
    virtual void SaveLoad(CMemoryStream *); // slot +0x30 0x12a9f0

    CJumpZoneComponent(CGameObject *); // 0x12ad7a
    bool CheckIntersection(const Capsule &); // 0x12a9b4
    bool CheckCinematicCamera(); // 0x12a9d4
    static bool CheckTarget(CGameObject *, glitch::core::vector3df, glitch::core::vector3df &, bool &); // 0x12ab9e

    CComponentJumpZone *m_componentJumpZone; // +0x10
    CTriggerShapeBox *m_triggerShapeBox; // +0x14
    char pad_18[4]; // +0x18
    int m_unk_1C; // +0x1C
};
SIZE_IS(CJumpZoneComponent, 0x20);
AT(CJumpZoneComponent, m_componentJumpZone, 0x10);
AT(CJumpZoneComponent, m_unk_1C, 0x1C);

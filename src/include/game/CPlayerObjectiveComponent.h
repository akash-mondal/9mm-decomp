#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponent.h"

// size 0x18
struct CPlayerObjectiveComponent : IComponent {
    virtual ~CPlayerObjectiveComponent(); // slot +0x00 0x13599c
    HEADER_INLINE virtual int GetType() const; // slot +0x0C 0x135a7c
    virtual void Load(CMemoryStream *); // slot +0x10 0x1359d8
    virtual void Init(); // slot +0x14 0x1357a0
    virtual void ReInit(); // slot +0x18 0x1356ee
    virtual void ResetComponent(); // slot +0x1C 0x1356fc
    virtual void Update(int); // slot +0x20 0x135826
    virtual void SaveSave(CMemoryStream *); // slot +0x2C 0x13592c
    virtual void SaveLoad(CMemoryStream *); // slot +0x30 0x1358e8
    HEADER_INLINE virtual void Enable(bool); // slot +0x38 0x135a86

    CPlayerObjectiveComponent(CGameObject *); // 0x135a50
    void SetAsCurrentObjective(); // 0x13570a
    bool PlayerIsInObjectiveRadius() const; // 0x1357be

    CComponentPlayerObjective *m_componentPlayerObjective; // +0x10
    bool m_unk_14; // +0x14
    bool m_unk_15; // +0x15
};
SIZE_IS(CPlayerObjectiveComponent, 0x18);
AT(CPlayerObjectiveComponent, m_componentPlayerObjective, 0x10);
AT(CPlayerObjectiveComponent, m_unk_15, 0x15);

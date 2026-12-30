#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponent.h"

// size 0x28
struct CMeleeCombatComponent : IComponent {
    virtual ~CMeleeCombatComponent(); // slot +0x00 0x12c600
    virtual int GetType() const; // slot +0x0C 0x12c3fa
    virtual void Load(CMemoryStream *); // slot +0x10 0x12c630
    virtual void Init(); // slot +0x14 0x12c404
    virtual void ResetComponent(); // slot +0x1C 0x12d2fe
    virtual IComponentBase *Update(int); // slot +0x20 0x12d16e

    CMeleeCombatComponent(CGameObject *); // 0x12c846
    void SetWeaponsVisible(bool); // 0x12c414
    bool MayStartCombat(); // 0x12c48c
    void AdjustPositions(); // 0x12c6a8
    void SetState(int); // 0x12c878

    CComponentMeleeCombat *m_componentMeleeCombat; // +0x10
    int m_unk_14; // +0x14
    int m_unk_18; // +0x18
    int m_unk_1C; // +0x1C
    int m_unk_20; // +0x20
    int m_unk_24; // +0x24
};
SIZE_IS(CMeleeCombatComponent, 0x28);
AT(CMeleeCombatComponent, m_componentMeleeCombat, 0x10);
AT(CMeleeCombatComponent, m_unk_1C, 0x1C);
AT(CMeleeCombatComponent, m_unk_24, 0x24);

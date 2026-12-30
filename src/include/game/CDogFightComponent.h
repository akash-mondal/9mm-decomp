#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponent.h"

// size 0x28
struct CDogFightComponent : IComponent {
    virtual ~CDogFightComponent(); // slot +0x00 0x135d92
    virtual void OnEvent(int, const void *); // slot +0x08 0x1367fe
    virtual int GetType() const; // slot +0x0C 0x135acc
    virtual void Load(CMemoryStream *); // slot +0x10 0x135dee
    virtual void Init(); // slot +0x14 0x135dc2
    virtual void ResetComponent(); // slot +0x1C 0x13686a
    virtual IComponentBase *Update(int); // slot +0x20 0x13688c

    CDogFightComponent(CGameObject *); // 0x135e6e
    void SetWeaponsVisible(bool); // 0x135ad6
    void AdjustPositions(); // 0x135b4e
    bool MayStartLeap(); // 0x135c0c
    void SetState(int); // 0x135e98

    static bool m_playFirstWinSound; // 0x518c5c

    CComponentDogFight *m_componentDogFight; // +0x10
    int m_unk_14; // +0x14
    int m_unk_18; // +0x18
    char pad_1C[4]; // +0x1C
    int m_unk_20; // +0x20
    int m_unk_24; // +0x24
};
SIZE_IS(CDogFightComponent, 0x28);
AT(CDogFightComponent, m_componentDogFight, 0x10);
AT(CDogFightComponent, m_unk_18, 0x18);
AT(CDogFightComponent, m_unk_24, 0x24);

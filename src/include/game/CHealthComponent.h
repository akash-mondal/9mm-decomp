#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/CComponentListenerArray.h"
#include "game/IComponent.h"

// size 0xE8
struct CHealthComponent : IComponent {
    virtual ~CHealthComponent(); // slot +0x00 0xa3588
    virtual void OnEvent(int, const void *); // slot +0x08 0xa391c
    virtual int GetType() const; // slot +0x0C 0xa33aa
    virtual void Load(CMemoryStream *); // slot +0x10 0xa4cb4
    virtual void Init(); // slot +0x14 0xa3c00
    virtual void ReInit(); // slot +0x18 0xa366a
    virtual void ResetComponent(); // slot +0x1C 0xa33a4
    virtual void Update(int); // slot +0x20 0xa343c
    HEADER_INLINE virtual bool CanBeParalyzed(); // slot +0x28 0xa4d30
    virtual void SaveSave(CMemoryStream *); // slot +0x2C 0xa361a
    virtual void SaveLoad(CMemoryStream *); // slot +0x30 0xa33c2

    CHealthComponent(CGameObject *); // 0xa37bc
    void SetImmortal(bool); // 0xa33b4
    void DropBloodStain() const; // 0xa3530
    void DropAnyItems() const; // 0xa355c
    static bool IsObjectDead(void *); // 0xa35fc
    void OnAnimationFinished(); // 0xa3880
    void GoToHurtState(const CDamage &); // 0xa392e
    float GetHealthModifier() const; // 0xa3aaa
    float GetMaxHealth() const; // 0xa3bca
    void GoToDeathState(const CDamage &); // 0xa3cae
    void ReceiveDamage(CDamage &); // 0xa40c0

    bool m_immortal; // +0xE, in the padding of IComponent
    CComponentHealth *m_componentHealth; // +0x10
    float m_unk_14; // +0x14
    int m_unk_18; // +0x18
    int m_unk_1C; // +0x1C
    std::vector<int> m_unk_20; // +0x20
    std::vector<int> m_unk_2C; // +0x2C
    CComponentListenerArray m_unk_38; // +0x38
    CComponentListenerArray m_unk_6C; // +0x6C
    CComponentListenerArray m_unk_A0; // +0xA0
    float m_unk_D4; // +0xD4
    int m_unk_D8; // +0xD8
    int m_unk_DC; // +0xDC
    int m_unk_E0; // +0xE0
    int m_unk_E4; // +0xE4
};
SIZE_IS(CHealthComponent, 0xE8);
AT(CHealthComponent, m_componentHealth, 0x10);
AT(CHealthComponent, m_unk_6C, 0x6C);
AT(CHealthComponent, m_unk_E4, 0xE4);

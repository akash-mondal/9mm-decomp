#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/FlashCharacter.h"
#include "game/IComponent.h"

// size 0x110
struct CPlayerBaseComponent : IComponent {
    virtual ~CPlayerBaseComponent(); // slot +0x00 0xc0458
    virtual void OnEvent(int, const void *); // slot +0x08 0xbff7a
    HEADER_INLINE virtual int GetType() const; // slot +0x0C 0xc10c0
    virtual void Load(CMemoryStream *); // slot +0x10 0xc0364
    virtual void Init(); // slot +0x14 0xbff48
    virtual void ResetComponent(); // slot +0x1C 0xbff9e
    virtual void Update(int); // slot +0x20 0xbff74
    virtual void Enable(bool); // slot +0x38 0xc04e4

    CPlayerBaseComponent(CGameObject *); // 0xc0778
    void ResetFootsteps(); // 0xbff80
    void StartRandomHurtEffect(); // 0xbffe4
    void ShowHurtDirection(CGameObject *); // 0xc01b4
    void ReceiveDamage(const CDamage &); // 0xc02e0
    void StartFootsteps(int, int, int); // 0xc0580
    void UpdateHurtEffects(); // 0xc059a
    void PlayBodyRollSound(); // 0xc08c2
    void PlayJumpStartSound(); // 0xc0a30
    void PlayFootstepSound(); // 0xc0ad4
    void ClearHurtEffects(); // 0xc0c28
    void RegenerateHealth(int); // 0xc0cca
    void UpdateBase(int); // 0xc0e14

    int m_unk_10; // +0x10
    int m_unk_14; // +0x14
    int m_unk_18; // +0x18
    int m_unk_1C; // +0x1C
    CGameObject *m_gameObject; // +0x20
    int m_unk_24; // +0x24
    CComponentPlayerBaseComponent *m_componentPlayerBaseComponent; // +0x28
    int m_unk_2C; // +0x2C
    int m_unk_30; // +0x30
    bool m_unk_34; // +0x34
    FlashCharacter m_unk_38; // +0x38
    int m_unk_60; // +0x60
    FlashCharacter m_unk_64; // +0x64
    int m_unk_8C; // +0x8C
    FlashCharacter m_unk_90; // +0x90
    int m_unk_B8; // +0xB8
    FlashCharacter m_unk_BC; // +0xBC
    FlashCharacter m_unk_E4; // +0xE4
    int m_unk_10C; // +0x10C
};
SIZE_IS(CPlayerBaseComponent, 0x110);
AT(CPlayerBaseComponent, m_unk_10, 0x10);
AT(CPlayerBaseComponent, m_unk_34, 0x34);
AT(CPlayerBaseComponent, m_unk_10C, 0x10C);

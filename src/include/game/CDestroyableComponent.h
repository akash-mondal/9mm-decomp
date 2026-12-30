#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponent.h"

// size 0x70
struct CDestroyableComponent : IComponent {
    virtual ~CDestroyableComponent(); // slot +0x00 0x9779a
    HEADER_INLINE virtual int GetType() const; // slot +0x0C 0x98104
    virtual void Load(CMemoryStream *); // slot +0x10 0x9807e
    virtual void Init(); // slot +0x14 0x97db8
    virtual void ReInit(); // slot +0x18 0x97206
    virtual void ResetComponent(); // slot +0x1C 0x97214
    virtual void Update(int); // slot +0x20 0x978fc
    HEADER_INLINE virtual void Enable(bool); // slot +0x38 0x9810e

    CDestroyableComponent(CGameObject *); // 0x97146
    bool IsDestroyed(); // 0x97222
    void DamageSingleObject(CGameObject *) const; // 0x97238
    void DamageAllObjects() const; // 0x97342
    void DropDecal() const; // 0x973da
    void PlayDieEffect(); // 0x97440
    void PlayHitEffect(); // 0x9750a
    void PlayHitAnimation(); // 0x975d4
    void PlayHitSound(); // 0x97632
    void DropAnyItems(); // 0x976ea
    void InitSounds(); // 0x97716
    void InitAnimations(); // 0x9783c
    void PlayDestroySound(); // 0x97a4e
    void ExecuteOnDieScript(); // 0x97b08
    void ExecuteOnHitScript(); // 0x97b76
    void Die(); // 0x97be4
    void DestroyChildren(); // 0x97c80
    void ReceiveDamage(const CDamage &); // 0x97cec

    CComponentDestroyable *m_componentDestroyable; // +0x10
    std::vector<int> m_unk_14; // +0x14
    int *m_unk_20; // +0x20
    char pad_24[4]; // +0x24
    int m_unk_28; // +0x28
    std::vector<int> m_unk_2C; // +0x2C
    int *m_unk_38; // +0x38
    std::vector<const char *> m_unk_3C; // +0x3C
    const char **m_unk_48; // +0x48
    std::vector<const char *> m_unk_4C; // +0x4C
    int m_unk_58; // +0x58
    int m_unk_5C; // +0x5C
    glitch::scene::ISceneNode *m_unk_60; // +0x60
    glitch::scene::ISceneNode *m_unk_64; // +0x64
    int m_unk_68; // +0x68
    int m_unk_6C; // +0x6C
};
SIZE_IS(CDestroyableComponent, 0x70);
AT(CDestroyableComponent, m_componentDestroyable, 0x10);
AT(CDestroyableComponent, m_unk_48, 0x48);
AT(CDestroyableComponent, m_unk_6C, 0x6C);

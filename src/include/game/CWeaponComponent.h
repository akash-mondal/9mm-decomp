#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/CComponentWeapon.h"
#include "game/IComponent.h"

// size 0x8C
struct CWeaponComponent : IComponent {
    virtual ~CWeaponComponent(); // slot +0x00 0x639e4
    HEADER_INLINE virtual int GetType() const; // slot +0x0C 0x65466
    virtual void Load(CMemoryStream *); // slot +0x10 0x64ff6
    virtual void Init(); // slot +0x14 0x6433a
    virtual void ReInit(); // slot +0x18 0x6430c
    virtual void ResetComponent(); // slot +0x1C 0x635ee
    virtual void Update(int); // slot +0x20 0x641da
    virtual void SetVisible(bool); // slot +0x24 0x635fc
    HEADER_INLINE virtual void Enable(bool); // slot +0x38 0x65470

    CWeaponComponent(CGameObject *); // 0x63de4
    void ShowLeftWeapon(bool); // 0x6365e
    int GetWeaponID() const; // 0x6368e
    FORCE_INLINE glitch::scene::ISceneNode *GetMuzzleNode() const
    {
        if (m_unk_79 || !m_componentWeapon->m_unk_C || m_unk_7A)
            return m_unk_20;
        return m_unk_28;
    }
    int GetFireRate(bool) const; // 0x6369e
    void SetPremiumAmmo(int); // 0x636ba
    int GetPremiumAmmo() const; // 0x636c8
    void SetAmmo(int); // 0x636d4
    bool ShootSoundLoops() const; // 0x636e2
    bool IsShooting() const; // 0x6370e
    bool IsShotgun() const; // 0x6371a
    void PlayMuzzleEffect(); // 0x63746
    void PlayShellEffect(); // 0x638b2
    float GetWeaponDamage(); // 0x639ac
    bool IsBenelli() const; // 0x639cc
    bool OwnerIsRemotePlayer() const; // 0x63ade
    int GetClipSize() const; // 0x63b6e
    void LaunchBullet(const glitch::core::vector3df &, const glitch::core::triangle3df &, ECollisionTypes, const glitch::core::line3df &, int, bool, bool); // 0x63be8
    void StopPlayingShootSound(bool); // 0x63eda
    void PlayShootSound(); // 0x644b2
    void Shoot(const glitch::core::line3df &, CZone *); // 0x64860
    void PlayPumpSound(); // 0x650b2
    void PlayNoAmmoSound(); // 0x651ca
    void PlayReloadSound(); // 0x652e4

    int m_ammo; // +0x10
    int m_premiumAmmo; // +0x14
    bool m_unk_18; // +0x18
    CComponentWeapon *m_componentWeapon; // +0x1C
    glitch::scene::ISceneNode *m_unk_20; // +0x20
    glitch::scene::ISceneNode *m_unk_24; // +0x24
    glitch::scene::ISceneNode *m_unk_28; // +0x28
    glitch::scene::ISceneNode *m_unk_2C; // +0x2C
    glitch::scene::ISceneNode *m_unk_30; // +0x30
    glitch::scene::ISceneNode *m_unk_34; // +0x34
    glitch::scene::ISceneNode *m_unk_38; // +0x38
    char pad_3C[4]; // +0x3C
    CGameObject *m_gameObject; // +0x40
    std::deque<int> m_unk_44; // +0x44
    bool m_isShooting; // +0x6C
    int m_unk_70; // +0x70
    int m_unk_74; // +0x74
    bool m_unk_78; // +0x78
    bool m_unk_79; // +0x79
    bool m_unk_7A; // +0x7A
    long long m_unk_7C; // +0x7C, handle of the looping shot sound
    int m_unk_84; // +0x84
    int m_unk_88; // +0x88
};
SIZE_IS(CWeaponComponent, 0x8C);
AT(CWeaponComponent, m_ammo, 0x10);
AT(CWeaponComponent, m_gameObject, 0x40);
AT(CWeaponComponent, m_unk_88, 0x88);

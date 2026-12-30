#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponent.h"
#include "game/IEventRecv.h"
#include "game/SmoothValue.h"
#include "glitch/core/vector3d.h"

// size 0xE4
struct RemotePlayerComponent : IComponent, IEventRecv {
    virtual ~RemotePlayerComponent(); // slot +0x00 0xd5f20
    virtual void OnEvent(int, const void *); // slot +0x08 0xd6ba2
    virtual int GetType() const; // slot +0x0C 0xd5814
    virtual void Load(CMemoryStream *); // slot +0x10 0xd5a60
    virtual void Init(); // slot +0x14 0xd6460
    virtual void ReInit(); // slot +0x18 0xd5b8c
    virtual void ResetComponent(); // slot +0x1C 0xd581e
    virtual IComponentBase *Update(int); // slot +0x20 0xd7482
    virtual void Enable(bool); // slot +0x38 0xd582c
    virtual unsigned int onEvent(const IEvent *, const EventManager *); // slot +0x3C 0xd583c
    virtual void SpawnPlayer(); // slot +0x40 0xd5c08
    virtual bool MoveTo(const glitch::core::vector3df &); // slot +0x44 0xd6042
    virtual void ReceiveDamage(const CDamage &); // slot +0x48 0xd8892

    RemotePlayerComponent(CGameObject *); // 0xd62a6
    CWeaponComponent *GetWeaponComponent(); // 0xd5842
    float GetHeight() const; // 0xd584e
    void AttachWeaponNode(); // 0xd586a
    bool IsInvulnerable(); // 0xd58c4
    void UpdateMoveIntensity(glitch::core::vector2df); // 0xd58d8
    int GetCurrentWeaponId(); // 0xd5a46
    void Shoot(); // 0xd5ad8
    void ChangeWeapon(); // 0xd5b30
    void SwapWeapon(int); // 0xd5d1a
    void UpdateRollIntensity(glitch::core::vector2df); // 0xd5e3c
    void ReloadWeapon(); // 0xd61aa
    int PlayBodyRollSound(); // 0xd65f8
    void PlayJumpStartSound(); // 0xd67ce
    void StartJumpShoot(glitch::core::vector2df &); // 0xd68b4
    int PlayFootstepSound(); // 0xd69de
    void UpdateRandomTalkSounds(int); // 0xd6f06
    void UpdateSprintAnim(float); // 0xd71a2
    void UpdateRunAnim(float); // 0xd730a
    void Respawn(); // 0xd8362
    void PlayDeathSound() const; // 0xd84fc
    void Die(int); // 0xd8652
    void PlayHurtSound() const; // 0xd86d0

    int m_unk_14; // +0x14
    CComponentRemotePlayerComponent *m_componentRemotePlayerComponent; // +0x18
    CGameObject *m_gameObject; // +0x1C
    CWeaponComponent *m_weaponComponent; // +0x20
    glitch::scene::ISceneNode *m_unk_24; // +0x24
    glitch::scene::ISceneNode *m_unk_28; // +0x28
    PlayerAnimationComponent *m_playerAnimationComponent; // +0x2C
    int m_unk_30; // +0x30
    int m_unk_34; // +0x34
    int m_unk_38; // +0x38
    int m_unk_3C; // +0x3C
    float m_unk_40; // +0x40
    float m_unk_44; // +0x44
    float m_unk_48; // +0x48
    float m_unk_4C; // +0x4C
    float m_unk_50; // +0x50
    float m_unk_54; // +0x54
    float m_unk_58; // +0x58
    float m_unk_5C; // +0x5C
    float m_unk_60; // +0x60
    float m_unk_64; // +0x64
    float m_unk_68; // +0x68
    char pad_6C[1]; // +0x6C
    bool m_unk_6D; // +0x6D
    bool m_unk_6E; // +0x6E
    bool m_unk_6F; // +0x6F
    bool m_unk_70; // +0x70
    bool m_unk_71; // +0x71
    bool m_unk_72; // +0x72
    bool m_unk_73; // +0x73
    bool m_unk_74; // +0x74
    bool m_unk_75; // +0x75
    int m_unk_78; // +0x78
    int m_unk_7C; // +0x7C
    SmoothValue<float> m_unk_80; // +0x80
    SmoothValue<glitch::core::vector3df> m_unk_AC; // +0xAC
    float m_unk_E0; // +0xE0
};
SIZE_IS(RemotePlayerComponent, 0xE4);
AT(RemotePlayerComponent, m_unk_14, 0x14);
AT(RemotePlayerComponent, m_unk_5C, 0x5C);
AT(RemotePlayerComponent, m_unk_E0, 0xE0);

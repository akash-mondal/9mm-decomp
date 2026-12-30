#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/CPlayerControl.h"
#include "game/IComponent.h"
#include "glitch/core/vector3d.h"

// size 0x4AC
struct PlayerComponent : IComponent, CPlayerControl {
    virtual ~PlayerComponent(); // slot +0x00 0xc3660
    virtual void OnEvent(int, const void *); // slot +0x08 0xc5d9a
    virtual int GetType() const; // slot +0x0C 0xc1b2a
    virtual void Load(CMemoryStream *); // slot +0x10 0xc288c
    virtual void Init(); // slot +0x14 0xc4f4c
    virtual void ReInit(); // slot +0x18 0xc2466
    virtual void ResetComponent(); // slot +0x1C 0xc7e4e
    virtual IComponentBase *Update(int); // slot +0x20 0xc8dfa
    virtual void SaveSave(CMemoryStream *); // slot +0x2C 0xc2c18
    virtual void SaveLoad(CMemoryStream *); // slot +0x30 0xc771a
    virtual void Enable(bool); // slot +0x38 0xc2c80
    virtual void Respawn(); // slot +0x3C 0xc890c
    virtual void UpdateFromInput(int); // slot +0x40 0xc2de8
    virtual void Draw(); // slot +0x44 0xc4058
    virtual bool MoveTo(const glitch::core::vector3df &); // slot +0x48 0xc381a
    virtual void CheckObjectsCollision(const glitch::core::vector3df &); // slot +0x4C 0xc1e18
    virtual void ReceiveDamage(const CDamage &); // slot +0x50 0xc78be
    virtual void SpawnPlayer(); // slot +0x54 0xc8c3e

    PlayerComponent(CGameObject *); // 0xc826c
    void SetAimPitch(float); // 0xc1b34
    float GetAimPitch() const; // 0xc1b46
    void RotAimPitch(float); // 0xc1b54
    void SetAimYawOffset(float); // 0xc1b72
    float GetAimYawOffset() const; // 0xc1b84
    void RotateAimYawOffset(float); // 0xc1b92
    float GetAimYaw() const; // 0xc1c00
    void UpdateFreeLookIntensity(float, float, float, float, float, float); // 0xc1c24
    void UpdateTimers(int); // 0xc1d64
    bool IsAiming(); // 0xc1e1e
    void ResetAiming(); // 0xc1e34
    bool IsAimingRequested(); // 0xc1e46
    bool IsWatchingCinematic(); // 0xc1e5c
    void RequestAiming(int); // 0xc1e80
    void RequestReloadAnimation(bool); // 0xc1ea8
    bool IsHeadButtTarget(CGameObject *); // 0xc1ec2
    void SetAutoRun(bool); // 0xc1ee4
    void SetAutoSprint(bool); // 0xc1ef6
    bool IsSprinting(); // 0xc1f1c
    bool WasSprinting(); // 0xc1f2c
    void UpdateMoveIntensity(glitch::core::vector2df); // 0xc1f3c
    void SetCommonAnim(const char *, bool); // 0xc20ea
    bool CurrentWeaponShotgun(); // 0xc2122
    bool ShootAnimRunning(); // 0xc2140
    void RestoreOldWeapon(); // 0xc215c
    bool IsCrouching() const; // 0xc2202
    void SetSprinting(bool, bool); // 0xc2238
    void ForceReleaseButtons(); // 0xc23f8
    bool IsChangingWeapons(); // 0xc2496
    void CheckHitMelee(bool); // 0xc24b6
    void ComputeControlVelocity(int); // 0xc26ba
    void Interact(); // 0xc276e
    int GetTargetedByCount(); // 0xc27d2
    void ForceWalk(bool); // 0xc2918
    void SwitchToWeapon(int, bool); // 0xc294e
    void SetWeaponVisible(bool); // 0xc29d4
    bool DeathFinished(); // 0xc29fe
    bool SaveGame(CSpawnPointObject *); // 0xc2a64
    glitch::core::vector3df GetAimVectorRight() const; // 0xc2ad2
    glitch::core::vector3df GetAimVectorFront() const; // 0xc2b32
    glitch::core::vector3df GetAimVector() const; // 0xc2b8a
    void UpdateRollIntensity(glitch::core::vector2df); // 0xc2ce2
    void SetTargetedBy(CGameObject *, bool); // 0xc32b8
    void UpdateAutoLeveling(int); // 0xc3384
    void UpdateHeartbeat(int); // 0xc4210
    void UpdateDelayedSMTurnOff(int); // 0xc4386
    void PlayHurtSound() const; // 0xc4418
    void UpdateFire(); // 0xc4670
    void UpdateAutoFireAfterAim(); // 0xc4d00
    void UpdateAutoStandUp(int); // 0xc4d52
    void PlayDeathSound() const; // 0xc4df8
    void UpdateRunAnim(float); // 0xc5220
    void StartChangingWeapons(); // 0xc53b6
    void UpdateReloadAnim(); // 0xc5496
    void StartReloadAnim(); // 0xc5622
    void CheckInteract(bool); // 0xc56e8
    void BeforeReload(); // 0xc5cfe
    void SetState(int); // 0xc6b32
    void EnableMinigame(bool); // 0xc752c
    void ForceAnimWalk(bool); // 0xc755c
    void EndCinematic(); // 0xc7574
    void StartCinematic(const glitch::core::vector3df &, float); // 0xc7602
    void MeleeAttack(); // 0xc7890
    void UpdateVelocity(int); // 0xc7b20
    void CheckJumpZones(); // 0xc87d0
    void UpdateSprintAnim(float); // 0xc8b0e

    int m_unk_170; // +0x170
    int m_unk_174; // +0x174
    char pad_178[4]; // +0x178
    bool m_unk_17C; // +0x17C
    int m_unk_180; // +0x180
    int m_unk_184; // +0x184
    int m_unk_188; // +0x188
    CGameCamera *m_gameCamera; // +0x18C
    char pad_190[8]; // +0x190
    int m_unk_198; // +0x198
    int m_unk_19C; // +0x19C
    int m_unk_1A0; // +0x1A0
    char pad_1A4[4]; // +0x1A4
    int m_unk_1A8; // +0x1A8
    int m_unk_1AC; // +0x1AC
    int m_unk_1B0; // +0x1B0
    int m_unk_1B4; // +0x1B4
    CGameObject *m_unk_1B8; // +0x1B8
    CGameObject *m_unk_1BC; // +0x1BC
    float m_unk_1C0; // +0x1C0
    float m_unk_1C4; // +0x1C4
    float m_unk_1C8; // +0x1C8
    bool m_unk_1CC; // +0x1CC
    int m_unk_1D0; // +0x1D0
    bool m_unk_1D4; // +0x1D4
    bool m_unk_1D5; // +0x1D5
    bool m_unk_1D6; // +0x1D6
    bool m_unk_1D7; // +0x1D7
    bool m_unk_1D8; // +0x1D8
    float m_unk_1DC; // +0x1DC
    bool m_unk_1E0; // +0x1E0
    float m_unk_1E4; // +0x1E4
    int m_unk_1E8; // +0x1E8
    int m_unk_1EC; // +0x1EC
    glitch::core::vector3df m_unk_1F0; // +0x1F0
    float m_unk_1FC; // +0x1FC
    float m_unk_200; // +0x200
    char pad_204[4]; // +0x204
    int m_unk_208; // +0x208
    int m_unk_20C; // +0x20C
    int m_unk_210; // +0x210
    int m_unk_214; // +0x214
    int m_unk_218; // +0x218
    int m_unk_21C; // +0x21C
    char pad_220[4]; // +0x220
    int m_unk_224; // +0x224
    int m_unk_228; // +0x228
    int m_unk_22C; // +0x22C
    int m_unk_230; // +0x230
    int m_unk_234; // +0x234
    int m_unk_238; // +0x238
    int m_unk_23C; // +0x23C
    int m_unk_240; // +0x240
    int m_unk_244; // +0x244
    int m_unk_248; // +0x248
    int m_unk_24C; // +0x24C
    int m_unk_250; // +0x250
    int m_unk_254; // +0x254
    int m_unk_258; // +0x258
    int m_unk_25C; // +0x25C
    int m_unk_260; // +0x260
    int m_unk_264; // +0x264
    int m_unk_268; // +0x268
    int m_unk_26C; // +0x26C
    int m_unk_270; // +0x270
    int m_unk_274; // +0x274
    float m_unk_278; // +0x278
    float m_unk_27C; // +0x27C
    float m_unk_280; // +0x280
    bool m_unk_284; // +0x284
    float m_unk_288; // +0x288
    float m_aimPitch; // +0x28C
    float m_aimYawOffset; // +0x290
    float m_unk_294; // +0x294
    float m_unk_298; // +0x298
    float m_unk_29C; // +0x29C
    float m_unk_2A0; // +0x2A0
    float m_unk_2A4; // +0x2A4
    float m_unk_2A8; // +0x2A8
    float m_unk_2AC; // +0x2AC
    float m_unk_2B0; // +0x2B0
    float m_unk_2B4; // +0x2B4
    float m_unk_2B8; // +0x2B8
    float m_unk_2BC; // +0x2BC
    char pad_2C0[8]; // +0x2C0
    float m_unk_2C8; // +0x2C8
    int m_unk_2CC; // +0x2CC
    float m_unk_2D0; // +0x2D0
    float m_unk_2D4; // +0x2D4
    float m_unk_2D8; // +0x2D8
    float m_unk_2DC; // +0x2DC
    float m_unk_2E0; // +0x2E0
    float m_unk_2E4; // +0x2E4
    float m_unk_2E8; // +0x2E8
    float m_unk_2EC; // +0x2EC
    int m_unk_2F0; // +0x2F0
    int m_unk_2F4; // +0x2F4
    CGameObject *m_unk_2F8; // +0x2F8
    int m_unk_2FC; // +0x2FC
    char pad_300[128]; // +0x300
    int m_unk_380; // +0x380
    int m_unk_384; // +0x384
    int m_unk_388; // +0x388
    int m_unk_38C; // +0x38C
    int m_unk_390; // +0x390
    int m_unk_394; // +0x394
    int m_unk_398; // +0x398
    int m_unk_39C; // +0x39C
    int m_unk_3A0; // +0x3A0
    int m_unk_3A4; // +0x3A4
    glitch::scene::ISceneNode *m_sceneNode; // +0x3A8
    CWayPointObject *m_wayPointObject; // +0x3AC
    bool m_unk_3B0; // +0x3B0
    bool m_unk_3B1; // +0x3B1
    bool m_autoRun; // +0x3B2
    bool m_unk_3B3; // +0x3B3
    int m_unk_3B4; // +0x3B4
    float m_unk_3B8; // +0x3B8
    std::deque<std::pair<float, int> > m_unk_3BC; // +0x3BC
    int m_unk_3E4; // +0x3E4
    bool m_unk_3E8; // +0x3E8
    char pad_3E9[7]; // +0x3E9
    std::set<CGameObject *> m_unk_3F0; // +0x3F0
    int m_unk_408; // +0x408
    bool m_unk_40C; // +0x40C
    bool m_unk_40D; // +0x40D
    int m_unk_410; // +0x410
    bool m_unk_414; // +0x414
    bool m_unk_415; // +0x415
    bool m_unk_416; // +0x416
    CComponentPlayerComponent *m_componentPlayerComponent; // +0x418
    CPlayerBaseComponent *m_playerBaseComponent; // +0x41C
    PlayerAnimationComponent *m_playerAnimationComponent; // +0x420
    float m_unk_424; // +0x424
    float m_unk_428; // +0x428
    float m_unk_42C; // +0x42C
    float m_unk_430; // +0x430
    float m_unk_434; // +0x434
    float m_unk_438; // +0x438
    float m_unk_43C; // +0x43C
    float m_unk_440; // +0x440
    float m_unk_444; // +0x444
    float m_unk_448; // +0x448
    float m_unk_44C; // +0x44C
    float m_unk_450; // +0x450
    float m_unk_454; // +0x454
    float m_unk_458; // +0x458
    float m_unk_45C; // +0x45C
    int m_unk_460; // +0x460
    int m_unk_464; // +0x464
    bool m_unk_468; // +0x468
    bool m_isSprinting; // +0x469
    bool m_unk_46A; // +0x46A
    bool m_unk_46B; // +0x46B
    bool m_unk_46C; // +0x46C
    bool m_unk_46D; // +0x46D
    int m_unk_470; // +0x470
    int m_unk_474; // +0x474
    int m_unk_478; // +0x478
    bool m_unk_47C; // +0x47C
    int m_unk_480; // +0x480
    int m_unk_484; // +0x484
    bool m_unk_488; // +0x488
    int m_unk_48C; // +0x48C
    bool m_unk_490; // +0x490
    int m_unk_494; // +0x494
    int m_unk_498; // +0x498
    int m_unk_49C; // +0x49C
    bool m_unk_4A0; // +0x4A0
    int m_unk_4A4; // +0x4A4
    int m_unk_4A8; // +0x4A8
};
SIZE_IS(PlayerComponent, 0x4AC);
AT(PlayerComponent, m_unk_170, 0x170);
AT(PlayerComponent, m_unk_2D0, 0x2D0);
AT(PlayerComponent, m_unk_4A8, 0x4A8);

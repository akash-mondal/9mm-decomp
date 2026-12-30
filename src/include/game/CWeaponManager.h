#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/SmoothValue.h"
#include "game/TTarget.h"
#include "glitch/core/line3d.h"
#include "glitch/core/vector2d.h"
#include "glitch/core/vector3d.h"

// size 0x23C
struct CWeaponManager {
    struct WeaponsState;
    // size 0x34
    struct WeaponsState {
        WeaponsState() {}
        WeaponsState(const WeaponsState &);
        WeaponsState &operator=(const WeaponsState &other)
        {
            m_unk_0 = other.m_unk_0;
            for (int i = 0; i < 10; ++i)
                m_unk_C[i] = other.m_unk_C[i];
            return *this;
        }
        void Reset(); // 0x13094
        void Save(CMemoryStream *); // 0x132c8
        void Load(CMemoryStream *); // 0x136d6

        std::vector<int> m_unk_0; // +0x0
        int m_unk_C[10]; // +0xC
    };
    CWeaponManager(); // 0x13424
    ~CWeaponManager(); // 0x13782
    void SetPlayerObject(CGameObject *); // 0x13066
    int GetNotLoadedAmmo(int) const; // 0x13074
    void SetNotLoadedAmmo(int, int); // 0x13082
    CGameObject *GetWeaponObjectFromType(int); // 0x130bc
    IComponent *GetWeaponComponentFromType(int); // 0x1310a
    CWeaponComponent *GetWeaponComponent(int) const; // 0x1315e
    IComponent *GetCurrentWeaponComponent() const; // 0x1317e
    void StopAllWeaponSounds(); // 0x131a2
    CGameObject *GetWeaponObjectFromID(int); // 0x131f8
    int GetWeaponCount() const; // 0x1324c
    int GetCurrentWeaponIndex() const; // 0x1325e
    bool NextWeaponIsSniper() const; // 0x13290
    std::vector<int> GetWeaponIDs(); // 0x1333a
    glitch::core::stringc GetWeaponFlashIconFromID(int); // 0x133b2
    WeaponsState GetCurrentWeaponsState(); // 0x13612
    void RestoreLoadedAmmo(CWeaponComponent *); // 0x137b4
    int PickupAmmo(int, int); // 0x138f0
    void RestoreLoadedAmmoFromAllWeapons(); // 0x1395e
    void ClearAllWeapons(); // 0x13abc
    bool AcquireTarget(glitch::core::line3df &, TTarget &, TTarget &, float, CZone *); // 0x13b34
    void PlayPumpSound(); // 0x13f52
    bool IsShooting() const; // 0x13f7e
    void SaveSave(CMemoryStream *); // 0x13fae
    bool CurrentWeaponIsSniper() const; // 0x140f8
    void StopShooting(bool); // 0x1412a
    int GetWeaponAnimationGroup() const; // 0x14196
    float GetPlayerRunSpeedFactor() const; // 0x141c0
    int GetWeaponReloadTime(); // 0x14238
    void RequestSwitchWeapon(int); // 0x142b0
    void RequestSwitchWeaponToType(int); // 0x14378
    int GetCurrentWeaponID() const; // 0x143b4
    int GetCurrentWeaponType() const; // 0x143e0
    bool RequestWeaponChangeWhenOutOfAmmo(); // 0x1440a
    int GetCurrentWeaponFireRate(bool) const; // 0x144ea
    void ReloadCurrentWeapon(int); // 0x14526
    void ReloadWeapon(CGameObject *); // 0x147fe
    void InitAmmo(std::vector<std::pair<int, int> >); // 0x14898
    void GetAimRay(glitch::core::line3df &, CZone *&); // 0x14970
    void Shoot(); // 0x14c10
    void ShowLeftWeapon(bool); // 0x14f9a
    void SetNotLoadedAmmo(int); // 0x1500a
    int GetNotLoadedAmmo() const; // 0x15040
    void RequestReloadWeapon(); // 0x15234
    void ShootOnce(); // 0x15310
    int GetLoadedAmmo() const; // 0x15380
    void SetWeaponVisible(bool); // 0x153a8
    void AttachCurrentWeaponToPlayer(); // 0x153e6
    void ReplaceWeapon(CGameObject *, CGameObject *); // 0x15450
    void PickUpWeaponMP(int); // 0x1550c
    void PickUpWeapon(int, bool); // 0x157fe
    void AddWeaponsAndAmmoFromWeaponsState(CWeaponManager::WeaponsState); // 0x15a9a
    void WeaponsCheat(); // 0x15aee
    void InitWeapons(const std::vector<int> &); // 0x15bc8
    void OnLevelStart(); // 0x15d0e
    void ChangeCurrentWeapon(CGameObject *); // 0x1603e
    void SwitchWeapon(); // 0x16216
    void SaveLoad(CMemoryStream *); // 0x16234
    void InitNodes(); // 0x16556
    void InitMPWeapons(bool, bool); // 0x1663c
    bool AimAssist() const; // 0x16c06
    void AutoTurnPlayerToEnemy(); // 0x16cf2
    void AcquireTarget(float); // 0x1751c
    void Update(int); // 0x18970
    void DrawCrosshair(int); // 0x18f1c
    HEADER_INLINE bool HasAnyAmmo() const; // 0x1a696
    HEADER_INLINE bool CurrentWeaponIsShotgun() const; // 0xcbf38
    HEADER_INLINE void PlayNoAmmoSound() const; // 0xcc1f6

    int m_unk_0; // +0x0
    int m_unk_4[9]; // +0x4
    std::vector<CGameObject *> m_unk_28; // +0x28
    CGameObject *m_unk_34; // +0x34
    CGameObject *m_unk_38; // +0x38
    CGameObject *m_unk_3C; // +0x3C
    glitch::scene::ISceneNode *m_unk_40; // +0x40
    glitch::scene::ISceneNode *m_unk_44; // +0x44
    bool m_unk_48; // +0x48
    TTarget m_unk_4C; // +0x4C
    glitch::core::line3df m_unk_A8; // +0xA8
    CZone *m_unk_C0; // +0xC0
    glitch::core::vector3df m_unk_C4; // +0xC4
    glitch::core::vector3df m_unk_D0; // +0xD0
    CZone *m_unk_DC; // +0xDC
    int m_unk_E0; // +0xE0
    int m_unk_E4; // +0xE4
    int m_unk_E8; // +0xE8
    int m_unk_EC; // +0xEC
    int m_unk_F0; // +0xF0
    int m_unk_F4; // +0xF4
    int m_unk_F8; // +0xF8
    int m_unk_FC; // +0xFC
    int m_unk_100; // +0x100
    TTarget m_unk_104; // +0x104
    TTarget m_unk_160; // +0x160
    glitch::core::vector3df m_unk_1BC; // +0x1BC
    glitch::core::vector3df m_unk_1C8; // +0x1C8
    bool m_unk_1D4; // +0x1D4
    glitch::core::vector3df m_unk_1D8; // +0x1D8
    SmoothValue<glitch::core::vector2df> m_unk_1E4; // +0x1E4
    bool m_unk_214; // +0x214
    bool m_unk_215; // +0x215
    bool m_unk_216; // +0x216
    bool m_unk_217; // +0x217
    bool m_unk_218; // +0x218
    int m_unk_21C; // +0x21C
    float m_unk_220; // +0x220
    int m_unk_224; // +0x224
    int m_unk_228; // +0x228
    int m_unk_22C; // +0x22C
    int m_unk_230; // +0x230
    int m_unk_234; // +0x234
    bool m_unk_238; // +0x238
    bool m_unk_239; // +0x239
};
SIZE_IS(CWeaponManager, 0x23C);
AT(CWeaponManager, m_unk_1BC, 0x1BC);
AT(CWeaponManager, m_unk_239, 0x239);
SIZE_IS(CWeaponManager::WeaponsState, 0x34);
AT(CWeaponManager::WeaponsState, m_unk_0, 0x0);
AT(CWeaponManager::WeaponsState, m_unk_C, 0xC);

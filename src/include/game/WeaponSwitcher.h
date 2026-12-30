#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/FlashCharacter.h"
#include "game/FlashEventableObject.h"
#include "glitch/core/rect.h"

// size 0xBC
struct WeaponSwitcher : FlashEventableObject {
    struct SWeapon;
    // size 0x34
    struct SWeapon {

        FlashCharacter pad_0; // +0x0
        int m_unk_28; // +0x28
        int m_unk_2C; // +0x2C
        int m_unk_30; // +0x30
    };
    virtual ~WeaponSwitcher(); // slot +0x04 0x50f9a
    virtual void Move(int, int); // slot +0x0C 0x50ace
    virtual bool IsPointIn(int, int) const; // slot +0x10 0x5085e
    virtual void Update(); // slot +0x14 0x50e68
    HEADER_INLINE virtual void SetPos(int, int); // slot +0x18 0x513f8
    HEADER_INLINE virtual glitch::core::position2d<int> GetPos() const; // slot +0x1C 0x51462
    virtual void OnStateChange(FlashEventableObject::eState); // slot +0x28 0x50b16

    WeaponSwitcher(const char *, const char *, const char *); // 0x51222
    void ProcessTouch(int, int); // 0x50820
    void ProcessMove(int, int); // 0x50826
    void ProcessRelease(int, int); // 0x5082c
    void Init(CWeaponManager *); // 0x50832
    void UpdatePositions(); // 0x50888
    void InterpolateTo(int); // 0x508c8
    void Hide(); // 0x5091e
    void Show(); // 0x5097c
    void SwitchToNextWeapon(); // 0x509f4
    void SwitchTo(int); // 0x50a88
    int FindIndexAfterRelease() const; // 0x50c36
    void InterpolateAfterRelease(); // 0x50d3c
    void SwitchToPreviousWeapon(); // 0x50e80
    void UpdateInstantly(); // 0x51028

    glitch::core::recti m_unk_10; // +0x10
    FlashCharacter m_unk_20; // +0x20
    FlashCharacter m_unk_48; // +0x48
    FlashCharacter m_unk_70; // +0x70
    std::vector<WeaponSwitcher::SWeapon> m_unk_98; // +0x98
    CWeaponManager *m_weaponManager; // +0xA4
    int m_unk_A8; // +0xA8
    int m_unk_AC; // +0xAC
    int m_unk_B0; // +0xB0
    bool m_unk_B4; // +0xB4
    bool m_unk_B5; // +0xB5
    bool m_unk_B6; // +0xB6
    int m_unk_B8; // +0xB8
};
SIZE_IS(WeaponSwitcher, 0xBC);
AT(WeaponSwitcher, m_unk_10, 0x10);
AT(WeaponSwitcher, m_unk_A8, 0xA8);
AT(WeaponSwitcher, m_unk_B8, 0xB8);
SIZE_IS(WeaponSwitcher::SWeapon, 0x34);
AT(WeaponSwitcher::SWeapon, m_unk_28, 0x28);
AT(WeaponSwitcher::SWeapon, m_unk_30, 0x30);

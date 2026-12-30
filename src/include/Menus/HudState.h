#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/HudRadar.h"
#include "game/CrosshairManager.h"
#include "game/FlashCharacter.h"
#include "game/MPNotifier.h"
#include "game/MenuState.h"
#include "game/PickableNotifier.h"
#include "game/UIHint.h"

namespace Menus {
// size 0xB94
struct HudState : MenuState {
    virtual ~HudState(); // slot +0x00 0x5571a
    virtual void GotFocus(); // slot +0x14 0x5b96a
    virtual void LostFocus(); // slot +0x18 0x560b4
    virtual void Update(); // slot +0x1C 0x60f02
    virtual bool Notify(const MenuWidget *, int); // slot +0x3C 0x55518
    virtual void HandleEvent(const SEventInfo &); // slot +0x40 0x5ca50
    virtual void HandleKeyboardEvent(EvKeyboard *); // slot +0x4C 0x545c2
    virtual void HandleMouseMoveEvent(const SEventInfo &); // slot +0x84 0x545c8

    HudState(); // 0x57ffa
    bool IsCrouching() const; // 0x54562
    HudRadar *GetRadar(); // 0x54572
    void ForceHideCrosshair(bool); // 0x54580
    FlashEventableObject *GetButton(int); // 0x54592
    void HideQuickHint(); // 0x548aa
    void UpdateHideCheckpoint(int); // 0x54a80
    void HideHudViaCheat(bool); // 0x54af4
    void ShowWaitingText(bool, bool); // 0x55250
    void ShowConnectivityProblem(bool); // 0x553c4
    void ShowCrosshair(bool); // 0x55410
    void HandleRotateScreenEvent(const SEventInfo &); // 0x5542c
    void OnCoinsEarned(int); // 0x5553c
    void SetCrosshairType(CrosshairManager::ECrosshairType); // 0x555f2
    void SetCrosshairColorTransform(unsigned int, unsigned int); // 0x55606
    void SetCrosshairScale(float); // 0x5561a
    void SetCrosshairPosition(int, int); // 0x5562e
    void AddKillNotification(int, int, int, bool); // 0x55642
    void AddXPNotification(int, int); // 0x5565e
    void AddNotification(int, int); // 0x55676
    void SetTargetObjective(glitch::core::vector3df); // 0x5568a
    void ClearRadarTargets(); // 0x5569e
    void RemoveRadarTarget(CGameObject *); // 0x556ae
    void AddRadarTarget(CGameObject *); // 0x556c2
    void PickNotify(int, int); // 0x556d6
    void ShowHitIndicator(const glitch::core::vector3df &); // 0x556ea
    void ShowUIHint(int, bool); // 0x556fe
    void Show321(bool, const char *); // 0x55da6
    void EnableSniperMode(bool); // 0x567d2
    void HideDialog(); // 0x569d4
    void ShowDialog(const char *); // 0x56a7e
    void ShowQuickHint(const char *); // 0x56d90
    void ReleaseSprintButton(); // 0x56e06
    void SetLoadedInterfacePositions(); // 0x5782e
    void HideAll(); // 0x57f3a
    void SlomoButtonShouldInteract(bool); // 0x59752
    void DrawArmors(); // 0x59d0e
    void DrawBulletsAndGrenades(); // 0x5a100
    FlashEventableObject *GetWeaponSwitcher(); // 0x5a2ae
    void HideTextHint(); // 0x5a2da
    void ShowAll(); // 0x5a31a
    void ShowTextHint(const char *, bool, bool); // 0x5a406
    void SetCrouching(bool, bool); // 0x5a4d6
    void ToggleCrouching(); // 0x5a58a
    void ShowCheckpoint(); // 0x5b036
    void SniperZoomOut(); // 0x5b182
    void SniperZoomIn(); // 0x5b360
    void SetAchievementIndicatorValues(); // 0x5b4e6
    void UpdateAchievementsIndicator(int); // 0x5b696
    void OnAchievementEarned(int); // 0x5b868
    void UpdateSniperAndJumpButtonsMP(); // 0x5c452
    void ShowKillerInfo(); // 0x5c614
    void UpdateMpTargetVisibility(bool); // 0x5d386

    float m_unk_C4; // +0xC4
    bool m_unk_C8; // +0xC8
    int m_unk_CC; // +0xCC
    char pad_D0[4]; // +0xD0
    int m_unk_D4; // +0xD4
    bool m_unk_D8; // +0xD8
    bool m_unk_D9; // +0xD9
    bool m_unk_DA; // +0xDA
    bool m_unk_DB; // +0xDB
    bool m_isCrouching; // +0xDC
    bool m_unk_DD; // +0xDD
    int m_unk_E0; // +0xE0
    bool m_unk_E4; // +0xE4
    UIHint m_uiHint; // +0xE5
    HudRadar m_hudRadar; // +0xE8
    MPNotifier m_mpNotifier; // +0x290
    PickableNotifier m_pickableNotifier; // +0x320
    CrosshairManager m_crosshairManager; // +0x354
    std::vector<int> m_unk_408; // +0x408
    SlomoButton *m_slomoButton; // +0x414
    FlashJoystick *m_flashJoystick; // +0x418
    RotateJoystick *m_rotateJoystick; // +0x41C
    bool m_unk_420; // +0x420
    FlashCharacter m_unk_424; // +0x424
    FlashCharacter m_unk_44C; // +0x44C
    FlashCharacter m_unk_474; // +0x474
    FlashCharacter m_unk_49C; // +0x49C
    FlashCharacter m_unk_4C4; // +0x4C4
    FlashCharacter m_unk_4EC; // +0x4EC
    FlashCharacter m_unk_514; // +0x514
    FlashCharacter m_unk_53C; // +0x53C
    FlashCharacter m_unk_564; // +0x564
    FlashCharacter m_unk_58C; // +0x58C
    FlashCharacter m_unk_5B4; // +0x5B4
    int m_unk_5DC; // +0x5DC
    bool m_unk_5E0; // +0x5E0
    char pad_5E1[3]; // +0x5E1
    FlashCharacter m_unk_5E4; // +0x5E4
    FlashCharacter m_unk_60C; // +0x60C
    FlashCharacter m_unk_634; // +0x634
    FlashCharacter m_unk_65C; // +0x65C
    FlashCharacter m_unk_684; // +0x684
    std::vector<FlashCharacter *> m_unk_6AC; // +0x6AC
    std::vector<int> m_unk_6B8; // +0x6B8
    int m_unk_6C4; // +0x6C4
    FlashCharacter m_unk_6C8; // +0x6C8
    FlashCharacter m_unk_6F0; // +0x6F0
    FlashCharacter m_unk_718; // +0x718
    FlashCharacter m_unk_740; // +0x740
    int m_unk_768; // +0x768
    int m_unk_76C; // +0x76C
    FlashCharacter m_unk_770; // +0x770
    char pad_798[440]; // +0x798
    FlashCharacter m_unk_950; // +0x950
    FlashCharacter m_unk_978; // +0x978
    FlashCharacter m_unk_9A0; // +0x9A0
    FlashCharacter m_unk_9C8; // +0x9C8
    FlashCharacter m_unk_9F0; // +0x9F0
    FlashCharacter m_unk_A18; // +0xA18
    FlashCharacter m_unk_A40; // +0xA40
    FlashCharacter m_unk_A68; // +0xA68
    FlashCharacter m_unk_A90; // +0xA90
    FlashCharacter m_unk_AB8; // +0xAB8
    FlashCharacter m_unk_AE0; // +0xAE0
    FlashCharacter m_unk_B08; // +0xB08
    FlashCharacter m_unk_B30; // +0xB30
    FlashCharacter m_unk_B58; // +0xB58
    bool m_unk_B80; // +0xB80
    int m_unk_B84; // +0xB84
    MpPlayer *m_mpPlayer; // +0xB88
    int m_unk_B8C; // +0xB8C
    bool m_unk_B90; // +0xB90
    bool m_unk_B91; // +0xB91
    bool m_unk_B92; // +0xB92
    bool m_unk_B93; // +0xB93
};
}
SIZE_IS(Menus::HudState, 0xB94);
AT(Menus::HudState, m_unk_C4, 0xC4);
AT(Menus::HudState, m_unk_634, 0x634);
AT(Menus::HudState, m_unk_B93, 0xB93);

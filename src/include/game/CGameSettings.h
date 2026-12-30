#pragma once
#include "std.h"
#include "fwd.h"
#include "game/SourceRoot.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x5AC
struct CGameSettings {
    CGameSettings(); // 0x2721a
    bool ShouldShowReview(); // 0x267d4
    void IncreaseCompletedLevelsCounter(); // 0x2680c
    void OnReviewLater(); // 0x2681a
    void OnReviewGiven(); // 0x26836
    void OnReviewIgnored(); // 0x26846
    int FindGamepadMapSlot(long); // 0x26856
    int GetBtnIDfromCurrentGamepad(int); // 0x26874
    void EraseGamepadMappingSlot(int); // 0x268a0
    void SetDefaultGamepadControls(); // 0x268d0
    bool Save(); // 0x2696e
    bool Delete(); // 0x27008
    void SetDefaultKeyboardControls(); // 0x270de
    bool IsGamepadMapped(long); // 0x2750e
    int FindGamepadMapFreeSlot(); // 0x27552
    void InitGamepad(); // 0x2756e
    bool Load(); // 0x275ae

    static CGameSettings *Singleton; // 0x516698
    static CGameSettings *GetInstance()
    {
        if (!Singleton)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 53, SOURCE_ROOT "../../src/GameSettings.h");
        return Singleton;
    }

    // the gamepad mappings are kept in slots, one for each known gamepad
    void SetGamepadId(int slot, int id) { m_unk_7C[slot] = id; }
    void SetGamepadAxis(int slot, int axis, int control) { m_unk_B8[slot][axis] = control; }
    void SetGamepadButton(int slot, int button, int control) { m_unk_130[slot][button] = control; }
    int GetGamepadButton(int slot, int button) const { return m_unk_130[slot][button]; }

    glitch::video::E_ORIENTATION m_unk_0; // +0x0
    bool m_unk_4; // +0x4
    int m_unk_8; // +0x8
    bool m_unk_C; // +0xC
    bool m_unk_D; // +0xD
    bool m_unk_E; // +0xE
    bool m_unk_F; // +0xF
    bool m_unk_10; // +0x10
    bool m_unk_11; // +0x11
    bool m_unk_12; // +0x12
    bool m_unk_13; // +0x13
    bool m_unk_14; // +0x14
    bool m_unk_15; // +0x15
    int m_unk_18; // +0x18
    bool m_unk_1C; // +0x1C
    bool m_unk_1D; // +0x1D
    bool m_unk_1E; // +0x1E
    bool m_unk_1F; // +0x1F
    std::vector<bool> m_unk_20; // +0x20
    float m_unk_34; // +0x34
    float m_unk_38; // +0x38
    float m_unk_3C; // +0x3C
    float m_unk_40; // +0x40
    int m_unk_44; // +0x44
    int m_unk_48; // +0x48
    int m_unk_4C; // +0x4C
    bool m_unk_50; // +0x50
    bool m_unk_51; // +0x51
    float m_unk_54; // +0x54
    int m_unk_58; // +0x58
    bool m_unk_5C; // +0x5C
    bool m_unk_5D; // +0x5D
    bool m_unk_5E; // +0x5E
    bool m_unk_5F; // +0x5F
    bool m_unk_60; // +0x60
    bool m_unk_61; // +0x61
    bool m_unk_62; // +0x62
    float m_unk_64; // +0x64
    int m_unk_68; // +0x68
    bool m_unk_6C; // +0x6C
    bool m_unk_6D; // +0x6D
    float m_unk_70; // +0x70
    bool m_unk_74; // +0x74
    bool m_unk_75; // +0x75
    int m_unk_78; // +0x78
    int m_unk_7C[15]; // +0x7C
    int m_unk_B8[15][2]; // +0xB8
    int m_unk_130[15][16]; // +0x130
    int m_unk_4F0; // +0x4F0
    int m_unk_4F4; // +0x4F4
    int m_unk_4F8; // +0x4F8
    int m_unk_4FC; // +0x4FC
    int m_unk_500; // +0x500
    int m_unk_504; // +0x504
    int m_unk_508; // +0x508
    int m_unk_50C; // +0x50C
    int m_unk_510; // +0x510
    int m_unk_514; // +0x514
    int m_unk_518; // +0x518
    int m_unk_51C; // +0x51C
    int m_unk_520; // +0x520
    int m_unk_524; // +0x524
    int m_unk_528; // +0x528
    int m_unk_52C; // +0x52C
    int m_unk_530; // +0x530
    int m_unk_534; // +0x534
    int m_unk_538; // +0x538
    int m_unk_53C; // +0x53C
    int m_unk_540; // +0x540
    int m_unk_544; // +0x544
    int m_unk_548; // +0x548
    int m_unk_54C; // +0x54C
    int m_unk_550; // +0x550
    int m_unk_554; // +0x554
    int m_unk_558; // +0x558
    int m_unk_55C; // +0x55C
    int m_unk_560; // +0x560
    int m_unk_564; // +0x564
    int m_unk_568; // +0x568
    int m_unk_56C; // +0x56C
    int m_unk_570; // +0x570
    int m_unk_574; // +0x574
    int m_unk_578; // +0x578
    int m_unk_57C; // +0x57C
    int m_unk_580; // +0x580
    int m_unk_584; // +0x584
    int m_unk_588; // +0x588
    int m_unk_58C; // +0x58C
    int m_unk_590; // +0x590
    int m_unk_594; // +0x594
    int m_unk_598; // +0x598
    int m_unk_59C; // +0x59C
    bool m_unk_5A0; // +0x5A0
    bool m_unk_5A1; // +0x5A1
    int m_unk_5A4; // +0x5A4
    int m_unk_5A8; // +0x5A8
};
SIZE_IS(CGameSettings, 0x5AC);
AT(CGameSettings, m_unk_0, 0x0);
AT(CGameSettings, m_unk_4F4, 0x4F4);
AT(CGameSettings, m_unk_5A8, 0x5A8);

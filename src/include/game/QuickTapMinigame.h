#pragma once
#include "std.h"
#include "game/SourceRoot.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x1C
struct QuickTapMinigame {
    virtual ~QuickTapMinigame(); // slot +0x00 0x1528c0

    QuickTapMinigame(QuickTapButton *, QuickTapButton *); // 0x1526c6
    void Reset(); // 0x152642
    void StopGame(); // 0x152786
    void Update(int); // 0x152846
    void IncreaseButtonCountdown(int); // 0x152912
    void StartGame(bool, int, int); // 0x152940

    static QuickTapMinigame *GetInstance()
    {
        if (!Singleton)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 18, SOURCE_ROOT "../../src/Game/Gameplay/QuickTapMinigame.h");
        return Singleton;
    }

    static QuickTapMinigame *Singleton; // 0x518c60

    QuickTapButton *m_unk_4; // +0x4
    QuickTapButton *m_unk_8; // +0x8
    bool m_unk_C; // +0xC
    int m_unk_10; // +0x10
    int m_unk_14; // +0x14
    bool m_unk_18; // +0x18
};
SIZE_IS(QuickTapMinigame, 0x1C);
AT(QuickTapMinigame, m_unk_4, 0x4);
AT(QuickTapMinigame, m_unk_10, 0x10);
AT(QuickTapMinigame, m_unk_18, 0x18);

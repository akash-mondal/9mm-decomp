#pragma once
#include "std.h"
#include "fwd.h"
#include "game/SourceRoot.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponent.h"

// size 0x154
struct CMinigameControls : IComponent {
    enum EIconType { EICON_TYPE_0 = 0 }; // values seen in the code, names unknown
    struct SWordSlot;
    // size 0x54
    struct SWordSlot {
        HEADER_INLINE static bool active(const CMinigameControls::SWordSlot &); // 0x6c160

        int m_unk_0; // +0x0
        int m_unk_4; // +0x4
        float m_unk_8; // +0x8
        float m_unk_C; // +0xC
        float m_unk_10; // +0x10
        int m_unk_14; // +0x14
        int m_unk_18; // +0x18
        int m_unk_1C; // +0x1C
        int m_unk_20; // +0x20
        int m_unk_24; // +0x24
        int m_unk_28; // +0x28
        bool m_unk_2C; // +0x2C
        bool m_unk_2D; // +0x2D
        int m_unk_30; // +0x30
        int m_unk_34; // +0x34
        int m_unk_38; // +0x38
        int m_unk_3C; // +0x3C
        int m_unk_40; // +0x40
        int m_unk_44; // +0x44
        float m_unk_48; // +0x48
        int m_unk_4C; // +0x4C
        int m_unk_50; // +0x50
    };
    virtual ~CMinigameControls(); // slot +0x00 0x697d4
    virtual void OnEvent(int, const void *); // slot +0x08 0x672fa
    HEADER_INLINE virtual int GetType() const; // slot +0x0C 0x6c156
    HEADER_INLINE virtual void Update(int); // slot +0x20 0x6c150

    CMinigameControls(); // 0x69a1a
    bool started(); // 0x671a6
    bool completed(); // 0x671b2
    void setProgress(int, int); // 0x671ce
    int getUsefulWordsCount(); // 0x671e8
    void UpdateWordsHighlight() const; // 0x671f6
    void LowerCrane(); // 0x6741e
    bool success(); // 0x67536
    bool timeout(); // 0x67556
    void StopRailMoveSound(); // 0x675b6
    void moveCrane(float, float); // 0x6766c
    void stopCrane(); // 0x67878
    void stopWords(); // 0x67a26
    void reset(); // 0x67bda
    void stop(); // 0x67c9a
    int startWords(int, int, int, int, int, int, int, const char *); // 0x67e02
    static int SetWordIcon(CMinigameControls::SWordSlot, CMinigameControls::EIconType); // 0x683a4
    void setupHud(); // 0x6876c
    void startButton(int, int, int); // 0x68b18
    void startCrane(int, int, const char *, const char *, const char *); // 0x68c56
    void updateTouch(bool, glitch::core::position2d<int>, bool); // 0x68ec6
    void start(std::string, std::string, int, std::string, int, std::string, int, std::string); // 0x69680
    void updateTime(int); // 0x69c5a

    static CMinigameControls *Singleton; // 0x516784
    static CMinigameControls *GetInstance()
    {
        if (!Singleton)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 18, SOURCE_ROOT "../../src/Game/Gameplay/MinigameControls.h");
        return Singleton;
    }

    std::string m_unk_10; // +0x10
    bool m_unk_14; // +0x14
    bool m_unk_15; // +0x15
    std::string m_unk_18; // +0x18
    int m_unk_1C; // +0x1C
    int m_unk_20; // +0x20
    int m_unk_24; // +0x24
    int m_unk_28; // +0x28
    int m_unk_2C; // +0x2C
    std::string m_unk_30; // +0x30
    std::string m_unk_34; // +0x34
    std::string m_unk_38; // +0x38
    bool m_unk_3C; // +0x3C
    int m_unk_40; // +0x40
    int m_unk_44; // +0x44
    int m_unk_48; // +0x48
    int m_unk_4C; // +0x4C
    float m_unk_50; // +0x50
    float m_unk_54; // +0x54
    float m_unk_58; // +0x58
    float m_unk_5C; // +0x5C
    glitch::scene::ISceneNode *m_unk_60; // +0x60
    glitch::scene::ISceneNode *m_unk_64; // +0x64
    glitch::scene::ISceneNode *m_unk_68; // +0x68
    int m_unk_6C; // +0x6C
    bool m_unk_70; // +0x70
    float m_unk_74; // +0x74
    float m_unk_78; // +0x78
    float m_unk_7C; // +0x7C
    bool m_unk_80; // +0x80
    float *m_unk_84; // +0x84
    float m_unk_88; // +0x88
    float m_unk_8C; // +0x8C
    float m_unk_90; // +0x90
    float m_unk_94; // +0x94
    bool m_unk_98; // +0x98
    int m_unk_9C; // +0x9C
    int m_unk_A0[3]; // +0xA0
    int m_unk_AC; // +0xAC
    int m_unk_B0; // +0xB0
    int m_unk_B4; // +0xB4
    int m_unk_B8; // +0xB8
    int m_unk_BC; // +0xBC
    int m_unk_C0; // +0xC0
    int m_unk_C4; // +0xC4
    int m_usefulWordsCount; // +0xC8
    int m_unk_CC; // +0xCC
    int m_unk_D0; // +0xD0
    int m_unk_D4; // +0xD4
    float m_unk_D8; // +0xD8
    int m_unk_DC; // +0xDC
    int m_unk_E0; // +0xE0
    int m_unk_E4[10]; // +0xE4
    int m_unk_10C[10]; // +0x10C
    CGameObject *m_unk_134; // +0x134
    CGameObject *m_unk_138; // +0x138
    CGameObject *m_unk_13C; // +0x13C
    std::string m_unk_140; // +0x140
    std::string m_unk_144; // +0x144
    std::string m_unk_148; // +0x148
    int m_unk_14C; // +0x14C
    int m_unk_150; // +0x150
};
SIZE_IS(CMinigameControls, 0x154);
AT(CMinigameControls, m_unk_10, 0x10);
AT(CMinigameControls, m_unk_90, 0x90);
AT(CMinigameControls, m_unk_150, 0x150);
SIZE_IS(CMinigameControls::SWordSlot, 0x54);
AT(CMinigameControls::SWordSlot, m_unk_0, 0x0);
AT(CMinigameControls::SWordSlot, m_unk_2C, 0x2C);
AT(CMinigameControls::SWordSlot, m_unk_50, 0x50);

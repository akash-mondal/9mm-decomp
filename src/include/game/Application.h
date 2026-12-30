#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/gxStateStack.h"

// size 0xB8
struct Application {
    virtual ~Application(); // slot +0x00 0x31c0

    Application(); // 0x2ad8
    void SetOrientation(glitch::video::E_ORIENTATION); // 0x27f0
    void UpdateLeftHanded(); // 0x27f6
    const char *GetLanguageCode(int); // 0x27fc
    const char *GetLanguageShortName(int); // 0x284e
    static void GetVersion(char *); // 0x2914
    static void SetVersion(char *); // 0x293c
    bool DeleteInterfaceSave(); // 0x2964
    int GetLevelIndexMP(const char *); // 0x29ba
    int GetLevelIndexSP(const char *); // 0x29f6
    void _Draw(); // 0x2a32
    void UnloadLevelStrings(); // 0x2ac0
    static Application *GetInstance(); // 0x2be0
    int LoadInterfaceData(); // 0x2c34
    void DrawRectangle(glitch::video::SColor, const glitch::core::recti &); // 0x2c96
    bool DeleteSaveGame(); // 0x2dd0
    bool ExistsCheckPointSave(); // 0x2e76
    bool LoadCheckPoint(); // 0x2f14
    bool Load(); // 0x302e
    bool SaveCheckPoint(); // 0x305a
    bool Save(const char *); // 0x3154
    bool ExistsSave(); // 0x3216
    void PostInit(); // 0x325c
    static Application *CreateInstance(); // 0x337c
    bool CanUseGamepad(); // 0x33d0
    void SetGamepadId(long); // 0x346e
    void SaveOnExit(); // 0x3502
    void Quit(); // 0x3544
    static void SelfDestroy(); // 0x35ac
    void LoadStrings(const char *); // 0x35d4
    void Resume(); // 0x39ec
    void Suspend(); // 0x3cbc
    void InitFromLogo(); // 0x3f42
    void StopTitleMusic(int); // 0x466e
    void PlayTitleMusic(); // 0x46c6
    void GamepadCursorControlEvaluate(); // 0x47a0
    void mouseEvaluate(); // 0x491a
    int _Update(int); // 0x4ac0
    void Update(); // 0x5256
    void Init(glitch::IDevice *); // 0x5878
    void InitWin32(glitch::IDevice *); // 0x5ede

    static char VERSION[16]; // 0x58db80

    gxStateStack m_gxStateStack; // +0x4
    std::list<IUpdatable *> m_unk_3C; // +0x3C
    CStrings *m_unk_44; // +0x44
    CStrings *m_unk_48; // +0x48
    CStrings *m_unk_4C; // +0x4C
    int m_unk_50; // +0x50
    int m_unk_54; // +0x54
    bool m_unk_58; // +0x58
    bool m_unk_59; // +0x59
    CMemoryStream *m_memoryStream; // +0x5C
    bool m_unk_60; // +0x60
    bool m_unk_61; // +0x61
    char pad_62[10]; // +0x62
    int m_unk_6C; // +0x6C
    int m_unk_70; // +0x70
    int m_unk_74; // +0x74
    int m_unk_78; // +0x78
    int m_unk_7C; // +0x7C
    int m_unk_80; // +0x80
    char *m_unk_84; // +0x84
    int m_unk_88; // +0x88
    bool m_unk_8C; // +0x8C
    const char *m_unk_90; // +0x90
    int m_unk_94; // +0x94
    bool m_unk_98; // +0x98
    bool m_unk_99; // +0x99
    char pad_9A[10]; // +0x9A
    glitch::gui::IGUIElement *m_iguiElement; // +0xA4
    glitch::gui::CGUIModalScreen *m_cguiModalScreen; // +0xA8
    bool m_unk_AC; // +0xAC
    bool m_unk_AD; // +0xAD
    bool m_unk_AE; // +0xAE
    bool m_unk_AF; // +0xAF
    long m_unk_B0; // +0xB0
    bool m_unk_B4; // +0xB4
    bool m_unk_B5; // +0xB5
    bool m_unk_B6; // +0xB6
    bool m_unk_B7; // +0xB7
};
SIZE_IS(Application, 0xB8);
AT(Application, m_gxStateStack, 0x4);
AT(Application, m_unk_84, 0x84);
AT(Application, m_unk_B7, 0xB7);

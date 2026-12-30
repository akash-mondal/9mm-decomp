#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/FlashCharacter.h"
#include "game/IEventRecv.h"
#include "game/IUpdatable.h"
#include "game/MenuFX.h"
#include "game/SmoothValue.h"

// size about 0x28C (never allocated alone)
struct FlashManager : IUpdatable, IEventRecv {
    struct LetterSpacingData;
    // size about 0x108 (never allocated alone)
    struct LetterSpacingData {
        struct MyLess;
        // size not seen
        struct MyLess {
            bool operator()(const char *lhs, const char *rhs) const { return strcmp(lhs, rhs) < 0; }
        };
        LetterSpacingData(); // 0x43002
        bool GetLetterSpacing(const char *, float &) const; // 0x4063c

        std::map<const char *, float, FlashManager::LetterSpacingData::MyLess> m_unk_0; // +0x0
        std::map<const char *, float, FlashManager::LetterSpacingData::MyLess> m_unk_18; // +0x18
        std::map<const char *, float, FlashManager::LetterSpacingData::MyLess> m_unk_30; // +0x30
        std::map<const char *, float, FlashManager::LetterSpacingData::MyLess> m_unk_48; // +0x48
        std::map<const char *, float, FlashManager::LetterSpacingData::MyLess> m_unk_60; // +0x60
        std::map<const char *, float, FlashManager::LetterSpacingData::MyLess> m_unk_78; // +0x78
        std::map<const char *, float, FlashManager::LetterSpacingData::MyLess> m_unk_90; // +0x90
        std::map<const char *, float, FlashManager::LetterSpacingData::MyLess> m_unk_A8; // +0xA8
        std::map<const char *, float, FlashManager::LetterSpacingData::MyLess> m_unk_C0; // +0xC0
        std::map<const char *, float, FlashManager::LetterSpacingData::MyLess> m_unk_D8; // +0xD8
        mutable const std::_Rb_tree_node_base *m_unk_F0; // +0xF0
        char pad_F4[20]; // +0xF4
    };
    virtual ~FlashManager(); // slot +0x00 0x44f52
    virtual void update(float); // slot +0x08 0x43e28
    virtual void onEvent(const IEvent *, const EventManager *); // slot +0x0C 0x452e8

    FlashManager(); // 0x443d6
    int GetDepth() const; // 0x4019c
    void EnableAnims(bool); // 0x401b0
    bool AreAnimsEnabled() const; // 0x401c2
    MenuWidget *GetWidget(int); // 0x401d2
    int GetWidgetsCount() const; // 0x40200
    void DestroyWidgets(); // 0x40218
    void DestroyStates(); // 0x40284
    void SetVisible(bool); // 0x402f0
    FlashEventManager *GetEvManager(); // 0x40302
    void ResetButtonPositions(); // 0x40310
    void SetCustomButtonPosition(int, int, int); // 0x40458
    Menus::MainMenuConfirm *ConfirmForActionMainMenu(); // 0x40566
    Menus::ConfrimForActionMenuState *ConfrimForActionMenu(); // 0x405a8
    bool UpdateScoreBoard(); // 0x405ea
    bool GetLetterSpacing(const char *, float &) const; // 0x40692
    gameswf::root *GetFlashRoot() const; // 0x406bc
    void LoadSwf(const char *); // 0x406d2
    gameswf::array<gameswf::character *> *FindCharacters(gameswf::character *, const char *, int) const; // 0x40850
    MenuState *GetHud(); // 0x40866
    bool IsButtonVisible(int); // 0x40888
    void SetButtonVisible(int, bool); // 0x408ce
    void CreateStates(); // 0x40934
    void CreateWidgets(); // 0x41750
    gameswf::character *FindElement(const char *) const; // 0x42832
    gameswf::edit_text_character *FindEditTextChar(const char *); // 0x42848
    bool GetBounds(glitch::core::recti &, const char *) const; // 0x4285e
    void SetPosition(const char *, int, int) const; // 0x428de
    void SetAlpha(const char *, float); // 0x4291c
    int GetTextWidth(const char *) const; // 0x42932
    int GetTextHeight(const char *) const; // 0x4295c
    void SetText(const char *, const char *, bool) const; // 0x42986
    void SetTextWithCorrection(const char *, const char *, bool, float, float); // 0x429a2
    void SetTextScaled(const char *, const char *, bool, float) const; // 0x429be
    void SetText(const char *, const char *, bool, bool) const; // 0x429da
    void GotoFrame(const char *, const char *, bool) const; // 0x42a58
    void GotoFrame(const char *, int, bool) const; // 0x42a74
    int *SetVisible(const char *, bool, bool) const; // 0x42a90
    void SetInterrupted(bool); // 0x42b10
    void SetInternalState(int); // 0x42b66
    int SubstituteTexture(const char *, boost::intrusive_ptr<glitch::video::ITexture>); // 0x42eec
    void SetGamepadMouseControl(bool); // 0x43760
    void AddSavedBtnToSetList(FlashEventableObject *, bool); // 0x43852
    static int TextureLoaderCallback(const char *, int &, int &); // 0x43920
    void UpdateMouseWithGamepad(float); // 0x43ad4
    int ShowGamepadNotification(); // 0x43c60
    void CorrectTextFieldSpillOut(const char *, std::string, std::string, int); // 0x43d3c
    bool UpdateWidgetVisibility(); // 0x43dae
    void SetJoystickPosition(bool); // 0x43f72
    void Init(); // 0x440e6
    static FlashManager *GetInstance(); // 0x4469e
    void PopMenu(bool) const; // 0x44716
    bool NeedSpillOutCorrection(const char *); // 0x4476e
    void PopAll() const; // 0x447c4
    void PushMenu(const char *, bool); // 0x447f4
    std::string GetCurrentMenuName() const; // 0x44870
    int DrawMouseCursor(); // 0x448e8
    void Draw(); // 0x44c5a
    int GetPosition(const char *, int &, int &) const; // 0x44d3c
    void SetButtonInitialPos(int); // 0x44e00
    void PopToMenu(const char *, bool) const; // 0x4521c
    HEADER_INLINE float GetCurrSizeReduction() const; // 0x45e0e

    static std::string s_loadingTexture; // 0x58dbd4

    FlashCharacter m_unk_8; // +0x8
    FlashCharacter m_unk_30; // +0x30
    FlashCharacter m_unk_58; // +0x58
    FlashCharacter m_unk_80; // +0x80
    MyMenuFX *m_myMenuFX; // +0xA8
    std::string m_unk_AC; // +0xAC
    std::string m_unk_B0; // +0xB0
    float m_unk_B4; // +0xB4
    float m_unk_B8; // +0xB8
    int m_unk_BC; // +0xBC
    bool m_unk_C0; // +0xC0
    bool m_unk_C1; // +0xC1
    bool m_visible; // +0xC2
    bool m_unk_C3; // +0xC3
    FlashEventManager *m_evManager; // +0xC4
    std::vector<MenuWidget *> m_unk_C8; // +0xC8
    FlashManager::LetterSpacingData m_letterSpacingData; // +0xD4
    float m_unk_1DC; // +0x1DC
    float m_unk_1E0; // +0x1E0
    char pad_1E4[8]; // +0x1E4
    float m_unk_1EC; // +0x1EC
    int m_unk_1F0; // +0x1F0
    std::vector<MenuFX::State *> m_unk_1F4; // +0x1F4
    std::vector<glitch::core::position2d<int> > m_unk_200; // +0x200
    std::vector<FlashEventableObject *> m_unk_20C; // +0x20C
    int m_unk_218; // +0x218
    FlashCharacter *m_unk_21C; // +0x21C
    bool m_unk_220; // +0x220
    bool m_unk_221; // +0x221
    float m_unk_224; // +0x224
    float m_unk_228; // +0x228
    SmoothValue<float> m_unk_22C; // +0x22C
    SmoothValue<float> m_unk_258; // +0x258
    bool m_unk_284; // +0x284
    std::string m_unk_288; // +0x288
};
SIZE_IS(FlashManager, 0x28C); // estimated
AT(FlashManager, m_unk_8, 0x8);
AT(FlashManager, m_letterSpacingData, 0xD4);
AT(FlashManager, m_unk_288, 0x288);
SIZE_IS(FlashManager::LetterSpacingData, 0x108); // estimated
AT(FlashManager::LetterSpacingData, m_unk_18, 0x18);
AT(FlashManager::LetterSpacingData, m_unk_78, 0x78);
AT(FlashManager::LetterSpacingData, m_unk_F0, 0xF0);

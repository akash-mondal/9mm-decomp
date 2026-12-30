#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/FlashButton.h"
#include "game/FlashEventableObject.h"
#include "glitch/core/rect.h"

// size 0x194
struct FlashArrowMenu : FlashEventableObject {
    virtual ~FlashArrowMenu(); // slot +0x04 0x14c562
    virtual void Move(int, int); // slot +0x0C 0x14b3cc
    virtual bool IsPointIn(int, int) const; // slot +0x10 0x14b59e
    virtual void Update(); // slot +0x14 0x14c156
    virtual void SetPos(int, int); // slot +0x18 0x14b3d8
    virtual glitch::core::position2d<int> GetPos() const; // slot +0x1C 0x14be42
    virtual void SetBounds(int, int, int, int, bool); // slot +0x34 0x14b3d2

    FlashArrowMenu(const char *, int, const char *, int, std::vector<std::string> &, int, int, bool, int, bool); // 0x14c64a
    int GetCurrentMenuIndex(); // 0x14b3de
    bool IsSlideingNow(); // 0x14b3ec
    void SetOffset(int, int); // 0x14b3fc
    void SetDirection(bool); // 0x14b416
    int DetermineActiveIndexAfterSlide(); // 0x14b428
    int GetItemCount(); // 0x14b58c
    void SetActiveSpot(std::string); // 0x14b5e8
    void InterpolateTo(); // 0x14b650
    void UpdateContentPositions(int); // 0x14b72c
    void Slide(int, int); // 0x14b820
    void SetContentPositions(int, bool, bool); // 0x14b8c6
    void ResetInitialContentPos(); // 0x14bbea
    void RefreshMenuButtons(); // 0x14bc18
    void UpdateMenu(bool); // 0x14bcfe
    void AddMenuBtnsForEvents(); // 0x14bdd2
    bool InitMenu(bool, bool, bool); // 0x14bed8
    void SetWantedContent(int); // 0x14c01e
    void InterpolateToPos(int); // 0x14c058
    void GoBackward(int); // 0x14c20a
    void GoForward(int); // 0x14c304
    void ProcessSlide(int, bool); // 0x14c42c
    void EndSlide(bool); // 0x14c4bc
    void LoadNewContent(std::vector<std::string> &, int, std::string); // 0x14c8ea

    std::vector<std::string> m_unk_10; // +0x10
    std::vector<glitch::core::position2d<int> > m_unk_1C; // +0x1C
    FlashButton m_unk_28; // +0x28
    FlashButton m_unk_A4; // +0xA4
    std::string m_unk_120; // +0x120
    std::string m_unk_124; // +0x124
    int m_currentMenuIndex; // +0x128
    int m_unk_12C; // +0x12C
    int m_unk_130; // +0x130
    char pad_134[4]; // +0x134
    glitch::core::recti m_unk_138; // +0x138
    glitch::core::recti m_unk_148; // +0x148
    int m_unk_158; // +0x158
    int m_unk_15C; // +0x15C
    bool m_unk_160; // +0x160
    bool m_isSlideingNow; // +0x161
    bool m_unk_162; // +0x162
    bool m_unk_163; // +0x163
    int m_unk_164; // +0x164
    int m_unk_168; // +0x168
    int m_unk_16C; // +0x16C
    int m_unk_170; // +0x170
    int m_unk_174; // +0x174
    int m_unk_178; // +0x178
    int m_unk_17C; // +0x17C
    int m_unk_180; // +0x180
    bool m_unk_184; // +0x184
    int m_unk_188; // +0x188
    int m_unk_18C; // +0x18C
    bool m_direction; // +0x190
};
SIZE_IS(FlashArrowMenu, 0x194);
AT(FlashArrowMenu, m_unk_10, 0x10);
AT(FlashArrowMenu, m_isSlideingNow, 0x161);
AT(FlashArrowMenu, m_direction, 0x190);

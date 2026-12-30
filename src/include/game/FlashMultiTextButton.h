#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/FlashButton.h"

// size 0xA4
struct FlashMultiTextButton : FlashButton {
    virtual ~FlashMultiTextButton(); // slot +0x04 0x151128
    virtual void LocalizeButton(); // slot +0x34 0x151240

    FlashMultiTextButton(const char *, int, std::string, std::vector<int> &, int, bool); // 0x15115e
    int GetContentIndex(); // 0x150f30
    void UpdateButton(bool); // 0x150f3e
    void SetDesiredIndex(int); // 0x1510bc
    void GoForward(); // 0x1512e6

    int m_unk_7C; // +0x7C
    int m_unk_80; // +0x80
    int m_unk_84; // +0x84
    int m_unk_88; // +0x88
    int m_contentIndex; // +0x8C
    int m_unk_90; // +0x90
    std::vector<int> m_unk_94; // +0x94
    bool m_unk_A0; // +0xA0
};
SIZE_IS(FlashMultiTextButton, 0xA4);
AT(FlashMultiTextButton, m_unk_7C, 0x7C);
AT(FlashMultiTextButton, m_contentIndex, 0x8C);
AT(FlashMultiTextButton, m_unk_A0, 0xA0);

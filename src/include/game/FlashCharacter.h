#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/tu_string.h"

// size 0x28
struct FlashCharacter : gameswf::tu_string {
    ~FlashCharacter(); // 0x1a2710
    FlashCharacter(const char *, bool); // 0x1a2860
    FlashCharacter(); // 0x1a28d8
    FlashCharacter(const FlashCharacter &); // 0x1a2918
    bool initialized() const; // 0x1a2084
    void invalidate(); // 0x1a2098
    bool validate() const; // 0x1a20a8
    int GetTextWidth() const; // 0x1a217c
    void SetColorTransform(unsigned int, unsigned int); // 0x1a21dc
    void SetScaleAndRotation(float, float, float); // 0x1a2218
    bool GetBounds(glitch::core::recti &) const; // 0x1a22a0
    void SetPosition(int, int); // 0x1a233a
    void SetAlpha(float); // 0x1a2396
    void SetText(const char *, bool, bool); // 0x1a2422
    bool IsPlaying(); // 0x1a2504
    void GotoFrame(const char *, bool); // 0x1a253a
    void GotoFrame(int, bool); // 0x1a2582
    void SetEnabled(bool); // 0x1a25ca
    void SetVisible(bool); // 0x1a260a
    FlashCharacter &operator=(const FlashCharacter &); // 0x1a263a
    FlashCharacter &operator=(const char *); // 0x1a2686
    const char *GetName() const; // 0x1a26fc
    void SetText(const char *, bool); // 0x1a2732
    void GetPosition(int &, int &) const; // 0x1a27ba

    FlashManager *m_flashManager; // +0x14
    MyMenuFX *m_myMenuFX; // +0x18
    gameswf::edit_text_character *m_edit_text_character; // +0x1C
    bool m_unk_20; // +0x20
    float m_unk_24; // +0x24
};
SIZE_IS(FlashCharacter, 0x28);
AT(FlashCharacter, m_flashManager, 0x14);
AT(FlashCharacter, m_edit_text_character, 0x1C);
AT(FlashCharacter, m_unk_24, 0x24);

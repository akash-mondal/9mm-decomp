#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/FlashCharacter.h"
#include "game/FlashSlider.h"

// size 0xB4
struct FlashMultilevelSlider : FlashSlider {
    virtual ~FlashMultilevelSlider(); // slot +0x04 0x1cccd0
    virtual int Update(); // slot +0x14 0x1ccb90
    virtual void SetPos(int, int); // slot +0x18 0x1ccac6

    FlashMultilevelSlider(const char *, const char *, const char *, int, int, int, int); // 0x1ccd2c
    int GetCurrentLevel() const; // 0x1cc882
    int GetNearestLevel(int) const; // 0x1cc890
    void UpdateLevels(); // 0x1cc91e
    void UpdateSliderPosition(); // 0x1cc9a8
    void SetCurrentLevel(int); // 0x1cca16
    void SetLevelCount(int); // 0x1cca8c
    int UpdateSliderText(); // 0x1ccb00

    int m_unk_10; // +0x10
    int m_unk_14; // +0x14
    int m_unk_18; // +0x18
    int m_unk_1C; // +0x1C
    FlashCharacter m_unk_20; // +0x20
    FlashCharacter m_unk_48; // +0x48
    int m_unk_70; // +0x70
    FlashCharacter m_unk_74; // +0x74
    int m_unk_9C; // +0x9C
    int m_unk_A0; // +0xA0
    int m_currentLevel; // +0xA4
    std::vector<float> m_unk_A8; // +0xA8
};
SIZE_IS(FlashMultilevelSlider, 0xB4);
AT(FlashMultilevelSlider, m_unk_10, 0x10);
AT(FlashMultilevelSlider, m_unk_70, 0x70);
AT(FlashMultilevelSlider, m_unk_A8, 0xA8);

#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/FlashEventableObject.h"

// size 0x8C
struct MinigameArea : FlashEventableObject {
    virtual ~MinigameArea(); // slot +0x04 0x7127c
    virtual void Move(int, int); // slot +0x0C 0x70948
    virtual bool IsPointIn(int, int) const; // slot +0x10 0x7094e
    virtual void Update(); // slot +0x14 0x70942
    HEADER_INLINE virtual void SetPos(int, int); // slot +0x18 0x721da
    virtual glitch::core::position2d<int> GetPos() const; // slot +0x1C 0x70b1e

    MinigameArea(); // 0x7137a
    void HideAll(); // 0x70978
    int GetCurrentDialogueTextY(); // 0x709c4
    glitch::core::recti GetBadgeButtonRect(); // 0x70aca
    void UpdateBadgeButton(int, int); // 0x70b52
    void ShowBadgeButton(int, int, int); // 0x70bb6
    void ShowCraneButtons(std::string, std::string); // 0x70c5a
    void ShowCircle(int); // 0x70d1c
    void ShowLine(std::string, int); // 0x70d92

    int m_unk_10; // +0x10
    int m_unk_14; // +0x14
    int m_unk_18; // +0x18
    int m_unk_1C; // +0x1C
    std::vector<std::string> m_unk_20; // +0x20
    std::vector<std::string> m_unk_2C; // +0x2C
    std::vector<std::string> m_unk_38; // +0x38
    std::vector<std::string> m_unk_44; // +0x44
    std::vector<std::string> m_unk_50; // +0x50
    std::vector<std::string> m_unk_5C; // +0x5C
    std::vector<std::string> m_unk_68; // +0x68
    std::map<std::string, std::string> m_unk_74; // +0x74
};
SIZE_IS(MinigameArea, 0x8C);
AT(MinigameArea, m_unk_10, 0x10);
AT(MinigameArea, m_unk_38, 0x38);
AT(MinigameArea, m_unk_74, 0x74);

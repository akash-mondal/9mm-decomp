#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuWidget.h"
#include "game/RenderFX.h"

// size 0x14
struct MainMenuFirstStartWidget : MenuWidget {
    virtual ~MainMenuFirstStartWidget(); // slot +0x00 0x4f884
    virtual void Show(); // slot +0x0C 0x4f9dc
    virtual void OnEvent(RenderFX::Event &); // slot +0x1C 0x4f868

    MainMenuFirstStartWidget(); // 0x500c6

    bool m_unk_12; // +0x12
};
SIZE_IS(MainMenuFirstStartWidget, 0x14);
AT(MainMenuFirstStartWidget, m_unk_12, 0x12);

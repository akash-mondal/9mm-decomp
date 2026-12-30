#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuWidget.h"
#include "game/RenderFX.h"

// size 0x14
struct MainMenuWidget : MenuWidget {
    virtual ~MainMenuWidget(); // slot +0x00 0x4f8a8
    virtual void Show(); // slot +0x0C 0x4fa26
    virtual void OnEvent(RenderFX::Event &); // slot +0x1C 0x4f862

    MainMenuWidget(); // 0x500f0

    bool m_unk_12; // +0x12
};
SIZE_IS(MainMenuWidget, 0x14);
AT(MainMenuWidget, m_unk_12, 0x12);

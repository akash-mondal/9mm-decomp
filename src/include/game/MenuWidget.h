#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/RenderFX.h"

// size about 0x14 (never allocated alone)
struct MenuWidget {
    virtual ~MenuWidget(); // slot +0x00 0x4f8da
    virtual bool AutoHide() const; // slot +0x08 0x4f846
    virtual void Show(); // slot +0x0C 0x5011a
    virtual void Hide(bool); // slot +0x10 0x4fa70
    virtual void Enable(); // slot +0x14 0x4f8e8
    virtual void Disable(); // slot +0x18 0x4faba
    virtual void OnEvent(RenderFX::Event &); // slot +0x1C 0x4f850
    HEADER_INLINE virtual void UpdateLocalization(); // slot +0x20 0x45c14

    MenuWidget(const char *); // 0x4f94a
    bool IsVisible() const; // 0x4f83a
    gameswf::edit_text_character *GetCharacter(); // 0x4f856

    gameswf::edit_text_character *m_character; // +0x4
    RenderFX *m_renderFX; // +0x8
    int m_unk_C; // +0xC
    bool m_isVisible; // +0x10
    bool m_unk_11; // +0x11
};
SIZE_IS(MenuWidget, 0x14); // estimated
AT(MenuWidget, m_character, 0x4);
AT(MenuWidget, m_unk_C, 0xC);
AT(MenuWidget, m_unk_11, 0x11);

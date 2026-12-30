#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/RenderFX.h"
#include "gameswf/array.h"
#include "gameswf/character.h"
#include "gameswf/weak_ptr.h"

// size about 0x124 (never allocated alone)
struct MenuFX : RenderFX, RenderFX::EventListener {
    struct State;
    // size about 0x5C (never allocated alone)
    struct State {
        HEADER_INLINE virtual ~State() HEADER_EMPTY_BODY // slot +0x00 0x4f61a
        HEADER_INLINE virtual void Create(); // slot +0x08 0x4f4fe
        HEADER_INLINE virtual void Show(); // slot +0x0C 0x4f504
        HEADER_INLINE virtual void Hide(); // slot +0x10 0x4f50a
        HEADER_INLINE virtual void GotFocus(); // slot +0x14 0x4f510
        HEADER_INLINE virtual void LostFocus(); // slot +0x18 0x4f516
        HEADER_INLINE virtual void Update(); // slot +0x1C 0x4f51c
        HEADER_INLINE virtual void Update(int); // slot +0x20 0x4f522
        HEADER_INLINE virtual void UpdateBackground(); // slot +0x24 0x4f530
        HEADER_INLINE virtual void UpdateBackground(int); // slot +0x28 0x4f536
        HEADER_INLINE virtual void OnEvent(RenderFX::Event &); // slot +0x2C 0x4f544
        HEADER_INLINE virtual void OnFSCommand(const char *, const char *); // slot +0x30 0x4f54a
        HEADER_INLINE virtual bool CanHandleEvent(RenderFX::Event &); // slot +0x34 0x4f550

        HEADER_INLINE State(const char *); // 0x4f6b2

        MenuFX *m_menuFX; // +0x4
        char pad_8[64]; // +0x8
        gameswf::weak_ptr<gameswf::character> m_unk_48; // +0x48
        gameswf::weak_ptr<gameswf::character> m_unk_50; // +0x50
        int m_unk_58; // +0x58
    };
    virtual ~MenuFX(); // slot +0x00 0x431dc4
    virtual void Unload(); // slot +0x0C 0x431056
    virtual void Update(int, bool); // slot +0x10 0x433d30
    virtual void OnEvent(RenderFX::Event &); // slot +0x18 0x432736
    virtual void OnFSCommand(const char *, const char *); // slot +0x1C 0x430c6c
    virtual bool CanHandleEvent(RenderFX::Event &); // slot +0x20 0x4326ea
    virtual void SetFocusDefault(); // slot +0x24 0x432c40
    virtual void PushMenu(const char *); // slot +0x28 0x4325f4
    virtual void SwitchMenu(const char *); // slot +0x2C 0x4325d2
    virtual void PopMenu(); // slot +0x30 0x433f0e

    MenuFX(); // 0x4307be
    MenuFX::State *GetCurrentState(); // 0x4305a4
    MenuState *GetState(const char *); // 0x4305e0
    void RegisterState(MenuFX::State *, const char *); // 0x4310c2
    void PopAll(); // 0x431138
    void SetMenu(const char *, bool); // 0x432218
    MenuFX::State *GetStateHandler(gameswf::character *); // 0x432616

    gameswf::array<MenuFX::State *> m_unk_104; // +0x104
    gameswf::array<MenuFX::State *> m_unk_114; // +0x114
};
SIZE_IS(MenuFX, 0x124); // estimated
AT(MenuFX, m_unk_104, 0x104);
AT(MenuFX, m_unk_114, 0x114);
SIZE_IS(MenuFX::State, 0x5C); // estimated
AT(MenuFX::State, m_menuFX, 0x4);
AT(MenuFX::State, m_unk_58, 0x58);

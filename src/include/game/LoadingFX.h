#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/RenderFX.h"

// size 0x12C
struct LoadingFX : RenderFX, RenderFX::EventListener {
    virtual ~LoadingFX(); // slot +0x00 0x2610c
    virtual int Load(const char *, gameswf::player_context *); // slot +0x08 0x2607a
    virtual void Unload(); // slot +0x0C 0x26046
    virtual void OnEvent(RenderFX::Event &); // slot +0x18 0x25f42
    virtual void OnFSCommand(const char *, const char *); // slot +0x1C 0x25f54
    virtual bool CanHandleEvent(RenderFX::Event &); // slot +0x20 0x25f66

    LoadingFX(); // 0x25fac

    gameswf::player_context *m_player_context; // +0x104
    RenderFX::InitializationParameters m_initializationParameters; // +0x108
};
SIZE_IS(LoadingFX, 0x12C);
AT(LoadingFX, m_player_context, 0x104);
AT(LoadingFX, m_initializationParameters, 0x108);

#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/RenderFX.h"

// size 0x12C
struct LoadingFX : RenderFX, RenderFX::EventListener {
    HEADER_INLINE virtual ~LoadingFX(); // slot +0x00 0x2610c
    HEADER_INLINE virtual void Load(const char *, gameswf::player_context *); // slot +0x08 0x2607a
    HEADER_INLINE virtual void Unload(); // slot +0x0C 0x26046
    HEADER_INLINE virtual void OnEvent(RenderFX::Event &); // slot +0x18 0x25f42
    HEADER_INLINE virtual void OnFSCommand(const char *, const char *); // slot +0x1C 0x25f54
    HEADER_INLINE virtual bool CanHandleEvent(RenderFX::Event &); // slot +0x20 0x25f66

    HEADER_INLINE LoadingFX(); // 0x25fac

    gameswf::player_context *m_player_context; // +0x104
    RenderFX::InitializationParameters m_initializationParameters; // +0x108
};
SIZE_IS(LoadingFX, 0x12C);
AT(LoadingFX, m_player_context, 0x104);
AT(LoadingFX, m_initializationParameters, 0x108);

inline LoadingFX::LoadingFX()
{
    m_player_context = 0;
    m_initializationParameters.m_unk_0 = 0;
    m_initializationParameters.m_unk_4 = 0;
    m_initializationParameters.m_unk_8 = 0;
    m_initializationParameters.m_unk_1C = 1;
    m_initializationParameters.m_unk_20 = 1.0f;
    m_initializationParameters.m_unk_10 = 0x100;
    m_initializationParameters.m_unk_C = 0x100;
    m_initializationParameters.m_unk_18 = 0x100;
    m_initializationParameters.m_unk_14 = 0x100;
}

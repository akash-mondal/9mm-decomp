#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "vox/NativeSubDecoderState.h"

namespace vox {
// size 0x150
struct NativeSubDecoderIMAADPCMState : vox::NativeSubDecoderState {
    virtual ~NativeSubDecoderIMAADPCMState(); // slot +0x00 0x1e6bb6

    NativeSubDecoderIMAADPCMState(vox::NativePlaylistsManager *); // 0x1e742e

    int m_unk_144; // +0x144
    int m_unk_148; // +0x148
    int m_unk_14C; // +0x14C
};
}
SIZE_IS(vox::NativeSubDecoderIMAADPCMState, 0x150);
AT(vox::NativeSubDecoderIMAADPCMState, m_unk_144, 0x144);
AT(vox::NativeSubDecoderIMAADPCMState, m_unk_14C, 0x14C);

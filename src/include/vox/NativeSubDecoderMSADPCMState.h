#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "vox/NativeSubDecoderState.h"

namespace vox {
// size 0x150
struct NativeSubDecoderMSADPCMState : vox::NativeSubDecoderState {
    virtual ~NativeSubDecoderMSADPCMState(); // slot +0x00 0x1fb0ae

    NativeSubDecoderMSADPCMState(vox::NativePlaylistsManager *); // 0x1fb454

    int m_unk_144; // +0x144
    int m_unk_148; // +0x148
    int m_unk_14C; // +0x14C
};
}
SIZE_IS(vox::NativeSubDecoderMSADPCMState, 0x150);
AT(vox::NativeSubDecoderMSADPCMState, m_unk_144, 0x144);
AT(vox::NativeSubDecoderMSADPCMState, m_unk_14C, 0x14C);

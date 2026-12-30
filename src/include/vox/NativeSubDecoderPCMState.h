#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "vox/NativeSubDecoderState.h"

namespace vox {
// size 0x144
struct NativeSubDecoderPCMState : vox::NativeSubDecoderState {
    virtual ~NativeSubDecoderPCMState(); // slot +0x00 0x1e7578

    NativeSubDecoderPCMState(vox::NativePlaylistsManager *); // 0x1e7d76
};
}
SIZE_IS(vox::NativeSubDecoderPCMState, 0x144);

#include "vox/NativeSubDecoderPCMState.h"
#include "vox/NativePlaylistsManager.h"
#include "vox/NativeSubDecoderState.h"
#include "functions.h"
#include "globals.h"

vox::NativeSubDecoderPCMState::NativeSubDecoderPCMState(vox::NativePlaylistsManager *nativePlaylistsManager)
    : vox::NativeSubDecoderState(nativePlaylistsManager)
{
}

vox::NativeSubDecoderPCMState::~NativeSubDecoderPCMState()
{
}

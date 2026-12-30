#include "vox/NativeSubDecoderMSADPCMState.h"
#include "vox/NativePlaylistsManager.h"
#include "vox/NativeSubDecoderState.h"
#include "functions.h"
#include "globals.h"

vox::NativeSubDecoderMSADPCMState::NativeSubDecoderMSADPCMState(vox::NativePlaylistsManager *nativePlaylistsManager)
    : vox::NativeSubDecoderState(nativePlaylistsManager)
{
}

vox::NativeSubDecoderMSADPCMState::~NativeSubDecoderMSADPCMState()
{
}

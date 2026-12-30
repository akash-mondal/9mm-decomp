#include "vox/NativeSubDecoderIMAADPCMState.h"
#include "functions.h"
#include "globals.h"
#include "vox/NativePlaylistsManager.h"
#include "vox/NativeSubDecoderState.h"

vox::NativeSubDecoderIMAADPCMState::~NativeSubDecoderIMAADPCMState()
{
}

vox::NativeSubDecoderIMAADPCMState::NativeSubDecoderIMAADPCMState(vox::NativePlaylistsManager *nativePlaylistsManager)
    : vox::NativeSubDecoderState(nativePlaylistsManager)
{
}

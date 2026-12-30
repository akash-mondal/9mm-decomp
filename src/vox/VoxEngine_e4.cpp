#include "vox/VoxEngine.h"
#include "functions.h"
#include "globals.h"

void vox::VoxEngine::UpdateThreaded(void *data, void *data2)
{
    UpdateThreaded();
}

void vox::VoxEngine::UpdateThreaded()
{
    UpdateSourcesThreaded();
    UpdateEmittersThreaded();
}

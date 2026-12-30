#include "vox/EmitterHandle.h"
#include "vox/VoxEngineInternal.h"
#include "functions.h"
#include "globals.h"

vox::EmitterHandle::~EmitterHandle()
{
    vox::VoxEngineInternal *voxEngineInternal;
    if (m_voxEngineInternal && (voxEngineInternal = *m_voxEngineInternal) != 0) {
        voxEngineInternal->DecreaseEmitterObjectRefCount(*this);
    }
}

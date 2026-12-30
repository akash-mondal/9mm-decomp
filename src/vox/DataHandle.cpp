#include "vox/DataHandle.h"
#include "vox/VoxEngineInternal.h"
#include "functions.h"
#include "globals.h"

vox::DataHandle::~DataHandle()
{
    vox::VoxEngineInternal *voxEngineInternal;
    if (m_voxEngineInternal && (voxEngineInternal = *m_voxEngineInternal) != 0) {
        voxEngineInternal->DecreaseDataObjectRefCount(*this);
    }
}

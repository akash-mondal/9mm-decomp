// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "vox/VoxEngineInternal.h"
#include "vox/DataHandle.h"
#include "vox/DataObj.h"
#include "vox/EmitterHandle.h"
#include "vox/EmitterObj.h"
#include "vox/Handlable.h"
#include "vox/HandlableContainer.h"
#include "functions.h"
#include <cstdio>
#include <new>

namespace vox {

EmitterObj *VoxEngineInternal::GetEmitterObject(EmitterHandle &emitter)
{
    unsigned int stamp;
    unsigned int slot;
    emitter.GetTimeStamp(stamp, slot);
    if (m_timeStamps[slot] == stamp) {
        Handlable *obj = emitter.GetObjectPointer();
        if (obj) {
            return static_cast<EmitterObj *>(obj);
        }
    }
    Handlable *found = m_emitters.Find(emitter.GetId());
    if (!found) {
        m_newEmitterAccess.GetReadAccess();
        found = m_newEmitters.Find(emitter.GetId());
        m_newEmitterAccess.ReleaseReadAccess();
    }
    if (!found) {
        return 0;
    }
    unsigned int objSlot = found->m_timeStampGroup;
    emitter.SetTimeStamp(m_timeStamps[objSlot], objSlot);
    return static_cast<EmitterObj *>(found);
}

DataObj *VoxEngineInternal::GetDataObject(DataHandle &data)
{
    unsigned int stamp;
    unsigned int slot;
    data.GetTimeStamp(stamp, slot);
    if (m_timeStamps[slot] == stamp) {
        Handlable *obj = data.GetObjectPointer();
        if (obj) {
            return static_cast<DataObj *>(obj);
        }
    }
    Handlable *found = m_dataObjects.Find(data.GetId());
    if (!found) {
        m_newDataAccess.GetReadAccess();
        found = m_newDataObjects.Find(data.GetId());
        m_newDataAccess.ReleaseReadAccess();
    }
    if (!found) {
        return 0;
    }
    unsigned int objSlot = found->m_timeStampGroup;
    data.SetTimeStamp(m_timeStamps[objSlot], objSlot);
    return static_cast<DataObj *>(found);
}

VoxEngineInternal *VoxEngineInternal::GetVoxEngineInternal()
{
    if (!s_voxEngineInternal) {
        VoxEngineInternal *storage = static_cast<VoxEngineInternal *>(VoxAlloc(sizeof(VoxEngineInternal), static_cast<VoxMemHint>(0)));
        new (storage) VoxEngineInternal();
        s_voxEngineInternal = storage;
        if (!storage) {
            printf("[VOX W%d] Assertion failed (%s:%d): VoxEngineInternal creation failed!\n",
                   1, "GetVoxEngineInternal", 0x1b);
        }
    }
    return s_voxEngineInternal;
}

}

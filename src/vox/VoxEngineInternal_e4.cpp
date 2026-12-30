#include "vox/VoxEngineInternal.h"
#include "vox/EmitterHandle.h"
#include "vox/EmitterObj.h"
#include "functions.h"
#include "globals.h"
#include "vox/DataHandle.h"
#include "vox/DataObj.h"

void vox::VoxEngineInternal::Resume(vox::EmitterHandle &emitterHandle, float value)
{
    m_unk_138.GetReadAccess();
    vox::EmitterObj *emitterObj = static_cast<vox::EmitterObj *>(GetEmitterObject(emitterHandle));
    if (emitterObj) {
        emitterObj->Resume(value);
    }
    m_unk_138.ReleaseReadAccess();
}

void vox::VoxEngineInternal::DecreaseDataObjectRefCount(vox::DataHandle &dataHandle)
{
    m_unk_50.GetReadAccess();
    vox::DataObj *dataObj = GetDataObject(dataHandle);
    if (dataObj) {
        dataObj->Release();
        m_unk_C0.Lock();
        if (!dataObj->m_unk_70) {
            dataObj->m_unk_70 = 1;
            m_unk_B8.push_back(*&dataObj);
        }
        m_unk_C0.Unlock();
    }
    m_unk_50.ReleaseReadAccess();
}

#include "vox/VoxEngineInternal.h"
#include "vox/DataHandle.h"
#include "vox/DataObj.h"
#include "vox/EmitterHandle.h"
#include "vox/EmitterObj.h"
#include "vox/Handlable.h"
#include "functions.h"
#include "globals.h"

float vox::VoxEngineInternal::GetDuration(vox::DataHandle &dataHandle)
{
    m_unk_50.GetReadAccess();
    vox::DataObj *dataObj = GetDataObject(dataHandle);
    float amount = dataObj ? dataObj->GetDuration() : 0.0f;
    m_unk_50.ReleaseReadAccess();
    return amount;
}

void vox::VoxEngineInternal::SetPriorityBankId(vox::DataHandle &dataHandle, int value)
{
    m_unk_50.GetReadAccess();
    vox::DataObj *dataObj = GetDataObject(dataHandle);
    if (dataObj) {
        dataObj->m_unk_44 = value;
    }
    m_unk_50.ReleaseReadAccess();
}

void vox::VoxEngineInternal::SetUid(vox::DataHandle &dataHandle, int value)
{
    m_unk_50.GetReadAccess();
    vox::DataObj *dataObj = GetDataObject(dataHandle);
    if (dataObj) {
        dataObj->m_unk_48 = value;
    }
    m_unk_50.ReleaseReadAccess();
}

int vox::VoxEngineInternal::GetUid(vox::DataHandle &dataHandle)
{
    m_unk_50.GetReadAccess();
    vox::DataObj *dataObj = GetDataObject(dataHandle);
    int number = -1;
    if (dataObj) {
        number = dataObj->m_unk_48;
    }
    m_unk_50.ReleaseReadAccess();
    return number;
}

void vox::VoxEngineInternal::DecreaseEmitterObjectRefCount(vox::EmitterHandle &emitterHandle)
{
    m_unk_138.GetReadAccess();
    vox::Handlable *handlable = GetEmitterObject(emitterHandle);
    if (handlable) {
        handlable->Release();
    }
    m_unk_138.ReleaseReadAccess();
}

void vox::VoxEngineInternal::IncreaseEmitterObjectRefCount(vox::EmitterHandle &emitterHandle)
{
    m_unk_138.GetReadAccess();
    vox::Handlable *handlable = GetEmitterObject(emitterHandle);
    if (handlable) {
        handlable->Retain();
    }
    m_unk_138.ReleaseReadAccess();
}

bool vox::VoxEngineInternal::IsPlaying(vox::EmitterHandle &emitterHandle)
{
    m_unk_138.GetReadAccess();
    vox::EmitterObj *emitterObj = static_cast<vox::EmitterObj *>(GetEmitterObject(emitterHandle));
    bool ok = 0;
    if (emitterObj) {
        ok = emitterObj->IsPlaying();
    }
    m_unk_138.ReleaseReadAccess();
    return ok;
}

void vox::VoxEngineInternal::SetGain(vox::EmitterHandle &emitterHandle, float value, float value2)
{
    m_unk_138.GetReadAccess();
    vox::EmitterObj *emitterObj = static_cast<vox::EmitterObj *>(GetEmitterObject(emitterHandle));
    if (emitterObj) {
        emitterObj->SetGain(value, value2);
    }
    m_unk_138.ReleaseReadAccess();
}

void vox::VoxEngineInternal::SetPitch(vox::EmitterHandle &emitterHandle, float value, float value2)
{
    m_unk_138.GetReadAccess();
    vox::EmitterObj *emitterObj = static_cast<vox::EmitterObj *>(GetEmitterObject(emitterHandle));
    if (emitterObj) {
        emitterObj->SetPitch(value, value2);
    }
    m_unk_138.ReleaseReadAccess();
}

float vox::VoxEngineInternal::GetPitch(vox::EmitterHandle &emitterHandle)
{
    m_unk_138.GetReadAccess();
    vox::EmitterObj *emitterObj = static_cast<vox::EmitterObj *>(GetEmitterObject(emitterHandle));
    float amount = emitterObj ? emitterObj->GetPitch() : 0.0f;
    m_unk_138.ReleaseReadAccess();
    return amount;
}

float vox::VoxEngineInternal::GetPlayCursor(vox::EmitterHandle &emitterHandle)
{
    m_unk_138.GetReadAccess();
    vox::EmitterObj *emitterObj = static_cast<vox::EmitterObj *>(GetEmitterObject(emitterHandle));
    float amount = emitterObj ? emitterObj->GetPlayCursor() : 0.0f;
    m_unk_138.ReleaseReadAccess();
    return amount;
}

void vox::VoxEngineInternal::SetPlayCursor(vox::EmitterHandle &emitterHandle, float value)
{
    m_unk_138.GetReadAccess();
    vox::EmitterObj *emitterObj = static_cast<vox::EmitterObj *>(GetEmitterObject(emitterHandle));
    if (emitterObj) {
        emitterObj->SetPlayCursor(value);
    }
    m_unk_138.ReleaseReadAccess();
}

void vox::VoxEngineInternal::SetGroup(vox::EmitterHandle &emitterHandle, int value)
{
    if (static_cast<unsigned int>(value) >= 0x20) {
        printf("[VOX W%d] Emitter group Id cannot be %d (needs %d~%d), set to k_nVoxGroupId_default\n", 3, value, 0, 0x1f);
        value = 0;
    }
    m_unk_138.GetReadAccess();
    vox::EmitterObj *emitterObj = static_cast<vox::EmitterObj *>(GetEmitterObject(emitterHandle));
    if (emitterObj) {
        emitterObj->SetGroup(value);
    }
    m_unk_138.ReleaseReadAccess();
}

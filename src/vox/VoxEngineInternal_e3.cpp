#include "vox/VoxEngineInternal.h"
#include "vox/EmitterObj.h"
#include "vox/DriverMacOSXAudioUnit.h"
#include "vox/FileSystemInterface.h"
#include "vox/DataHandle.h"
#include "vox/DataObj.h"
#include "functions.h"
#include "globals.h"
#include "vox/EmitterHandle.h"
#include "vox/PriorityBankManager.h"

void vox::VoxEngineInternal::Stop(vox::EmitterObj *emitterObj, float value)
{
    if (emitterObj) {
        if (emitterObj->m_unk_58) {
            m_priorityBankManager->RemoveEmitter(emitterObj->m_unk_54, emitterObj);
        }
        emitterObj->m_unk_58 = 0;
        emitterObj->Stop(value);
    }
}

bool vox::VoxEngineInternal::IsSuspended()
{
    m_unk_4B8.Lock();
    int number = m_unk_684;
    m_unk_4B8.Unlock();
    return number > 0;
}

void vox::VoxEngineInternal::Initialize()
{
    if (!m_driverMacOSXAudioUnit) {
        vox::DriverMacOSXAudioUnit *driverMacOSXAudioUnit = vox::CreateDriver();
        m_driverMacOSXAudioUnit = driverMacOSXAudioUnit;
        if (!driverMacOSXAudioUnit) {
            printf("[VOX W%d] Assertion failed (%s:%d): Hardware driver could not be created\n", 1, "Initialize", 0x5c);
        }
    }
    vox::FileSystemInterface::GetInstance();
}

void vox::VoxEngineInternal::IncreaseDataObjectRefCount(vox::DataHandle &dataHandle)
{
    m_unk_50.GetReadAccess();
    vox::DataObj *dataObj = GetDataObject(dataHandle);
    if (dataObj) {
        dataObj->Retain();
    }
    m_unk_50.ReleaseReadAccess();
}

bool vox::VoxEngineInternal::IsReady(vox::DataHandle &dataHandle)
{
    m_unk_50.GetReadAccess();
    vox::DataObj *dataObj = GetDataObject(dataHandle);
    bool ok = 0;
    if (dataObj) {
        ok = dataObj->IsReady();
    }
    m_unk_50.ReleaseReadAccess();
    return ok;
}

vox::EmitterObj *vox::VoxEngineInternal::DetachDataObject(long long value)
{
    vox::EmitterObj *emitterObj = m_unk_4.Detach(value);
    if (!emitterObj) {
        m_unk_84.GetWriteAccess();
        emitterObj = m_unk_24.Detach(value);
        m_unk_84.ReleaseWriteAccess();
    }
    return emitterObj;
}

vox::EmitterObj *vox::VoxEngineInternal::DetachEmitterObject(long long value)
{
    vox::EmitterObj *emitterObj = m_unk_EC.Detach(value);
    if (!emitterObj) {
        m_unk_16C.GetWriteAccess();
        emitterObj = m_unk_10C.Detach(value);
        m_unk_16C.ReleaseWriteAccess();
    }
    return emitterObj;
}

void vox::VoxEngineInternal::Stop(vox::EmitterHandle &emitterHandle, float value)
{
    m_unk_138.GetReadAccess();
    Stop(static_cast<vox::EmitterObj *>(GetEmitterObject(emitterHandle)), value);
    m_unk_138.ReleaseReadAccess();
}

void vox::VoxEngineInternal::Play(vox::EmitterObj *emitterObj, bool enabled, float value)
{
    if (!emitterObj) {
        return;
    }
    if (emitterObj->m_unk_58) {
        m_priorityBankManager->RemoveEmitter(emitterObj->m_unk_54, emitterObj);
        emitterObj->m_unk_58 = 0;
    }
    vox::PriorityBankManager *priorityBankManager = m_priorityBankManager;
    if (priorityBankManager) {
        int number = emitterObj->m_unk_54;
        if (priorityBankManager->AddEmitter(number, emitterObj)) {
            if (emitterObj->IsPlaying()) {
                emitterObj->Reset();
            }
            emitterObj->Play(value);
            emitterObj->SetLoop(enabled);
            emitterObj->m_unk_58 = 1;
            return;
        }
        emitterObj->m_unk_58 = 0;
        emitterObj->Stop(0.0f);
    }
}

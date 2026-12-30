#include "vox/VoxEngineInternal.h"
#include "vox/DecoderInterface.h"
#include "vox/StreamInterface.h"
#include "vox/PriorityBankManager.h"
#include "vox/EmitterHandle.h"
#include "vox/EmitterObj.h"
#include "functions.h"
#include "globals.h"

int vox::VoxEngineInternal::GetGroup(vox::EmitterHandle &emitterHandle)
{
    m_unk_138.GetReadAccess();
    vox::EmitterObj *emitterObj = static_cast<vox::EmitterObj *>(GetEmitterObject(emitterHandle));
    int number = 0;
    if (emitterObj) {
        number = emitterObj->GetGroup();
    }
    m_unk_138.ReleaseReadAccess();
    return number;
}

bool vox::VoxEngineInternal::SetPriorityBank(int value, int value2, int value3, vox::PriorityBankBehavior priorityBankBehavior)
{
    int number = reinterpret_cast<int>(m_priorityBankManager);
    if (number) {
        return reinterpret_cast<vox::PriorityBankManager *>(number)->SetPriorityBank(value, value2, value3, static_cast<vox::PriorityBankBehavior>(priorityBankBehavior));
    }
    return 0;
}

int vox::VoxEngineInternal::RegisterStreamType(vox::StreamInterface *(*a1)(void *))
{
    int number = m_unk_5B4;
    if (number >= 0x1f) {
        printf("[VOX W%d] %s\n", 2, "Maximum stream type reached, cannot add new stream type");
        return -1;
    }
    m_unk_5B4 = number + 1;
    m_unk_534[number] = reinterpret_cast<int>(a1);
    return number;
}

int vox::VoxEngineInternal::RegisterDecoderType(vox::DecoderInterface *(*a1)(void *))
{
    int number = m_unk_638;
    if (number >= 0x1f) {
        printf("[VOX W%d] %s\n", 2, "Maximum decoder type reached, cannot add new decoder type");
        return -1;
    }
    m_unk_638 = number + 1;
    m_unk_5B8[number] = reinterpret_cast<int>(a1);
    return number;
}

void vox::VoxEngineInternal::Set3DEmitterParameterf(vox::EmitterHandle &emitterHandle, int value, float value2)
{
    m_unk_138.GetReadAccess();
    vox::EmitterObj *emitterObj = static_cast<vox::EmitterObj *>(GetEmitterObject(emitterHandle));
    if (emitterObj) {
        emitterObj->Set3DParameterf(value, value2);
    }
    m_unk_138.ReleaseReadAccess();
}

void vox::VoxEngineInternal::Set3DEmitterParameteri(vox::EmitterHandle &emitterHandle, int value, int value2)
{
    m_unk_138.GetReadAccess();
    vox::EmitterObj *emitterObj = static_cast<vox::EmitterObj *>(GetEmitterObject(emitterHandle));
    if (emitterObj) {
        emitterObj->Set3DParameteri(value, value2);
    }
    m_unk_138.ReleaseReadAccess();
}

void vox::VoxEngineInternal::Get3DEmitterPosition(vox::EmitterHandle &emitterHandle, float &value, float &value2, float &value3)
{
    m_unk_138.GetReadAccess();
    vox::EmitterObj *emitterObj = static_cast<vox::EmitterObj *>(GetEmitterObject(emitterHandle));
    if (emitterObj) {
        emitterObj->Get3DParameter3f(8, value, value2, value3);
    }
    m_unk_138.ReleaseReadAccess();
}

void vox::VoxEngineInternal::SetDSPEmitterParameter(vox::EmitterHandle &emitterHandle, int value, void *data)
{
    m_unk_138.GetReadAccess();
    vox::EmitterObj *emitterObj = static_cast<vox::EmitterObj *>(GetEmitterObject(emitterHandle));
    if (emitterObj) {
        emitterObj->SetDSPParameter(value, data);
    }
    m_unk_138.ReleaseReadAccess();
}

void vox::VoxEngineInternal::Set3DListenerPosition(float value, float value2, float value3)
{
    m_unk_4B8.Lock();
    m_unk_4E4 = value;
    m_unk_4E8 = value2;
    m_unk_4EC = value3;
    m_unk_528 = 1;
    m_unk_4B8.Unlock();
}

void vox::VoxEngineInternal::Set3DEmitterPosition(vox::EmitterHandle &emitterHandle, float value, float value2, float value3)
{
    m_unk_138.GetReadAccess();
    vox::EmitterObj *emitterObj = static_cast<vox::EmitterObj *>(GetEmitterObject(emitterHandle));
    if (emitterObj) {
        emitterObj->Set3DParameter3f(8, value, value2, value3);
    }
    m_unk_138.ReleaseReadAccess();
}

void vox::VoxEngineInternal::Set3DListenerOrientation(float value, float value2, float value3, float value4, float value5, float value6)
{
    m_unk_4B8.Lock();
    m_unk_4FC = value;
    m_unk_500 = value2;
    m_unk_504 = value3;
    m_unk_508 = value4;
    m_unk_50C = value5;
    m_unk_510 = value6;
    m_unk_52A = 1;
    m_unk_4B8.Unlock();
}

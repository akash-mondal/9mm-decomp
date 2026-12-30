#include "vox/DriverCallbackSourceInterface.h"
#include "functions.h"
#include "globals.h"

void vox::DriverCallbackSourceInterface::Play()
{
    m_mutex.Lock();
    if (m_unk_7C != -1) {
        m_unk_7C = 1;
    }
    m_mutex.Unlock();
}

float vox::DriverCallbackSourceInterface::GetGain()
{
    m_mutex.Lock();
    float amount = static_cast<float>(m_unk_54) * 6.1035156e-05f;
    m_mutex.Unlock();
    return amount;
}

float vox::DriverCallbackSourceInterface::GetPitch()
{
    m_mutex.Lock();
    float amount = static_cast<float>(m_unk_60) * 6.1035156e-05f;
    m_mutex.Unlock();
    return amount;
}

int vox::DriverCallbackSourceInterface::GetByteOffset()
{
    m_mutex.Lock();
    int number = m_unk_84;
    m_mutex.Unlock();
    return number;
}

void vox::DriverCallbackSourceInterface::SetByteOffset(int value)
{
    m_mutex.Lock();
    m_unk_84 = value;
    m_mutex.Unlock();
}

void vox::DriverCallbackSourceInterface::Update(float value)
{
    m_unk_8 = ((static_cast<int>(16384.0f * value) - m_unk_8) >> 3) + m_unk_8;
}

void vox::DriverCallbackSourceInterface::Pause()
{
    m_mutex.Lock();
    if (m_unk_7C == 1) {
        m_unk_7C = 2;
        m_unk_5C = 0;
        m_unk_58 = 0;
    }
    m_mutex.Unlock();
}

void vox::DriverCallbackSourceInterface::Set3DParameter(int value, void *data)
{
    m_mutex.Lock();
    if (m_unk_80) {
        switch (value) {
        case 0:
            m_unk_BC = *static_cast<int *>(data);
            break;
        case 1:
            m_unk_C0 = *static_cast<float *>(data);
            break;
        case 2:
            m_unk_C4 = *static_cast<float *>(data);
            break;
        case 3:
            m_unk_C8 = *static_cast<float *>(data);
            break;
        case 4:
            m_unk_CC = *static_cast<float *>(data);
            break;
        case 5:
            m_unk_D0 = *static_cast<float *>(data);
            break;
        case 6:
            m_unk_D4 = *static_cast<float *>(data);
            break;
        case 8:
            m_unk_98 = *static_cast<float *>(data);
            m_unk_9C = static_cast<float *>(data)[1];
            m_unk_A0 = static_cast<float *>(data)[2];
            break;
        case 9:
            m_unk_A4 = *static_cast<float *>(data);
            m_unk_A8 = static_cast<float *>(data)[1];
            m_unk_AC = static_cast<float *>(data)[2];
            break;
        case 10:
            m_unk_B0 = *static_cast<float *>(data);
            m_unk_B4 = static_cast<float *>(data)[1];
            m_unk_B8 = static_cast<float *>(data)[2];
            break;
        default:
            printf("[VOX W%d] Remote IO source doesn\'t support property %d\n", 4, value);
        }
    }
    m_mutex.Unlock();
}

vox::DriverCallbackSourceInterface::~DriverCallbackSourceInterface()
{
    vox::DriverCallbackSourceInterface::Cleanup();
}

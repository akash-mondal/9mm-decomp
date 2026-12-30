#include "vox/EmitterObj.h"
#include "functions.h"
#include "globals.h"
#include "vox/DecoderCursorInterface.h"

int vox::EmitterObj::GetGroup()
{
    m_mutex.Lock();
    int number = m_unk_4C;
    m_mutex.Unlock();
    return number;
}

void vox::EmitterObj::SetGroup(int value)
{
    m_mutex.Lock();
    m_unk_4C = value;
    m_mutex.Unlock();
}

float vox::EmitterObj::GetPitch()
{
    m_mutex.Lock();
    float amount = m_unk_98;
    m_mutex.Unlock();
    return amount;
}

void vox::EmitterObj::SetLoop(bool value)
{
    m_mutex.Lock();
    m_unk_B1 = value;
    m_mutex.Unlock();
}

void vox::EmitterObj::Reset()
{
    m_mutex.Lock();
    m_unk_BD = 1;
    m_mutex.Unlock();
}

bool vox::EmitterObj::IsPlaying()
{
    m_mutex.Lock();
    bool ok = 1;
    if (m_unk_B4 != 1) {
        ok = m_unk_B8 == 1;
    }
    m_mutex.Unlock();
    return ok;
}

float vox::EmitterObj::GetPlayCursor()
{
    m_mutex.Lock();
    float amount = 0.0f;
    if (m_unk_48 >= 1) {
        int number = m_driverSourceInterface->GetByteOffset();
        amount = static_cast<float>(number % m_unk_48) / static_cast<float>(m_unk_44);
    }
    m_mutex.Unlock();
    return amount;
}

void vox::EmitterObj::CleanUp()
{
    vox::DecoderCursorInterface *decoderCursorInterface = m_decoderCursorInterface;
    if (decoderCursorInterface) {
        int i = 0;
        if (!decoderCursorInterface->AllowBufferReference()) {
            for (; i < m_unk_128; i = i + 1) {
                unsigned char *items = m_unk_118[i];
                if (items) {
                    VoxFree(items);
                }
            }
        }
    }
    if (m_unk_110) {
        VoxFree(m_unk_110);
    }
    if (m_unk_114) {
        VoxFree(m_unk_114);
    }
}

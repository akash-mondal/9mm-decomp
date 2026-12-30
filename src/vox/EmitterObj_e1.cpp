#include "vox/EmitterObj.h"
#include "functions.h"
#include "globals.h"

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

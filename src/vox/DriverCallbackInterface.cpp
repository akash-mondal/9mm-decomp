#include "vox/DriverCallbackInterface.h"
#include "functions.h"
#include "globals.h"

void vox::DriverCallbackInterface::Set3DParameter(int value, void *data)
{
    m_mutex.Lock();
    _Set3DParameter(value, data);
    m_mutex.Unlock();
}

void vox::DriverCallbackInterface::FillBuffer(short *values, int value)
{
    m_mutex.Lock();
    if (m_unk_30) {
        _FillBuffer(values, value);
    }
    m_mutex.Unlock();
}

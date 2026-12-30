#include "vox/DriverMacOSXAudioUnit.h"
#include "functions.h"
#include "globals.h"

void vox::DriverMacOSXAudioUnit::RampOut()
{
    m_unk_A0 = 1;
}

void vox::DriverMacOSXAudioUnit::PrintDebug()
{
}

vox::DriverMacOSXAudioUnit::~DriverMacOSXAudioUnit() throw()
{
    vox::DriverMacOSXAudioUnit::Shutdown();
    m_mutex.Lock();
    if (reinterpret_cast<void *>(m_unk_80)) {
        VoxFree(reinterpret_cast<void *>(m_unk_80));
    }
    m_mutex.Unlock();
}

vox::DriverMacOSXAudioUnit::DriverMacOSXAudioUnit()
{
    m_unk_80 = 0;
    m_unk_84 = 0;
    m_unk_88 = 0;
    m_unk_8C = 0;
    m_unk_8E = 0;
    m_unk_94 = 0;
    m_unk_95 = 0;
    m_unk_96 = 0;
    m_unk_98 = 0;
    m_unk_9C = 0.0f;
    m_unk_A0 = 0;
    m_unk_A1 = 0;
    vox::DriverMacOSXAudioUnit::Init(0);
}

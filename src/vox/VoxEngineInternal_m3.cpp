#include "vox/VoxEngineInternal.h"
#include "vox/DriverMacOSXAudioUnit.h"
#include "vox/FileSystemInterface.h"
#include "vox/PriorityBankManager.h"
#include "vox/VoxNativeSubDecoder.h"

namespace vox {

VoxEngineInternal *VoxEngineInternal::s_voxEngineInternal = NULL;

VoxEngineInternal::~VoxEngineInternal()
{
    _ReleaseAllDatasource();

    if (m_unk_4.m_unk_0.size() > 0 || m_unk_EC.m_unk_0.size() > 0 ||
        m_unk_24.m_unk_0.size() > 0 || m_unk_10C.m_unk_0.size() > 0) {
        printf("[VOX W%d] Assertion failed (%s:%d): Not all data was released\n",
               1, __FUNCTION__, 0x4c);
    }

    VoxNativeSubDecoder::Clean();

    if (m_priorityBankManager) {
        m_priorityBankManager->~PriorityBankManager();
        VoxFree(m_priorityBankManager);
    }

    if (m_driverMacOSXAudioUnit) {
        m_driverMacOSXAudioUnit->~DriverMacOSXAudioUnit();
        VoxFree(m_driverMacOSXAudioUnit);
    }

    FileSystemInterface::DestroyInstance();

    if (m_unk_688) {
        VoxFree(m_unk_688);
    }

    s_voxEngineInternal = NULL;
}

}

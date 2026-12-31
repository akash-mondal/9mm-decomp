#include "glitch/ps/PSConstants.h"
// TrackingLog.cpp
#include "game/TrackingLog.h"
#include "glitch/IDevice.h"
#include "glitch/io/CWriteFile.h"
#include "glitch/io/IFileSystem.h"
#include "glitch/io/IReadFile.h"
#include "glitch/io/IWriteFile.h"

namespace {

const char *const TRACKING_LOG_FILE[7] = {"tracklog.sav"};

}

struct DeviceEx : glitch::IDevice {
    char pad_24[0x10];
    glitch::io::IFileSystem *m_fileSystem; // +0x34
};

extern DeviceEx *g_device;

TrackingLog::TrackingLog()
{
    if (Singleton[0] != 0) {
        printf("assert %s failed(%d) %s\n", "0 == Singleton", 0xfd,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Game/Progress/TrackingLog.cpp");
    }

    Singleton[0] = this;
    m_szRecievedResponse[0] = 0;
    m_unk_DAC8 = 0;
    memset(&m_unk_4, 0, 0xdac0);
    m_unk_DAC4 = 0;
}

void TrackingLog::SaveLog()
{
    glitch::core::stringc logName(TRACKING_LOG_FILE[0]);
    glitch::io::IWriteFile *file = g_device->m_fileSystem->createAndWriteFile(logName.c_str(), false);
    if (!file)
        return;

    int size = 0x38;
    file->write(&size, 4);
    file->write(&m_unk_DAC4, 4);
    file->write(&m_unk_4, m_unk_DAC4 * 0x38);
    file->flush();
    file->drop();
}

void TrackingLog::LoadLog()
{
    glitch::core::stringc logName(TRACKING_LOG_FILE[0]);
    glitch::io::IReadFile *file = g_device->m_fileSystem->createAndOpenFile(logName.c_str());
    if (!file)
        return;

    int size;
    file->read(&size, 4);
    if (size == 0x38) {
        file->read(&m_unk_DAC4, 4);
        file->read(&m_unk_4, m_unk_DAC4 * 0x38);
    }
    file->drop();
}

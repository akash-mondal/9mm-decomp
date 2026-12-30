// MpProfile_m1.cpp
#include "game/MpProfile.h"
#include "functions.h"
#include "globals.h"

extern "C" {
void XP_API_MEMSET(void *, int, unsigned int);
int XP_API_FILE_OPEN(const char *, const char *);
void XP_API_FILE_WRITE(const void *, unsigned int, unsigned int, int);
void XP_API_FILE_READ(void *, unsigned int, unsigned int, int);
void XP_API_FILE_CLOSE(int);
void XP_DEBUG_OUT(const char *, ...);
}

bool MpProfile::SaveProfile(bool resetProfile)
{
    char savePath[1024];
    const char *profileFileName = MP_PROFILE_FILE_NAME;

    GetSaveFilePath(savePath, profileFileName);
    int file = XP_API_FILE_OPEN(savePath, "wb+");
    if (!file) {
        XP_DEBUG_OUT("MpProfile::SaveProfile(), Error creating file %s \n", profileFileName);
        return false;
    }

    if (resetProfile) {
        XP_API_MEMSET(this, 0, 0x14);
        m_unk_14 = 0x13a2;
        m_unk_18 = 0x235d;
    }

    int version = 0x10;
    XP_API_FILE_WRITE(&version, 4, 1, file);
    XP_API_FILE_WRITE(this, 1, 0x14, file);
    XP_API_FILE_WRITE(&m_unk_14, 4, 2, file);
    XP_API_FILE_WRITE(&m_unk_1C, 4, 1, file);
    XP_API_FILE_WRITE(&m_unk_20, 4, 1, file);
    XP_API_FILE_WRITE(&m_unk_24, 4, 1, file);
    XP_API_FILE_WRITE(&m_unk_28, 4, 1, file);
    XP_API_FILE_WRITE(&m_unk_2C, 4, 1, file);
    XP_API_FILE_WRITE(&m_unk_30, 4, 1, file);
    XP_API_FILE_WRITE(&m_unk_34, 4, 1, file);
    XP_API_FILE_WRITE(&m_unk_38, 4, 1, file);
    XP_API_FILE_CLOSE(file);

    return true;
}

bool MpProfile::LoadProfile()
{
    char savePath[1024];
    const char *profileFileName = MP_PROFILE_FILE_NAME;

    GetSaveFilePath(savePath, profileFileName);
    int file = XP_API_FILE_OPEN(savePath, "rb");
    if (!file) {
        XP_DEBUG_OUT("MpProfile::LoadProfile(), File %s not found, creating!\n", profileFileName);
        return SaveProfile(true);
    }

    int version;
    XP_API_FILE_READ(&version, 4, 1, file);
    XP_API_FILE_READ(this, 1, 0x14, file);
    XP_API_FILE_READ(&m_unk_14, 4, 2, file);
    XP_API_FILE_READ(&m_unk_1C, 4, 1, file);
    XP_API_FILE_READ(&m_unk_20, 4, 1, file);
    XP_API_FILE_READ(&m_unk_24, 4, 1, file);
    XP_API_FILE_READ(&m_unk_28, 4, 1, file);
    XP_API_FILE_READ(&m_unk_2C, 4, 1, file);
    XP_API_FILE_READ(&m_unk_30, 4, 1, file);
    XP_API_FILE_READ(&m_unk_34, 4, 1, file);
    XP_API_FILE_READ(&m_unk_38, 4, 1, file);
    XP_API_FILE_CLOSE(file);

    if (version != 0x10)
        SaveProfile(true);

    return true;
}

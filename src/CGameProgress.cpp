#include "glitch/ps/PSConstants.h"
#include "game/CGameProgress.h"
#include "game/CLevel.h"
#include <vector>
#include "game/CMemoryStream.h"
#include "game/MpProfile.h"
#include "glitch/IDevice.h"
#include "glitch/io/CWriteFile.h"
#include "glitch/io/IReadFile.h"
#include "glitch/io/IFileSystem.h"


CWeaponManager::WeaponsState::WeaponsState(const WeaponsState &other)
    : m_unk_0(other.m_unk_0)
{
    for (int i = 0; i < 10; ++i)
        m_unk_C[i] = other.m_unk_C[i];
}

struct AddLevelWeaponsCopy { std::vector<int> v; int a0, a1, a2, a3, a4, a5, a6, a7, a8, a9; };
typedef void (CWeaponManager::*AddLevelWeaponsFn)(AddLevelWeaponsCopy);
void CGameProgress::AddLevelWeapons()
{
    AddLevelWeaponsFn fn = reinterpret_cast<AddLevelWeaponsFn>(&CWeaponManager::AddWeaponsAndAmmoFromWeaponsState);
    (CLevel::GetLevel()->m_weaponManager->*fn)(*reinterpret_cast<const AddLevelWeaponsCopy *>(&m_weaponStates[m_unk_0]));
}

CGameProgress::CGameProgress()
{
    if (Singleton[0] != 0) {
        printf("assert %s failed(%d) %s\n", "0 == Singleton", 36,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/GameProgress.cpp");
    }

    Singleton[0] = this;
    Reset();
}

void CGameProgress::Reset()
{
    m_unk_0 = -1;
    m_unk_4 = -1;
    for (int i = 0; i < 12; ++i)
        m_unk_8[i] = false;
    m_unk_8[0] = true;

    m_trophyManager.Reset();
    m_upgradesManager.Reset();

    memset(&m_unk_EC, 0, 16);
    memset(pad_FC, 0, sizeof(pad_FC));

    for (int i = 0; i < 12; ++i)
        m_weaponStates[i].Reset();
}

void CGameProgress::SetUid(const char *uid)
{
    size_t length = strlen(uid);
    memcpy(pad_FC, uid, length);
}

char *CGameProgress::GetUid()
{
    return pad_FC;
}


extern glitch::IDevice *g_device;

#pragma clang optimize off
#pragma clang optimize on

void CGameProgress::UpdateNextLevelStartingWeapons()
{
    if (static_cast<unsigned int>(m_unk_0) > 0xA)
        return;

    if (m_unk_0 != 3) {
        CWeaponManager::WeaponsState state =
            CLevel::GetLevel()->m_weaponManager->GetCurrentWeaponsState();
        CWeaponManager::WeaponsState &dst = m_weaponStates[m_unk_0 + 1];
        dst.m_unk_0 = state.m_unk_0;
        dst.m_unk_C[0] = state.m_unk_C[0];
        dst.m_unk_C[1] = state.m_unk_C[1];
        dst.m_unk_C[2] = state.m_unk_C[2];
        dst.m_unk_C[3] = state.m_unk_C[3];
        dst.m_unk_C[4] = state.m_unk_C[4];
        dst.m_unk_C[5] = state.m_unk_C[5];
        dst.m_unk_C[6] = state.m_unk_C[6];
        dst.m_unk_C[7] = state.m_unk_C[7];
        dst.m_unk_C[8] = state.m_unk_C[8];
        dst.m_unk_C[9] = state.m_unk_C[9];
        return;
    }

    m_weaponStates[4].m_unk_0 = m_weaponStates[3].m_unk_0;
    m_weaponStates[4].m_unk_C[0] = m_weaponStates[3].m_unk_C[0];
    m_weaponStates[4].m_unk_C[1] = m_weaponStates[3].m_unk_C[1];
    m_weaponStates[4].m_unk_C[2] = m_weaponStates[3].m_unk_C[2];
    m_weaponStates[4].m_unk_C[3] = m_weaponStates[3].m_unk_C[3];
    m_weaponStates[4].m_unk_C[4] = m_weaponStates[3].m_unk_C[4];
    m_weaponStates[4].m_unk_C[5] = m_weaponStates[3].m_unk_C[5];
    m_weaponStates[4].m_unk_C[6] = m_weaponStates[3].m_unk_C[6];
    m_weaponStates[4].m_unk_C[7] = m_weaponStates[3].m_unk_C[7];
    m_weaponStates[4].m_unk_C[8] = m_weaponStates[3].m_unk_C[8];
    m_weaponStates[4].m_unk_C[9] = m_weaponStates[3].m_unk_C[9];

    int weaponType = CLevel::GetLevel()->m_weaponManager->GetCurrentWeaponType();
    unsigned int ammo = m_weaponStates[m_unk_0 + 1].m_unk_C[1];
    if (!Singleton[0]) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x1b,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/GameProgress.h");
    }
    m_weaponStates[m_unk_0 + 1].m_unk_C[1] =
        ammo - Singleton[0]->m_trophyManager.GetLevelStatistics()[2];

    if (m_weaponStates[m_unk_0 + 1].m_unk_C[weaponType] < 0)
        m_weaponStates[m_unk_0 + 1].m_unk_C[weaponType] = 0;
}

bool CGameProgress::Load()
{
    glitch::io::IReadFile *file = g_device->m_fileSystem->createAndOpenFile("progress.sav");
    if (!file) {
        Reset();
        return false;
    }

    int size = file->getSize();
    CMemoryStream stream(size);
    char *data = stream.GetData(size);
    file->read(data, size);
    file->drop();

    if (stream.ReadInt() != 0x11) {
        remove("progress.sav");
        Reset();
        return false;
    }

    m_unk_0 = stream.ReadInt();
    m_unk_4 = stream.ReadInt();
    int flagCount = stream.ReadInt();
    for (int index = 0; index < flagCount; ++index) {
        bool value = stream.ReadBool();
        if (index < 12)
            m_unk_8[index] = value;
    }

    m_trophyManager.Load(stream);
    m_upgradesManager.Load(stream);
    stream.ReadData(&m_unk_EC, 0x10);
    stream.ReadData(pad_FC, 100);

    for (int index = 1; index != 0xB; ++index)
        m_weaponStates[index].Load(&stream);

    return true;
}

bool CGameProgress::SyncValues(const char *uid,
                              int &value0, int &value1, int &value2, int &value3,
                              int &value4, int &value5, int &value6, int &value7,
                              int &value8, int &value9, int &value10, int &value11,
                              int &value12, int &value13, int &value14, int &value15,
                              int &value16)
{
    const char *storedUid = reinterpret_cast<const char *>(&m_unk_EC);
    bool uidDiffers = strcmp(uid, storedUid) != 0;
    bool storedUidEmpty = (char)m_unk_EC == '\0';

    bool upgradesChanged = m_upgradesManager.SyncValues(
        storedUidEmpty, uidDiffers,
        value0, value1, value2, value3, value4, value5, value6, value7,
        value8, value9, value10, value11, value12, value13, value14, value15);
    if (!upgradesChanged) {
        if (!MpProfile::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x11,
                   "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/MultiplayerManager/MpProfile.h");
        }
        MpProfile::Singleton->m_unk_14 = 0x13a2;
        if (!MpProfile::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x11,
                   "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/MultiplayerManager/MpProfile.h");
        }
        MpProfile::Singleton->m_unk_18 = 0x235d;
        if (!MpProfile::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x11,
                   "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/MultiplayerManager/MpProfile.h");
        }
        MpProfile::Singleton->m_unk_1C = 0;
        if (!MpProfile::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x11,
                   "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/MultiplayerManager/MpProfile.h");
        }
        MpProfile::Singleton->SaveProfile(false);
    }

    bool trophiesChanged = m_trophyManager.SyncValues(
        storedUidEmpty, uidDiffers, value15, value16);

    char *dst = const_cast<char *>(storedUid);
    *reinterpret_cast<int *>(dst) = *reinterpret_cast<const int *>(uid);
    *reinterpret_cast<int *>(dst + 4) = *reinterpret_cast<const int *>(uid + 4);
    *reinterpret_cast<int *>(dst + 8) = *reinterpret_cast<const int *>(uid + 8);
    *reinterpret_cast<int *>(dst + 12) = *reinterpret_cast<const int *>(uid + 12);

    return trophiesChanged | upgradesChanged;
}

bool CGameProgress::Save()
{
    CMemoryStream stream(0x400);
    stream.WriteInt(0x11);
    stream.WriteInt(m_unk_0);
    stream.WriteInt(m_unk_4);
    stream.WriteInt(0xC);

    for (int index = 0; index < 12; ++index)
        stream.WriteBool(m_unk_8[index]);

    m_trophyManager.Save(stream);
    m_upgradesManager.Save(stream);
    stream.WriteData(&m_unk_EC, 0x10);
    stream.WriteData(pad_FC, 100);

    for (int index = 1; index != 0xC; ++index)
        m_weaponStates[index].Save(&stream);

    glitch::io::IWriteFile *file =
        g_device->m_fileSystem->createAndWriteFile("progress.sav", false);
    if (file) {
        file->write(stream.m_unk_0, stream.m_unk_8);
        file->drop();
        return true;
    }

    return false;
}

#include <vector>

namespace std {

template <>
__attribute__((noinline))
vector<int> &vector<int>::operator=(const vector<int> &other)
{
    if (this != &other) {
        const size_type otherLength = other.size();
        if (otherLength > capacity()) {
            pointer tmp = _M_allocate_and_copy(otherLength, other.begin(), other.end());
            std::_Destroy(_M_impl._M_start, _M_impl._M_finish, _M_get_Tp_allocator());
            _M_deallocate(_M_impl._M_start,
                          _M_impl._M_end_of_storage - _M_impl._M_start);
            _M_impl._M_start = tmp;
            _M_impl._M_end_of_storage = _M_impl._M_start + otherLength;
        } else if (size() >= otherLength) {
            std::_Destroy(std::copy(other.begin(), other.end(), begin()),
                          end(), _M_get_Tp_allocator());
        } else {
            std::copy(other._M_impl._M_start,
                      other._M_impl._M_start + size(),
                      _M_impl._M_start);
            std::__uninitialized_copy_a(other._M_impl._M_start + size(),
                                        other._M_impl._M_finish,
                                        _M_impl._M_finish,
                                        _M_get_Tp_allocator());
        }
        _M_impl._M_finish = _M_impl._M_start + otherLength;
    }
    return *this;
}

}

#include "game/CGameProgress.h"
#include "game/CMemoryStream.h"
#include "game/CLevel.h"
#include "game/MpProfile.h"
#include "glitch/IDevice.h"
#include "glitch/io/CWriteFile.h"
#include "glitch/io/IReadFile.h"
#include "glitch/io/IFileSystem.h"

extern glitch::IDevice **g_00514658;
extern MpProfile **g_005146ac;

bool CGameProgress::Save()
{
    CMemoryStream stream(0x400);
    stream.WriteInt(0x11);
    stream.WriteInt(m_unk_0);
    stream.WriteInt(m_unk_4);
    stream.WriteInt(0xC);

    stream.WriteBool(m_unk_8);
    for (int index = 0; index < 11; ++index)
        stream.WriteBool(pad_9[index]);

    m_trophyManager.Save(stream);
    m_upgradesManager.Save(stream);
    stream.WriteData(&m_unk_EC, 0x10);
    stream.WriteData(pad_FC, 100);

    for (int index = 1; index != 0xC; ++index)
        m_weaponStates[index].Save(&stream);

    bool saved = false;
    glitch::io::CWriteFile *file =
        (*g_00514658)->m_fileSystem->createAndWriteFile("progress.sav", false);
    if (file) {
        file->write(stream.m_unk_0, stream.m_unk_8);
        file->drop();
        saved = true;
    }

    return saved;
}

int CGameProgress::SyncValues(const char *uid,
                              int &value0, int &value1, int &value2, int &value3,
                              int &value4, int &value5, int &value6, int &value7,
                              int &value8, int &value9, int &value10, int &value11,
                              int &value12, int &value13, int &value14, int &value15,
                              int &value16)
{
    const char *storedUid = reinterpret_cast<const char *>(&m_unk_EC);
    bool uidDiffers = strcmp(uid, storedUid) != 0;
    bool storedUidEmpty = storedUid[0] == '\0';

    bool upgradesChanged = m_upgradesManager.SyncValues(
        storedUidEmpty, uidDiffers,
        value0, value1, value2, value3, value4, value5, value6, value7,
        value8, value9, value10, value11, value12, value13, value14, value15);
    if (!upgradesChanged) {
        if (!(*g_005146ac)) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x11,
                   "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/MultiplayerManager/MpProfile.h");
        }
        (*g_005146ac)->m_unk_14 = 0x13a2;
        if (!(*g_005146ac)) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x11,
                   "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/MultiplayerManager/MpProfile.h");
        }
        (*g_005146ac)->m_unk_18 = 0x235d;
        if (!(*g_005146ac)) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x11,
                   "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/MultiplayerManager/MpProfile.h");
        }
        (*g_005146ac)->m_unk_1C = 0;
        if (!(*g_005146ac)) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x11,
                   "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/MultiplayerManager/MpProfile.h");
        }
        (*g_005146ac)->SaveProfile(false);
    }

    bool trophiesChanged = m_trophyManager.SyncValues(
        storedUidEmpty, uidDiffers, value15, value16);

    m_unk_EC = *reinterpret_cast<const int *>(uid);
    m_unk_F0 = *reinterpret_cast<const int *>(uid + 4);
    m_unk_F4 = *reinterpret_cast<const int *>(uid + 8);
    m_unk_F8 = *reinterpret_cast<const int *>(uid + 12);

    return trophiesChanged || upgradesChanged;
}

bool CGameProgress::Load()
{
    glitch::io::IReadFile *file = (*g_00514658)->m_fileSystem->createAndOpenFile("progress.sav");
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
        if (index <= 0xB) {
            if (index == 0)
                m_unk_8 = value;
            else
                pad_9[index - 1] = value;
        }
    }

    m_trophyManager.Load(stream);
    m_upgradesManager.Load(stream);
    stream.ReadData(&m_unk_EC, 0x10);
    stream.ReadData(pad_FC, 100);

    for (int index = 1; index != 0xB; ++index)
        m_weaponStates[index].Load(&stream);

    return true;
}

#pragma clang optimize off
void CGameProgress::UpdateNextLevelStartingWeapons()
{
    if (static_cast<unsigned int>(m_unk_0) > 0xA)
        return;

    if (m_unk_0 != 3) {
        CWeaponManager::WeaponsState state =
            CLevel::GetLevel()->m_weaponManager->GetCurrentWeaponsState();
        m_weaponStates[m_unk_0 + 1].m_unk_0 = state.m_unk_0;
        for (int index = 0; index < 10; ++index)
            m_weaponStates[m_unk_0 + 1].m_unk_C[index] = state.m_unk_C[index];
        return;
    }

    m_weaponStates[4].m_unk_0 = m_weaponStates[3].m_unk_0;
    for (int index = 0; index < 10; ++index)
        m_weaponStates[4].m_unk_C[index] = m_weaponStates[3].m_unk_C[index];

    int weaponType = CLevel::GetLevel()->m_weaponManager->GetCurrentWeaponType();
    int ammo = m_weaponStates[m_unk_0 + 1].m_unk_C[1];
    if (!Singleton[0]) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x1b,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/GameProgress.h");
    }
    m_weaponStates[m_unk_0 + 1].m_unk_C[1] =
        ammo - Singleton[0]->m_trophyManager.GetLevelStatistics()[2];

    if (m_weaponStates[m_unk_0 + 1].m_unk_C[weaponType] < 0)
        m_weaponStates[m_unk_0 + 1].m_unk_C[weaponType] = 0;
}
#pragma clang optimize on

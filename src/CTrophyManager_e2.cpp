// Game/Progress/TrophyManager.cpp
#include <vector>

extern "C" void _ZdlPv(void *);

namespace std {

template <>
_Vector_base<int, allocator<int> >::~_Vector_base()
{
}

template <>
vector<int>::~vector() __attribute__((noinline))
{
    std::_Destroy(
        this->_M_impl._M_start, this->_M_impl._M_finish, _M_get_Tp_allocator());
    if (this->_M_impl._M_start != 0)
        _ZdlPv(this->_M_impl._M_start);
}

template <>
void vector<int>::resize(size_type, int) __attribute__((noinline));

}

#include "std.h"

#include "game/CTrophyManager.h"
#include "game/CMemoryStream.h"
#include "game/Application.h"
#include "anon/AchievementPerLevelData.h"
#include "glitch/IDevice.h"
#include "glitch/io/IFileSystem.h"
#include "glitch/io/IReadFile.h"
#include <cstdio>
#include <cstring>

extern glitch::IDevice **g_00514658;

namespace {
const char *kAssertionFile = "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Game/Progress/TrophyManager.cpp";
}

bool CTrophyManager::IsTrophyUnlocked(int eTrophyID) const
{
    if (static_cast<unsigned int>(eTrophyID) >= 0x26)
        printf("assert %s failed(%d) %s\n",
               "eTrophyID >= 0 && eTrophyID < E_TROPHY_ID_COUNT",
               0x213,
               kAssertionFile);
    return m_unk_0[eTrophyID];
}

void CTrophyManager::OnBulletTimeStart()
{
    m_unk_40 = 0;
    m_unk_44 = 0;
    m_unk_84 = Application::GetInstance()->m_unk_70;
}

void CTrophyManager::Save(CMemoryStream &stream)
{
    stream.WriteData(this, 0x26);
    stream.WriteInt(m_unk_28);
    stream.WriteInt(m_unk_2C);
    stream.WriteInt(m_unk_3C);
}

void CTrophyManager::Load(CMemoryStream &stream)
{
    stream.ReadData(this, 0x26);
    m_unk_28 = stream.ReadInt();
    m_unk_2C = stream.ReadInt();
    m_unk_3C = stream.ReadInt();
    m_unk_94 = 0;
}

void CTrophyManager::SaveCheckpoint(CMemoryStream &stream)
{
    stream.WriteInt(m_unk_30);
    stream.WriteBool(m_unk_38);
    stream.WriteBool(m_unk_39);
    stream.WriteBool(m_unk_49);
    stream.WriteData(&m_levelStatistics, 0x20);
    AchievementPerLevelData::Save(m_achievementsThisLevel);
}

void CTrophyManager::OnBulletTimeEnd()
{
    int startTime = m_unk_7C;
    m_unk_7C = startTime + Application::GetInstance()->m_unk_70 - m_unk_84;
}

CTrophyManager::~CTrophyManager()
{
}

void CTrophyManager::OnMpMatchStarted()
{
    m_unk_4C = 0;
    m_levelStatistics = 0;
    m_unk_68 = 0;
    m_unk_6C = 0;
    m_unk_70 = 0;
    m_unk_74 = 0;
    m_unk_78 = 0;
    m_unk_7C = 0;
    m_unk_80 = 0;
    m_achievementsThisLevel.resize(0, 0);
}

void CTrophyManager::OnSpLevelStart()
{
    m_unk_30 = 0;
    m_unk_38 = 1;
    m_unk_39 = 0;
    m_unk_49 = 1;
    m_levelStatistics = 0;
    m_unk_68 = 0;
    m_unk_6C = 0;
    m_unk_70 = 0;
    m_unk_74 = 0;
    m_unk_78 = 0;
    m_unk_7C = 0;
    m_unk_80 = 0;
    m_achievementsThisLevel.resize(0, 0);
}

void CTrophyManager::Reset()
{
    m_unk_0[0] = 0;
    m_unk_0[1] = 0;
    m_unk_0[2] = 0;
    m_unk_0[3] = 0;
    m_unk_0[4] = 0;
    m_unk_0[5] = 0;
    m_unk_0[6] = 0;
    m_unk_0[7] = 0;
    m_unk_0[8] = 0;
    m_unk_0[9] = 0;
    m_unk_0[10] = 0;
    m_unk_0[11] = 0;
    m_unk_0[12] = 0;
    m_unk_0[13] = 0;
    m_unk_0[14] = 0;
    m_unk_0[15] = 0;
    m_unk_0[16] = 0;
    m_unk_0[17] = 0;
    m_unk_0[18] = 0;
    m_unk_0[19] = 0;
    m_unk_0[20] = 0;
    m_unk_0[21] = 0;
    m_unk_0[22] = 0;
    m_unk_0[23] = 0;
    m_unk_0[24] = 0;
    m_unk_0[25] = 0;
    m_unk_0[26] = 0;
    m_unk_0[27] = 0;
    m_unk_0[28] = 0;
    m_unk_0[29] = 0;
    m_unk_0[30] = 0;
    m_unk_0[31] = 0;
    m_unk_0[32] = 0;
    m_unk_0[33] = 0;
    m_unk_0[34] = 0;
    m_unk_0[35] = 0;
    m_unk_24 = 0;
    m_unk_28 = 0;
    m_unk_2C = 0;
    m_unk_30 = 0;
    m_unk_38 = 0;
    m_unk_39 = 0;
    m_unk_3C = 0;
    m_unk_40 = 0;
    m_unk_44 = 0;
    m_unk_48 = 0;
    m_unk_4C = 0;
    m_unk_50 = 0;
    m_unk_54 = 0;
    m_unk_58 = 0;
    m_unk_5C = 0;
    m_unk_60 = 0;
    m_levelStatistics = 0;
    m_unk_68 = 0;
    m_unk_6C = 0;
    m_unk_70 = 0;
    m_unk_74 = 0;
    m_unk_78 = 0;
    m_unk_7C = 0;
    m_unk_80 = 0;
    m_achievementsThisLevel.resize(0, 0);
    m_achievementsThisLevel.reserve(0x26);
    m_unk_94 = 1;
}

CTrophyManager::CTrophyManager()
{
    Reset();
}

void CTrophyManager::LoadCheckpoint(CMemoryStream &stream)
{
    m_unk_30 = stream.ReadInt();
    m_unk_38 = stream.ReadBool();
    if (stream.ReadBool())
        m_unk_39 = 1;
    if (!stream.ReadBool())
        m_unk_49 = 0;
    stream.ReadData(&m_levelStatistics, 0x20);

    const char *fileName = AchievementPerLevelData::FILE_NAME;
    glitch::io::IReadFile *file = (*g_00514658)->m_fileSystem->createAndOpenFile(fileName);
    if (file) {
        const int fileSize = file->getSize();
        CMemoryStream data(fileSize);
        file->read(data.GetData(fileSize), fileSize);
        file->drop();
        m_achievementsThisLevel.resize(data.ReadInt());
        if (m_achievementsThisLevel.size() != 0)
            data.ReadData(&m_achievementsThisLevel[0], m_achievementsThisLevel.size() * sizeof(int));
    }
}

void CTrophyManager::OnSpLevelRestart()
{
    OnSpLevelStart();
    m_unk_39 = 1;
    m_unk_49 = 0;
}

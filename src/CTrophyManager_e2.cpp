// Game/Progress/TrophyManager.cpp
#include <vector>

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
#include "functions.h"
#include "globals.h"

extern glitch::IDevice *g_device;

namespace {
const char *kAssertionFile = "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Game/Progress/TrophyManager.cpp";
}

void CTrophyManager::OnSpLevelRestart()
{
    OnSpLevelStart();
    m_unk_39 = 1;
    m_unk_49 = 0;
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
    glitch::io::IReadFile *file = g_device->m_fileSystem->createAndOpenFile(fileName);
    if (file) {
        const int fileSize = file->getSize();
        CMemoryStream data(fileSize);
        void *buffer = data.GetData(fileSize);
        file->read(buffer, fileSize);
        file->drop();
        m_achievementsThisLevel.resize(data.ReadInt());
        if (m_achievementsThisLevel.size() != 0)
            data.ReadData(&m_achievementsThisLevel[0], m_achievementsThisLevel.size() * sizeof(int));
    }
}

CTrophyManager::CTrophyManager()
{
    Reset();
}

void CTrophyManager::Reset()
{
    memset(m_unk_0, 0, 0x26);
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
    memset(&m_levelStatistics, 0, 8 * sizeof(int));
    m_achievementsThisLevel.resize(0, 0);
    m_achievementsThisLevel.reserve(0x26);
    m_unk_94 = 1;
}

void CTrophyManager::OnSpLevelStart()
{
    m_unk_30 = 0;
    m_unk_38 = 1;
    m_unk_39 = 0;
    m_unk_49 = 1;
    memset(&m_levelStatistics, 0, 8 * sizeof(int));
    m_achievementsThisLevel.resize(0, 0);
}

void CTrophyManager::OnMpMatchStarted()
{
    m_unk_4C = 0;
    memset(&m_levelStatistics, 0, 8 * sizeof(int));
    m_achievementsThisLevel.resize(0, 0);
}

CTrophyManager::~CTrophyManager()
{
}

void CTrophyManager::OnBulletTimeEnd()
{
    int startTime = m_unk_7C;
    m_unk_7C = startTime + Application::GetInstance()->m_unk_70 - m_unk_84;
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

void CTrophyManager::Load(CMemoryStream &stream)
{
    stream.ReadData(this, 0x26);
    m_unk_28 = stream.ReadInt();
    m_unk_2C = stream.ReadInt();
    m_unk_3C = stream.ReadInt();
    m_unk_94 = 0;
}

void CTrophyManager::Save(CMemoryStream &stream)
{
    stream.WriteData(this, 0x26);
    stream.WriteInt(m_unk_28);
    stream.WriteInt(m_unk_2C);
    stream.WriteInt(m_unk_3C);
}

void CTrophyManager::OnBulletTimeStart()
{
    m_unk_40 = 0;
    m_unk_44 = 0;
    m_unk_84 = Application::GetInstance()->m_unk_70;
}

bool CTrophyManager::IsTrophyUnlocked(int value) const
{
    if (static_cast<unsigned int>(value) >= 0x26) {
        printf("assert %s failed(%d) %s\n", "eTrophyID >= 0 && eTrophyID < E_TROPHY_ID_COUNT", 0x213, "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Game/Progress/TrophyManager.cpp");
    }
    return m_unk_0[value];
}

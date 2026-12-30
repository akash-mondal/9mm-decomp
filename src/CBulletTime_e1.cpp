// Game/Gameplay/BulletTime.cpp
#include "game/CBulletTime.h"
#include "game/CMemoryStream.h"

#include <stdio.h>

CBulletTime::CBulletTime()
    : m_unk_0(0)
    , m_unk_4(0)
    , m_flashCharacter("glow_slow", false)
{
    m_maximumCharge = 0x251c;
    m_currentCharge = 0x251c;
    m_unk_38 = 0x251c;
    m_unk_3C = 0x1db;
    m_timeDelta = 0;
    m_playTime = 0;
    m_timeFactor = 1.0f;
    m_unk_4C = 0.5f;
    m_unk_50 = true;
    m_unk_51 = true;
    m_unk_54 = 0.5f;
    m_unk_58 = 0.8f;

    if (Singleton != 0)
        printf("assert %s failed(%d) %s\n", "0 == Singleton", 0x8b,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Game/Gameplay/BulletTime.cpp");
    Singleton = this;
}

CBulletTime::~CBulletTime()
{
    if (Singleton == 0)
        printf("assert %s failed(%d) %s\n", "Singleton", 0x92,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Game/Gameplay/BulletTime.cpp");
    Singleton = 0;
}

float CBulletTime::GetTimeFactor()
{
    return m_timeFactor;
}

int CBulletTime::GetMaximumCharge()
{
    return m_maximumCharge;
}

int CBulletTime::GetCurrentCharge()
{
    return m_currentCharge;
}

int CBulletTime::GetTimeDelta()
{
    return m_timeDelta;
}

int CBulletTime::GetPlayTime()
{
    return m_playTime;
}

bool CBulletTime::IsActive()
{
    return m_unk_51 && m_unk_0 >= 1 && m_unk_0 <= 2;
}

void CBulletTime::AddCharge(int amount)
{
    m_unk_38 += amount;
    if (m_unk_38 > m_maximumCharge)
        m_unk_38 = m_maximumCharge;
    else if (m_unk_38 < 0)
        m_unk_38 = 0;
}

void CBulletTime::Reset()
{
    m_unk_0 = 0;
    m_unk_4 = 0;
    m_unk_38 = 0x251c;
    m_currentCharge = 0x251c;
    m_flashCharacter.GotoFrame(0, false);
    m_flashCharacter.SetVisible(false);
}

void CBulletTime::SaveLoad(CMemoryStream *stream)
{
    stream->Read(m_unk_4C);
    stream->Read(m_playTime);
    stream->Read(m_currentCharge);
    stream->Read(m_unk_38);
    m_timeFactor = 1.0f;
    m_unk_0 = 0;
}

void CBulletTime::SaveSave(CMemoryStream *stream)
{
    stream->Write(m_unk_4C);
    stream->Write(m_playTime);
    stream->Write(m_currentCharge);
    stream->Write(m_unk_38);
}

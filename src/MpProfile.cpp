#define SOURCE_ROOT "/Developer/Gameloft/9mm/trunk/prj/MacOsx/"
#include "game/MpProfile.h"

MpProfile *MpProfile::Singleton;

extern "C" void *XP_API_MEMSET(void *, int, unsigned int);

MpProfile::MpProfile()
{
    m_unk_1C = 0;
    m_unk_20 = 0;
    m_unk_24 = 0;
    m_unk_28 = 0;
    m_unk_2C = 0;
    m_unk_30 = 0;
    m_unk_34 = 0;
    m_unk_38 = 0;

    if (Singleton)
        printf("assert %s failed(%d) %s\n", "0 == Singleton", 40,
               SOURCE_ROOT "../../src/MultiplayerManager/MpProfile.cpp");
    Singleton = this;

    XP_API_MEMSET(this, 0, 0x14);
    XP_API_MEMSET(&m_unk_14, 0, 8);
}

bool MpProfile::SyncProfile(bool a1, int &a2, int &a3, int &a4, int &a5,
                            int &a6, int &a7, int &a8)
{
    bool changed = false;
    if (a1)
    {
        if (m_unk_20 > a2)
        {
            a2 = m_unk_20;
            changed = true;
        }
        if (m_unk_2C > a3)
        {
            a3 = m_unk_2C;
            changed = true;
        }
        if (m_unk_24 > a4)
        {
            a4 = m_unk_24;
            changed = true;
        }
        if (m_unk_28 > a5)
        {
            a5 = m_unk_28;
            changed = true;
        }
        if (m_unk_30 > a6)
        {
            a6 = m_unk_30;
            changed = true;
        }
        if (m_unk_38 > a7)
        {
            a7 = m_unk_38;
            changed = true;
        }
        if (m_unk_34 > a8)
        {
            a8 = m_unk_34;
            changed = true;
        }
    }
    else
    {
        m_unk_20 = a2;
        m_unk_2C = a3;
        m_unk_24 = a4;
        m_unk_28 = a5;
        m_unk_30 = a6;
        m_unk_38 = a7;
        m_unk_34 = a8;
        SaveProfile(false);
    }
    return changed;
}

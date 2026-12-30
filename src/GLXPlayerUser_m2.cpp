#include "game/GLXPlayerHttp.h"
#include "game/GLXPlayerUser.h"
#include "game/channel.h"

extern "C" void XP_API_MEMSET(void *p, int val, unsigned int size);

GLXPlayerUser::~GLXPlayerUser()
{
    clearUserGameList();
    clearUserState();
    clearUserInformation();
    clearAvatarList();

    if (m_unk_48)
    {
        delete[] reinterpret_cast<char *>(m_unk_48);
        m_unk_48 = 0;
    }
    if (m_unk_BC)
    {
        delete[] reinterpret_cast<char *>(m_unk_BC);
        m_unk_BC = 0;
    }
    if (m_unk_C0)
    {
        delete[] reinterpret_cast<char *>(m_unk_C0);
        m_unk_C0 = 0;
    }
    if (m_unk_C4)
    {
        delete[] reinterpret_cast<char *>(m_unk_C4);
        m_unk_C4 = 0;
    }
    if (m_unk_3C)
    {
        operator delete(reinterpret_cast<void *>(m_unk_3C));
        m_unk_3C = 0;
    }
    if (m_unk_C8)
    {
        delete[] reinterpret_cast<char *>(m_unk_C8);
        m_unk_C8 = 0;
    }
    if (m_unk_CC)
    {
        delete[] reinterpret_cast<char *>(m_unk_CC);
        m_unk_CC = 0;
    }
    if (m_unk_F0)
    {
        operator delete(reinterpret_cast<void *>(m_unk_F0));
        m_unk_F0 = 0;
    }
    if (m_unk_A4)
    {
        operator delete(m_unk_A4);
        m_unk_A4 = 0;
    }
    if (m_unk_A8)
    {
        operator delete(m_unk_A8);
        m_unk_A8 = 0;
    }
    if (m_unk_AC)
    {
        operator delete(m_unk_AC);
        m_unk_AC = 0;
    }
    if (m_unk_B0)
    {
        operator delete(m_unk_B0);
        m_unk_B0 = 0;
    }
    if (m_userAvatarData)
    {
        operator delete(reinterpret_cast<void *>(m_userAvatarData));
        m_userAvatarData = 0;
    }
    if (m_unk_B8)
    {
        operator delete(m_unk_B8);
        m_unk_B8 = 0;
    }
    if (m_unk_114)
    {
        delete[] reinterpret_cast<char *>(m_unk_114);
        m_unk_114 = 0;
    }
    if (m_unk_118)
    {
        operator delete(reinterpret_cast<void *>(m_unk_118));
        m_unk_118 = 0;
    }
    if (m_unk_11C)
    {
        operator delete(reinterpret_cast<void *>(m_unk_11C));
        m_unk_11C = 0;
    }
}

GLXPlayerUser::GLXPlayerUser()
{
    LoadConfig();
    m_glxPlayerHttp = new GLXPlayerHttp(m_unk_10, m_unk_18, m_unk_14);

    m_unk_3C = 0;
    m_unk_40 = 0;
    m_unk_44 = 0;
    m_unk_48 = 0;
    m_unk_4C = 0;
    m_unk_54 = 0;
    m_unk_58 = 0;
    m_unk_5C = 0;
    m_unk_64 = 0;
    m_unk_68 = 0;
    m_unk_6C = 0;
    m_unk_50 = false;
    m_unk_60 = false;
    m_unk_70 = 0;
    m_unk_74 = 0;
    m_unk_78 = 0;
    m_numberUserGameList = 0;
    m_unk_8C = 0.0;
    m_unk_94 = 0;
    m_unk_98 = 0;
    m_unk_80 = -1;
    m_unk_84 = -1;
    m_unk_88 = 0;
    m_unk_A0 = -1;
    m_unk_A4 = 0;
    m_unk_A8 = 0;
    m_unk_AC = 0;
    m_unk_B0 = 0;
    m_userAvatarData = 0;
    m_unk_B8 = 0;
    m_unk_BC = 0;
    m_unk_C0 = 0;
    m_unk_C4 = 0;
    m_unk_C8 = 0;
    m_unk_CC = 0;
    m_unk_F0 = 0;
    XP_API_MEMSET(&pad_D4[4], 0, 8);
    m_unk_E0 = 0;
    m_unk_104 = 0;
    m_unk_108 = 0;
    m_unk_10C = 0;
    m_unk_114 = 0;
    m_unk_118 = 0;
    m_unk_11C = 0;
    m_unk_D0 = -1;
}

#include "game/GLXPlayerHttp.h"
#include "game/GLXPlayerMessage.h"

extern "C" {
void getValue(char *, char *, int, char);
void XP_API_MEMSET(void *, int, unsigned int);
char *XP_API_STRNEW(const char *);
int XP_API_ATOI(const char *);
}

inline __attribute__((noinline, used)) bool GLXPlayerMessage::OnUpdateSuccess(int updateCode)
{
    switch (updateCode)
    {
    case 0x4A:
        processMsgCount(m_unk_24);
        break;
    case 0x4B:
        processMsgHeaderList(m_unk_24);
        break;
    case 0x4C:
    case 0x5D:
        if (m_unk_68)
        {
            delete m_unk_68;
            m_unk_68 = 0;
        }
        m_unk_68 = XP_API_STRNEW(m_unk_24);
        break;
    case 0x5B:
    {
        char *value = new char[0x10];
        XP_API_MEMSET(value, 0, 0x10);
        getValue(m_unk_24, value, 0, '|');
        m_unk_B4 = XP_API_ATOI(value);
        delete value;
        break;
    }
    case 0x5C:
        processMySentMsgHeaderList(m_unk_24);
        break;
    }
    return GLXPlayerWebComponent::OnUpdateSuccess(updateCode);
}

inline __attribute__((noinline, used)) GLXPlayerMessage::~GLXPlayerMessage()
{
    clearMessageList();
    if (m_unk_68)
    {
        delete m_unk_68;
        m_unk_68 = 0;
    }
}

GLXPlayerMessage::GLXPlayerMessage()
{
    LoadConfig();
    m_glxPlayerHttp = new GLXPlayerHttp(m_unk_10, m_unk_18, m_unk_14);
    m_unk_3C = 0;
    m_unk_5C = 0;
    m_unk_40 = 0;
    m_unk_44 = 0;
    m_unk_48 = 0;
    m_unk_4C = 0;
    m_unk_50 = 0;
    m_unk_54 = 0;
    m_unk_58 = 0;
    m_unk_68 = 0;
    m_unk_60 = 0;
    m_unk_64 = -1;
    m_unk_B4 = 0;
    m_unk_6C = 0;
    m_unk_70 = 0;
    m_unk_74 = 0;
    for (int index = 0; index < 60; ++index)
        pad_78[index] = 0;
}

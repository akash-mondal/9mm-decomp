#include "glitch/video/ITexture.h"

namespace glitch {

inline void intrusive_ptr_add_ref(IReferenceCounted *object) { ++object->m_refCounter; }

inline void intrusive_ptr_release(IReferenceCounted *object) { object->drop(); }

}

#include "game/XPlayerLeaderBoard.h"
#include "game/GLXPlayerHttp.h"
extern "C" {
void getValue(char *, char *, int, char);
int XP_API_STRLEN(const char *);
int XP_API_ATOI(const char *);
void XP_API_STRCPY(char *, const char *);
}

int XPlayerLeaderBoard::processRankingAround(char *response)
{
    int fields = 1;
    for (int index = 0; index < XP_API_STRLEN(response); ++index)
        fields += response[index] == '|';
    int count = fields / 7;
    m_unk_40 = count;
    if (count > 0) {
        m_unk_44 = new char *[m_unk_40];
        for (int index = 0; index < m_unk_40; ++index)
            m_unk_44[index] = 0;
        m_unk_48 = new char *[m_unk_40];
        for (int index = 0; index < m_unk_40; ++index)
            m_unk_48[index] = 0;
        m_unk_4C = new int[m_unk_40];
        m_unk_5C = new int[m_unk_40];
        m_unk_50 = new int[m_unk_40];
        m_unk_54List = new int[m_unk_40];
        m_unk_58 = new int[m_unk_40];
        m_unk_60 = new boost::intrusive_ptr<glitch::video::ITexture>[m_unk_40];
        for (int index = 0; index < m_unk_40; ++index)
            m_unk_60[index].reset();
        char token[64];
        int firstField = 0;
        for (int index = 0; index < m_unk_40; ++index, firstField += 7) {
            getValue(response, token, firstField, '|');
            m_unk_4C[index] = XP_API_ATOI(token);
            getValue(response, token, firstField + 1, '|');
            m_unk_44[index] = new char[XP_API_STRLEN(token) + 1];
            XP_API_STRCPY(m_unk_44[index], token);
            getValue(response, token, firstField + 2, '|');
            m_unk_48[index] = new char[XP_API_STRLEN(token) + 1];
            XP_API_STRCPY(m_unk_48[index], token);
            getValue(response, token, firstField + 3, '|');
            m_unk_5C[index] = XP_API_ATOI(token);
            getValue(response, token, firstField + 4, '|');
            m_unk_50[index] = XP_API_ATOI(token);
            getValue(response, token, firstField + 5, '|');
            m_unk_54List[index] = XP_API_ATOI(token);
            getValue(response, token, firstField + 6, '|');
            m_unk_58[index] = XP_API_ATOI(token);
        }
    }
    return 0;
}

XPlayerLeaderBoard::XPlayerLeaderBoard() : GLXPlayerWebComponent()
{
    GLXPlayerWebComponent::LoadConfig();
    m_glxPlayerHttp = new GLXPlayerHttp(m_unk_10, m_unk_18, m_unk_14);
    m_unk_44 = 0;
    m_unk_48 = 0;
    m_unk_4C = 0;
    m_unk_50 = 0;
    m_unk_54List = 0;
    m_unk_58 = 0;
    m_unk_5C = 0;
    m_unk_40 = -666666;
    m_unk_54[4] = -666666;
    m_unk_54[5] = -666666;
    m_unk_54[6] = -666666;
    m_unk_54[7] = -666666;
    m_unk_54[8] = -666666;
    m_unk_54[9] = -666666;
    m_unk_54[10] = -666666;
    m_unk_54[11] = -666666;
    m_unk_54[12] = -666666;
    m_unk_54[13] = -666666;
    m_unk_54[14] = -666666;
    m_unk_98[9] = -666666;
    m_unk_54[15] = -666666;
    m_unk_98[10] = -666666;
    m_unk_54[16] = -666666;
    m_unk_98[11] = -666666;
    for (int index = 0; index < 9; ++index)
        m_unk_98[index] = -666666;
    m_unk_C8 = 0;
    m_unk_CC.reset();
    m_unk_60 = 0;
}

void XPlayerLeaderBoard::clearLeaderboard()
{
    if (m_unk_44) {
        for (int index = 0; index < m_unk_40; ++index) {
            if (m_unk_44[index]) {
                delete[] m_unk_44[index];
                m_unk_44[index] = 0;
            }
        }
        delete[] m_unk_44;
        m_unk_44 = 0;
    }
    m_unk_44 = 0;
    if (m_unk_48) {
        for (int index = 0; index < m_unk_40; ++index) {
            if (m_unk_48[index]) {
                delete[] m_unk_48[index];
                m_unk_48[index] = 0;
            }
        }
        delete[] m_unk_48;
        m_unk_48 = 0;
    }
    m_unk_48 = 0;
    if (m_unk_4C) {
        delete m_unk_4C;
        m_unk_4C = 0;
    }
    m_unk_4C = 0;
    if (m_unk_50) {
        delete m_unk_50;
        m_unk_50 = 0;
    }
    m_unk_50 = 0;
    if (m_unk_54List) {
        delete m_unk_54List;
        m_unk_54List = 0;
    }
    m_unk_54List = 0;
    if (m_unk_58) {
        delete m_unk_58;
        m_unk_58 = 0;
    }
    m_unk_58 = 0;
    if (m_unk_5C) {
        delete m_unk_5C;
        m_unk_5C = 0;
    }
    m_unk_5C = 0;
    if (m_unk_C8) {
        delete m_unk_C8;
        m_unk_C8 = 0;
    }
    DeleteAvatars();
    if (m_unk_60) {
        delete[] m_unk_60;
        m_unk_60 = 0;
    }
    m_unk_40 = -666666;
}

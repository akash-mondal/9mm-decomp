#include "game/CStrings.h"

int CStrings::GetStringIdFromName(const char *name)
{
    std::string key(name);
    int result = -1;
    std::map<std::string, int>::const_iterator it = m_unk_10.find(key);
    if (it != m_unk_10.end())
        result = it->second;
    return result;
}

void CStrings::FreeMemory()
{
    if (m_unk_0) {
        delete[] m_unk_0;
        m_unk_0 = 0;
    }
    if (m_unk_4) {
        delete[] m_unk_4;
        m_unk_4 = 0;
    }
    if (m_unk_8) {
        delete[] m_unk_8;
        m_unk_8 = 0;
    }
    if (m_unk_C) {
        delete[] m_unk_C;
        m_unk_C = 0;
    }
    m_unk_10.clear();
}

CStrings::CStrings()
{
    m_unk_0 = 0;
    m_unk_4 = 0;
    m_unk_8 = 0;
    m_unk_C = 0;
}

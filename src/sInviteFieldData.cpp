#include "game/sInviteFieldData.h"

sInviteFieldData::sInviteFieldData()
{
}

sInviteFieldData::sInviteFieldData(const sInviteFieldData &other)
    : m_unk_0(other.m_unk_0),
      m_unk_4(other.m_unk_4),
      m_unk_8(other.m_unk_8),
      m_unk_C(other.m_unk_C),
      m_unk_10(other.m_unk_10)
{
}

sInviteFieldData::~sInviteFieldData()
{
}

sInviteFieldData &sInviteFieldData::operator=(const sInviteFieldData &other)
{
    m_unk_0 = other.m_unk_0;
    m_unk_4 = other.m_unk_4;
    m_unk_8 = other.m_unk_8;
    m_unk_C = other.m_unk_C;
    m_unk_10 = other.m_unk_10;
    return *this;
}

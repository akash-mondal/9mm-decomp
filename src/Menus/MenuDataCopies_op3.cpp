// Memberwise copies. The original compiler wrote them itself, for the vectors of these types.
#include "game/SSkillData.h"
#include "game/SWeaponSelectData.h"
#include "game/sInviteFieldData.h"

sInviteFieldData::sInviteFieldData(const sInviteFieldData &other)
    : m_unk_0(other.m_unk_0), m_unk_4(other.m_unk_4), m_unk_8(other.m_unk_8), m_unk_C(other.m_unk_C), m_unk_10(other.m_unk_10)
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

SWeaponSelectData::SWeaponSelectData(const SWeaponSelectData &other)
    : m_unk_0(other.m_unk_0), m_unk_4(other.m_unk_4), m_unk_8(other.m_unk_8), m_unk_C(other.m_unk_C), m_unk_10(other.m_unk_10), m_unk_14(other.m_unk_14), m_unk_18(other.m_unk_18), m_unk_1C(other.m_unk_1C), m_unk_20(other.m_unk_20), m_unk_24(other.m_unk_24)
{
}

SWeaponSelectData &SWeaponSelectData::operator=(const SWeaponSelectData &other)
{
    m_unk_0 = other.m_unk_0;
    m_unk_4 = other.m_unk_4;
    m_unk_8 = other.m_unk_8;
    m_unk_C = other.m_unk_C;
    m_unk_10 = other.m_unk_10;
    m_unk_14 = other.m_unk_14;
    m_unk_18 = other.m_unk_18;
    m_unk_1C = other.m_unk_1C;
    m_unk_20 = other.m_unk_20;
    m_unk_24 = other.m_unk_24;
    return *this;
}

SSkillData &SSkillData::operator=(const SSkillData &other)
{
    m_unk_0 = other.m_unk_0;
    m_unk_4 = other.m_unk_4;
    m_unk_8 = other.m_unk_8;
    m_unk_C = other.m_unk_C;
    m_unk_10 = other.m_unk_10;
    m_unk_14 = other.m_unk_14;
    m_unk_18 = other.m_unk_18;
    return *this;
}

#include "game/SSkillData.h"

SSkillData::SSkillData() {
}

SSkillData::SSkillData(const SSkillData &other)
    : m_unk_0(other.m_unk_0), m_unk_4(other.m_unk_4),
      m_unk_8(other.m_unk_8), m_unk_C(other.m_unk_C),
      m_unk_10(other.m_unk_10), m_unk_14(other.m_unk_14),
      m_unk_18(other.m_unk_18) {
}

SSkillData::~SSkillData() {
}

SSkillData &SSkillData::operator=(const SSkillData &other) {
    m_unk_0.assign(other.m_unk_0);
    m_unk_4.assign(other.m_unk_4);
    m_unk_8 = other.m_unk_8;
    m_unk_C = other.m_unk_C;
    m_unk_10 = other.m_unk_10;
    m_unk_14 = other.m_unk_14;
    m_unk_18 = other.m_unk_18;
    return *this;
}

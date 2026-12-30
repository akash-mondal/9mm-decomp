// Memberwise copies. The original compiler wrote them itself, for the vectors of these types.
#include "vox/EventXMLDef.h"
#include "vox/GroupXMLDef.h"

vox::EventXMLDef &vox::EventXMLDef::operator=(const EventXMLDef &other)
{
    m_unk_0 = other.m_unk_0;
    m_unk_4 = other.m_unk_4;
    m_unk_8 = other.m_unk_8;
    m_unk_10 = other.m_unk_10;
    m_unk_1C = other.m_unk_1C;
    m_unk_1E = other.m_unk_1E;
    m_unk_20 = other.m_unk_20;
    m_unk_22 = other.m_unk_22;
    m_unk_24 = other.m_unk_24;
    m_unk_28 = other.m_unk_28;
    return *this;
}

vox::GroupXMLDef &vox::GroupXMLDef::operator=(const GroupXMLDef &other)
{
    m_unk_0 = other.m_unk_0;
    m_unk_4 = other.m_unk_4;
    m_unk_8 = other.m_unk_8;
    m_unk_C = other.m_unk_C;
    return *this;
}

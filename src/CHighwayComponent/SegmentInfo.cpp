#include "game/CHighwayComponent.h"

CHighwayComponent::SegmentInfo::SegmentInfo()
    : m_unk_0(),
      m_unk_4(),
      m_unk_10(),
      m_unk_1C(),
      m_unk_28()
{
}

CHighwayComponent::SegmentInfo::~SegmentInfo()
{
}

CHighwayComponent::SegmentInfo::SegmentInfo(const SegmentInfo& other)
    : m_unk_0(other.m_unk_0),
      m_unk_4(other.m_unk_4),
      m_unk_10(other.m_unk_10),
      m_unk_1C(other.m_unk_1C),
      m_unk_28(other.m_unk_28)
{
}

CHighwayComponent::SegmentInfo& CHighwayComponent::SegmentInfo::operator=(const SegmentInfo& other)
{
    m_unk_0 = other.m_unk_0;
    m_unk_4 = other.m_unk_4;
    m_unk_10 = other.m_unk_10;
    m_unk_1C = other.m_unk_1C;
    m_unk_28 = other.m_unk_28;
    return *this;
}

#include "vox/SegmentGroup.h"
#include "functions.h"
#include "globals.h"

vox::SegmentGroup::~SegmentGroup()
{
}

void vox::SegmentGroup::SetState(vox::SegmentGroup &value)
{
    m_unk_4 = value.m_unk_4;
    m_unk_C = value.m_unk_C;
    m_unk_10 = value.m_unk_10;
    m_unk_14 = value.m_unk_14;
    m_unk_18 = value.m_unk_18;
    m_unk_1C = value.m_unk_1C;
    m_unk_20 = value.m_unk_20;
    m_unk_8 = value.m_unk_8;
}

#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "vox/GroupInfos.h"

namespace vox {
// size about 0x24 (never allocated alone)
struct SegmentGroup {
    HEADER_INLINE virtual ~SegmentGroup() HEADER_EMPTY_BODY // slot +0x00 0x1e4f4a
    virtual int GetGroupElementPosition() = 0; // slot +0x08
    virtual int PeekAtNextGroupElement(vox::GroupPeekMode) = 0; // slot +0x0C
    virtual void Reset(int) = 0; // slot +0x10
    virtual void SetState(vox::SegmentGroup &); // slot +0x14 0x1e44d2
    virtual void SetToPreviousState() = 0; // slot +0x18

    SegmentGroup(vox::GroupInfos *infos, int playEachGroupOnce)
        : m_unk_4(true)
        , m_unk_8(infos->m_unk_8)
        , m_unk_10(infos->m_unk_14)
    {
        if (playEachGroupOnce == 0)
            m_unk_C = infos->m_unk_10;
        else
            m_unk_C = 1;
        m_unk_14 = m_unk_C;
        m_unk_18 = m_unk_10;
        m_unk_1C = m_unk_C;
        m_unk_20 = m_unk_10;
    }
    SegmentGroup(vox::SegmentGroup &other)
        : m_unk_4(true)
    {
        m_unk_C = other.m_unk_C;
        m_unk_10 = other.m_unk_10;
        m_unk_14 = other.m_unk_14;
        m_unk_18 = other.m_unk_18;
        m_unk_1C = other.m_unk_1C;
        m_unk_20 = other.m_unk_20;
        m_unk_8 = other.m_unk_8;
    }

    bool m_unk_4; // +0x4
    int m_unk_8; // +0x8
    int m_unk_C; // +0xC
    int m_unk_10; // +0x10
    int m_unk_14; // +0x14
    int m_unk_18; // +0x18
    int m_unk_1C; // +0x1C
    int m_unk_20; // +0x20
};
}
SIZE_IS(vox::SegmentGroup, 0x24); // estimated
AT(vox::SegmentGroup, m_unk_4, 0x4);
AT(vox::SegmentGroup, m_unk_14, 0x14);
AT(vox::SegmentGroup, m_unk_20, 0x20);

#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace vox {
// size about 0x24 (never allocated alone)
struct SegmentGroup {
    virtual ~SegmentGroup(); // slot +0x00 0x1e4f4a
    virtual int GetGroupElementPosition() = 0; // slot +0x08
    virtual int PeekAtNextGroupElement(vox::GroupPeekMode) = 0; // slot +0x0C
    virtual void Reset(int) = 0; // slot +0x10
    virtual void SetState(vox::SegmentGroup &); // slot +0x14 0x1e44d2
    virtual void SetToPreviousState() = 0; // slot +0x18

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

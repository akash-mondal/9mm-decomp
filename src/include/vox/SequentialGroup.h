#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "vox/SegmentGroup.h"

namespace vox {
// size 0x38
struct SequentialGroup : vox::SegmentGroup {
    virtual ~SequentialGroup(); // slot +0x00 0x1e4f12
    virtual int GetGroupElementPosition(); // slot +0x08 0x1e4aec
    virtual int PeekAtNextGroupElement(vox::GroupPeekMode); // slot +0x0C 0x1e5338
    virtual void Reset(int); // slot +0x10 0x1e4616
    virtual void SetToPreviousState(); // slot +0x18 0x1e4678
    virtual void GetState(vox::SequentialGroupState *); // slot +0x1C 0x1e45e8
    virtual void SetState(vox::SequentialGroup &); // slot +0x20 0x1e53a2
    virtual void SetState(vox::SequentialGroupState *); // slot +0x24 0x1e464a

    SequentialGroup(vox::GroupInfos *infos, int playEachGroupOnce) : SegmentGroup(infos, playEachGroupOnce), m_unk_30(0), m_unk_34(0) {}
    SequentialGroup(vox::SequentialGroup &); // 0x1e4d42

    std::vector<int, vox::SAllocator<int> > m_unk_24; // +0x24
    int m_unk_30; // +0x30
    int m_unk_34; // +0x34
};
}
SIZE_IS(vox::SequentialGroup, 0x38);
AT(vox::SequentialGroup, m_unk_24, 0x24);
AT(vox::SequentialGroup, m_unk_34, 0x34);

#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "vox/SegmentGroup.h"

namespace vox {
// size 0x5C
struct RandomGroup : vox::SegmentGroup {
    virtual ~RandomGroup(); // slot +0x00 0x1e5996
    virtual int GetGroupElementPosition(); // slot +0x08 0x1e56f0
    virtual int PeekAtNextGroupElement(vox::GroupPeekMode); // slot +0x0C 0x1e531c
    virtual void Reset(int); // slot +0x10 0x1e565a
    virtual void SetToPreviousState(); // slot +0x18 0x1e5806
    virtual void GetState(vox::RandomGroupState *); // slot +0x1C 0x1e459c
    virtual void SetState(vox::RandomGroup &); // slot +0x20 0x1e53ea
    virtual void SetState(vox::RandomGroupState *); // slot +0x24 0x1e58a6

    RandomGroup(vox::GroupInfos *, int); // 0x1e450e
    RandomGroup(vox::RandomGroup &); // 0x1e4fa6
    void AddElement(vox::RandomGroupElement *); // 0x1e4dcc
    int GetActiveElementIndex(); // 0x1e4f58

    std::vector<vox::RandomGroupElement *, vox::SAllocator<vox::RandomGroupElement *> > m_unk_24; // +0x24
    std::list<vox::RandomGroupElement *, vox::SAllocator<vox::RandomGroupElement *> > m_unk_30; // +0x30
    int m_unk_38; // +0x38
    int m_unk_3C; // +0x3C
    int m_unk_40; // +0x40
    int m_unk_44; // +0x44
    int m_unk_48; // +0x48
    int m_unk_4C; // +0x4C
    int m_unk_50; // +0x50
    int m_unk_54; // +0x54
    int m_unk_58; // +0x58
};
}
SIZE_IS(vox::RandomGroup, 0x5C);
AT(vox::RandomGroup, m_unk_24, 0x24);
AT(vox::RandomGroup, m_unk_44, 0x44);
AT(vox::RandomGroup, m_unk_58, 0x58);

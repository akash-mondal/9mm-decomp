#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "vox/Handlable.h"

namespace vox {
// orders the objects by their id
struct HandleIdCompStruct {
    bool operator()(long long a, long long b) const { return a < b; }
};
// size about 0x18 (never allocated alone)
struct HandlableContainer {
    ~HandlableContainer() throw(); // 0x1d4b18
    int Find(long long); // 0x1ced3e
    vox::EmitterObj *Detach(long long); // 0x1d22a2
    void Merge(vox::HandlableContainer *); // 0x1d48e4
    void Clear(); // 0x1d4ab2

    std::map<long long, vox::Handlable *, vox::HandleIdCompStruct, vox::SAllocator<std::pair<long long, vox::Handlable *>, (vox::VoxMemHint)0> > m_unk_0; // +0x0
};
}
SIZE_IS(vox::HandlableContainer, 0x18); // estimated

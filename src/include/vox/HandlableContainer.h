#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "vox/Handlable.h"

namespace vox {
// orders the objects by their id
struct HandleIdCompStruct {
    bool operator()(const long long &a, const long long &b) const { return a < b; }
};
// size about 0x18 (never allocated alone)
struct HandlableContainer {
    HandlableContainer() : m_nextId(1) {}
    ~HandlableContainer() throw(); // 0x1d4b18
    vox::Handlable *Find(long long); // 0x1ced3e
    vox::Handlable *Detach(long long); // 0x1d22a2
    void Merge(vox::HandlableContainer *); // 0x1d48e4
    void Clear(); // 0x1d4ab2
    void Attach(vox::Handlable *object)
    {
        if (object) {
            m_objects[object->GetId()] = object;
        }
    }

    std::map<long long, vox::Handlable *, vox::HandleIdCompStruct, vox::SAllocator<std::pair<long long, vox::Handlable *>, (vox::VoxMemHint)0> > m_objects; // +0x0
    long long m_nextId; // +0x18
};
}
SIZE_IS(vox::HandlableContainer, 0x20);

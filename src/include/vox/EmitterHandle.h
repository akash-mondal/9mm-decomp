#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "vox/Handle.h"

namespace vox {
// size about 0x20 (never allocated alone)
struct EmitterHandle : vox::Handle {
    virtual ~EmitterHandle(); // slot +0x00 0x1d1630

    EmitterHandle() : m_voxEngineInternal(0), m_handlable(0) {}
    EmitterHandle(long long, vox::VoxEngineInternal **, vox::Handlable *, unsigned int, unsigned int); // 0x1d1476
    EmitterHandle(const vox::EmitterHandle &); // 0x1d14e2
    vox::EmitterHandle &operator=(const vox::EmitterHandle &); // 0x1d1586

    vox::VoxEngineInternal **m_voxEngineInternal; // +0x18
    vox::Handlable *m_handlable; // +0x1C
};
}
SIZE_IS(vox::EmitterHandle, 0x20); // estimated
AT(vox::EmitterHandle, m_voxEngineInternal, 0x18);
AT(vox::EmitterHandle, m_handlable, 0x1C);

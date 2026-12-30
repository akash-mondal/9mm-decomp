#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "vox/Handle.h"

namespace vox {
// size about 0x20 (never allocated alone)
struct DataHandle : vox::Handle {
    virtual ~DataHandle(); // slot +0x00 0x1d3620

    DataHandle() : m_voxEngineInternal(0), m_handlable(0) {}
    DataHandle(long long, vox::VoxEngineInternal **, vox::Handlable *, unsigned int, unsigned int); // 0x1d1910
    DataHandle(const vox::DataHandle &); // 0x1d197c
    vox::DataHandle &operator=(const vox::DataHandle &); // 0x1d3576

    vox::VoxEngineInternal **m_voxEngineInternal; // +0x18
    vox::Handlable *m_handlable; // +0x1C
};
}
SIZE_IS(vox::DataHandle, 0x20); // estimated
AT(vox::DataHandle, m_voxEngineInternal, 0x18);
AT(vox::DataHandle, m_handlable, 0x1C);

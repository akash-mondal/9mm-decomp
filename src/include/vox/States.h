#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace vox {
struct States {
    States() : m_count(0), m_playlists(0) {}

    int m_count; // +0x0
    int *m_playlists; // +0x4
};
}
SIZE_IS(vox::States, 0x8);

#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace vox {
struct AudioSegment {
    int m_offset; // +0x0
    unsigned int m_size; // +0x4
    unsigned int m_sampleCount; // +0x8
    int m_unk_C; // +0xC
    int m_unk_10; // +0x10
    int m_unk_14; // +0x14
};
struct AudioSegments {
    AudioSegments() : m_count(0), m_segments(0) {}

    int m_count; // +0x0
    vox::AudioSegment *m_segments; // +0x4
};
}
SIZE_IS(vox::AudioSegment, 0x18);
SIZE_IS(vox::AudioSegments, 0x8);

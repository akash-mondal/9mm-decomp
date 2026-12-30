#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace scene {
// size about 0x14 (never allocated alone)
struct SDefaultSegmentCompileCallback {
    HEADER_INLINE virtual ~SDefaultSegmentCompileCallback(); // slot +0x00 0x352e14
    HEADER_INLINE virtual void operator()(glitch::scene::CBatchMesh *, void *, const glitch::scene::SCompileInfo &); // slot +0x08 0x3546b4

    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
    int m_unk_C; // +0xC
    int m_unk_10; // +0x10
};
}}
SIZE_IS(glitch::scene::SDefaultSegmentCompileCallback, 0x14); // estimated
AT(glitch::scene::SDefaultSegmentCompileCallback, m_unk_4, 0x4);
AT(glitch::scene::SDefaultSegmentCompileCallback, m_unk_10, 0x10);

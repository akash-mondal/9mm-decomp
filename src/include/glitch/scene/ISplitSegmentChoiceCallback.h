#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace scene {
// size about 0x4 (never allocated alone)
struct ISplitSegmentChoiceCallback {
    virtual ~ISplitSegmentChoiceCallback() {} // slot +0x00
    virtual bool operator()(glitch::scene::CBatchMesh *, void *, const glitch::scene::SCompileInfo &) = 0; // slot +0x08
};
}}
SIZE_IS(glitch::scene::ISplitSegmentChoiceCallback, 0x4); // estimated

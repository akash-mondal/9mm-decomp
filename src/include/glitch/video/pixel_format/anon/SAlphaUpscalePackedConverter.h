#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace video { namespace pixel_format { namespace {
// size not seen, from glitch::video::pixel_format::SAlphaUpscalePackedConverter<glitch::video::pixel_format::SPackedConverter<(glitch::video::pixel_format::E_PACKED_CONVERT
template<typename T0, typename T1> struct SAlphaUpscalePackedConverter {
    int operator()(unsigned int) const; // 0x3b2b8c
};
}}}}

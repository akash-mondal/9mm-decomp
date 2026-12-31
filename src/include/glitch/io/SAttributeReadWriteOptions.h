#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace io {
// size about 0x4 (never allocated alone)
struct SAttributeReadWriteOptions {

    int m_unk_0; // +0x0
};
}}
SIZE_IS(glitch::io::SAttributeReadWriteOptions, 0x4); // estimated
AT(glitch::io::SAttributeReadWriteOptions, m_unk_0, 0x0);

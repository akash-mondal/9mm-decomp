#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace io {
// size about 0x8 (never allocated alone)
struct IXMLWriter {

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
};
}}
SIZE_IS(glitch::io::IXMLWriter, 0x8); // estimated
AT(glitch::io::IXMLWriter, m_unk_0, 0x0);
AT(glitch::io::IXMLWriter, m_unk_4, 0x4);

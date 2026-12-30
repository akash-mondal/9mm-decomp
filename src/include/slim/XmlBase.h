#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace slim {
// size 0x8
struct XmlBase {
    HEADER_INLINE XmlBase() throw(); // 0x1fdcae
    HEADER_INLINE ~XmlBase(); // 0x1fddd2

    std::string m_unk_0; // +0x0
    std::string m_unk_4; // +0x4
};
}
SIZE_IS(slim::XmlBase, 0x8);
AT(slim::XmlBase, m_unk_0, 0x0);
AT(slim::XmlBase, m_unk_4, 0x4);

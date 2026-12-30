#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size about 0x4 (never allocated alone)
struct TiXmlVisitor {

    int m_unk_0; // +0x0
};
SIZE_IS(TiXmlVisitor, 0x4); // estimated
AT(TiXmlVisitor, m_unk_0, 0x0);

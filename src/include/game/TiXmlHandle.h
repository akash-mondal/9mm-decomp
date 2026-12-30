#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size about 0x4 (never allocated alone)
struct TiXmlHandle {
    TiXmlHandle(TiXmlNode *node) : m_unk_0(node) {}
    TiXmlHandle(const TiXmlHandle &ref) : m_unk_0(ref.m_unk_0) {}
    HEADER_INLINE TiXmlElement *ToElement() const; // 0x1da9d0
    TiXmlHandle FirstChild(const char *) const; // 0x219db0

    TiXmlNode *m_unk_0; // +0x0
};
SIZE_IS(TiXmlHandle, 0x4); // estimated
AT(TiXmlHandle, m_unk_0, 0x0);

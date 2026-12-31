#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "glitch/core/SSharedString.h"
#include "glitch/core/detail/SSharedStringHeapEntry.h"
#include "vox/SAllocator.h"

namespace glitch { namespace video {
// size about 0x8 (never allocated alone)
struct SShaderVertexAttributeDef {
    SShaderVertexAttributeDef(const char *name, unsigned short type, unsigned short index) : m_unk_0(glitch::core::detail::SSharedStringHeapEntry::SData::get(name, true)), m_type(type), m_index(index) {}
    HEADER_INLINE void serializeAttributes(glitch::io::IAttributes *) const; // 0x3933c0
    HEADER_INLINE void deserializeAttributes(glitch::io::IAttributes *); // 0x393558

    boost::intrusive_ptr<glitch::core::detail::SSharedStringHeapEntry::SData> m_unk_0; // +0x0
    unsigned short m_type; // +0x4
    unsigned short m_index; // +0x6
};
}}
SIZE_IS(glitch::video::SShaderVertexAttributeDef, 0x8); // estimated
AT(glitch::video::SShaderVertexAttributeDef, m_unk_0, 0x0);
AT(glitch::video::SShaderVertexAttributeDef, m_index, 0x6);

#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/detail/SSharedStringHeapEntry.h"

namespace glitch { namespace video {
// size about 0x1C (never allocated alone)
struct SShaderParameterDef {
    HEADER_INLINE void serializeAttributes(glitch::io::IAttributes *) const; // 0x393444
    HEADER_INLINE void deserializeAttributes(glitch::io::IAttributes *); // 0x3935c4
    HEADER_INLINE glitch::video::SShaderParameterDef &operator=(const glitch::video::SShaderParameterDef &); // 0x3a78ec

    glitch::core::detail::SSharedStringHeapEntry::SData *m_data; // +0x0
    unsigned short m_type; // +0x4
    unsigned char m_valueType; // +0x6
    bool m_subID; // +0x7
    int m_arraySize; // +0x8
    int m_index; // +0xC
    char pad_10[8]; // +0x10
    int m_unk_18; // +0x18
};
}}
SIZE_IS(glitch::video::SShaderParameterDef, 0x1C); // estimated
AT(glitch::video::SShaderParameterDef, m_data, 0x0);
AT(glitch::video::SShaderParameterDef, m_subID, 0x7);
AT(glitch::video::SShaderParameterDef, m_unk_18, 0x18);

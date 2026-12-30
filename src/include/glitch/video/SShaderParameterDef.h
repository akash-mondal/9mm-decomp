#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/detail/SSharedStringHeapEntry.h"

namespace glitch { namespace video {
// size about 0x10 (never allocated alone)
struct SShaderParameterDef {
    E_SHADER_PARAMETER_VALUE_TYPE getValueType() const { return static_cast<E_SHADER_PARAMETER_VALUE_TYPE>(m_valueType); }
    HEADER_INLINE void serializeAttributes(glitch::io::IAttributes *) const; // 0x393444
    HEADER_INLINE void deserializeAttributes(glitch::io::IAttributes *); // 0x3935c4
    HEADER_INLINE glitch::video::SShaderParameterDef &operator=(const glitch::video::SShaderParameterDef &); // 0x3a78ec

    glitch::core::detail::SSharedStringHeapEntry::SData *m_data; // +0x0
    unsigned short m_type; // +0x4
    unsigned char m_valueType; // +0x6
    bool m_subID; // +0x7
    unsigned int m_arraySize; // +0x8
    int m_index; // +0xC
};
}}
SIZE_IS(glitch::video::SShaderParameterDef, 0x10); // estimated
AT(glitch::video::SShaderParameterDef, m_data, 0x0);
AT(glitch::video::SShaderParameterDef, m_subID, 0x7);

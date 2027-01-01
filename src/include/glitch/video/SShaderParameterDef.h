#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/detail/SSharedStringHeapEntry.h"
#include "glitch/core/SSharedString.h"

namespace glitch { namespace video {
// size about 0x10 (never allocated alone)
struct SShaderParameterDef {
    SShaderParameterDef() : m_type(ESPT_255), m_valueType(ESPVT_255), m_subID(0xff), m_arraySize(0xffffffff), m_index(-1) {}
    SShaderParameterDef(const glitch::core::SSharedString &name, unsigned short type, unsigned char valueType, unsigned int arraySize, int index, unsigned char subID = 0xff)
        : m_data(name.m_data), m_type(type), m_valueType(valueType), m_subID(subID), m_arraySize(arraySize), m_index(index)
    {
    }
    SShaderParameterDef(const char *name, unsigned short type, unsigned char valueType, unsigned char subID, unsigned int arraySize, int index)
        : m_data(glitch::core::detail::SSharedStringHeapEntry::SData::get(name, true)), m_type(type), m_valueType(valueType), m_subID(subID), m_arraySize(arraySize), m_index(index)
    {
    }
    E_SHADER_PARAMETER_TYPE getType() const { return static_cast<E_SHADER_PARAMETER_TYPE>(m_type); }
    E_SHADER_PARAMETER_VALUE_TYPE getValueType() const { return static_cast<E_SHADER_PARAMETER_VALUE_TYPE>(m_valueType); }
    HEADER_INLINE void serializeAttributes(glitch::io::IAttributes *) const; // 0x393444
    HEADER_INLINE void deserializeAttributes(glitch::io::IAttributes *); // 0x3935c4
    HEADER_IMPLICIT(glitch::video::SShaderParameterDef &operator=(const glitch::video::SShaderParameterDef &);) // 0x3a78ec

    boost::intrusive_ptr<glitch::core::detail::SSharedStringHeapEntry::SData> m_data; // +0x0
    unsigned short m_type; // +0x4
    unsigned char m_valueType; // +0x6
    unsigned char m_subID; // +0x7
    unsigned int m_arraySize; // +0x8
    int m_index; // +0xC
};
}}
SIZE_IS(glitch::video::SShaderParameterDef, 0x10); // estimated
AT(glitch::video::SShaderParameterDef, m_data, 0x0);
AT(glitch::video::SShaderParameterDef, m_subID, 0x7);

#pragma once
#include "std.h"
#include "fwd.h"

namespace glitch { namespace collada {
// types of the parameters in the file; names from the string table in the binary
enum E_PARAMETER_TYPE {
    EPT_INT = 0, EPT_INT2 = 1, EPT_INT3 = 2, EPT_INT4 = 3, EPT_FLOAT = 4, EPT_FLOAT2 = 5, EPT_FLOAT3 = 6, EPT_FLOAT4 = 7,
    EPT_FLOAT2X2 = 8, EPT_FLOAT3X3 = 9, EPT_FLOAT4X4 = 10, EPT_SAMPLER2D = 11, EPT_SAMPLER3D = 12, EPT_SAMPLER_CUBE = 13, EPT_SAMPLER_RECT = 14,
    EPT_COLOR = 15, EPT_COLORF = 16, EPT_LIGHT = 17, EPT_SURFACE = 18, EPT_URL = 19, EPT_TECHNIQUE = 20
};

// a parameter that an effect declares
struct SNewParam {
    const char *m_name; // +0x0
    int m_type; // +0x4, E_PARAMETER_TYPE
    int m_shaderParameterType; // +0x8
    int m_dimensionCount; // +0xC
    const unsigned int *m_dimensions; // +0x10
    void *m_data; // +0x14
};

// a value that a material sets
struct SSetParam {
    const char *m_name; // +0x0
    const char *m_unk_4; // +0x4
    int m_type; // +0x8, E_PARAMETER_TYPE
    char pad_C[4]; // +0xC
    const unsigned int *m_dimensions; // +0x10
    void *m_data; // +0x14
};
}}
SIZE_IS(glitch::collada::SNewParam, 0x18);
SIZE_IS(glitch::collada::SSetParam, 0x18);

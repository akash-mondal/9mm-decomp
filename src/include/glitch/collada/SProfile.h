#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/collada/SPass.h"
#include "glitch/collada/SNewParam.h"
#include "glitch/video/SRenderState.h"

namespace glitch { namespace collada {
// where a parameter of a shader gets its value from
enum E_BIND_SOURCE { EBS_MATERIAL = 0, EBS_GLOBAL = 1 };

// render states of the profile without shaders of its own
struct SRenderStatesGLES {
    struct SBind {
        unsigned short m_parameterType; // +0x0
        unsigned char m_source; // +0x2, E_BIND_SOURCE
        unsigned char m_stage; // +0x3
        char pad_4[4]; // +0x4
        union {
            int m_parameterIndex; // +0x8
            const char *m_globalName;
        };
    };
    char pad_0[0x8C]; // +0x0
    glitch::video::SRenderState m_renderState; // +0x8C
    int m_bindCount; // +0xD8
    SBind *m_binds; // +0xDC
};

struct SRenderStatesProgrammable {
    struct SBind {
        const char *m_symbol; // +0x0
        unsigned char m_source; // +0x4, E_BIND_SOURCE
        unsigned char m_stage; // +0x5
        union {
            int m_parameterIndex; // +0x8
            const char *m_globalName;
        };
    };
    char pad_0[4]; // +0x0
    const char *m_vertexShader; // +0x4
    char pad_8[4]; // +0x8
    const char *m_vertexOptions; // +0xC
    const char *m_fragmentShader; // +0x10
    char pad_14[4]; // +0x14
    const char *m_fragmentOptions; // +0x18
    glitch::video::SRenderState m_renderState; // +0x1C
    char pad_68[4]; // +0x68
    int m_bindCount; // +0x6C
    SBind *m_binds; // +0x70
};

template<typename T0> struct STechnique {
    const char *m_name; // +0x0
    int m_passCount; // +0x4
    glitch::collada::SPass<T0> *m_passes; // +0x8
};

// one way to draw an effect
template<typename T0> struct SProfile {
    const SNewParam &getParameter(int i) const { return m_parameters[i]; }

    int m_techniqueCount; // +0x0
    glitch::collada::STechnique<T0> *m_techniques; // +0x4
    int m_parameterCount; // +0x8
    glitch::collada::SNewParam *m_parameters; // +0xC
};
}}
SIZE_IS(glitch::collada::SPass<glitch::collada::SRenderStatesGLES>, 0xE0);
SIZE_IS(glitch::collada::SPass<glitch::collada::SRenderStatesProgrammable>, 0x74);

#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/video/IShader.h"
#include "glitch/collada/SEffect.h"

namespace glitch { namespace collada {
// size not seen
struct SProfileGLES2Traits {
    typedef glitch::collada::SRenderStatesProgrammable SRenderStates;

    static const glitch::collada::SProfile<SRenderStates> &getProfile(const glitch::collada::SEffect &effect) { return effect.m_profileGLES2; }
    HEADER_INLINE static boost::intrusive_ptr<glitch::video::IShader> createShader(glitch::video::IShaderManager *, glitch::collada::SPass<SRenderStates> &); // 0x2d4f21
    static unsigned short getParameterID(const glitch::video::IShader &shader, const SRenderStates::SBind &bind)
    {
        return shader.getParameterID(bind.m_symbol, static_cast<glitch::video::E_SHADER_STAGE>(bind.m_stage), 0);
    }
    static const char *getSymbol(const SRenderStates::SBind &bind) { return bind.m_symbol; }
};
}}

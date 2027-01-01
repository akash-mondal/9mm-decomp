#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/video/IShader.h"
#include "glitch/collada/SEffect.h"

namespace glitch { namespace video {
const char *const *getStringsInternal(glitch::video::E_SHADER_PARAMETER_TYPE *); // 0x38bf34
}}
namespace glitch { namespace collada {
// size not seen
struct SProfileNullTraits {
    typedef glitch::collada::SRenderStatesGLES SRenderStates;

    static const glitch::collada::SProfile<SRenderStates> &getProfile(const glitch::collada::SEffect &effect) { return effect.m_profileGLES; }
    HEADER_INLINE static boost::intrusive_ptr<glitch::video::IShader> createShader(glitch::video::IShaderManager *, glitch::collada::SPass<SRenderStates> &); // 0x2d4df2
    static unsigned short getParameterID(const glitch::video::IShader &shader, const SRenderStates::SBind &bind)
    {
        return shader.getParameterID(static_cast<glitch::video::E_SHADER_PARAMETER_TYPE>(bind.m_parameterType), static_cast<glitch::video::E_SHADER_STAGE>(bind.m_stage), 0);
    }
    static const char *getTypeName(glitch::video::E_SHADER_PARAMETER_TYPE type)
    {
        if (type == glitch::video::ESPT_255)
            return "unknown";
        return glitch::video::getStringsInternal(static_cast<glitch::video::E_SHADER_PARAMETER_TYPE *>(0))[type];
    }
    static const char *getSymbol(const SRenderStates::SBind &bind) { return getTypeName(static_cast<glitch::video::E_SHADER_PARAMETER_TYPE>(bind.m_parameterType)); }
};
}}

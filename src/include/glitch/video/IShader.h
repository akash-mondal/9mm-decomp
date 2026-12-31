#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/IReferenceCounted.h"

namespace glitch { namespace video {
// size about 0x24 (never allocated alone)
struct IShader : glitch::IReferenceCounted {
    virtual ~IShader(); // slot +0x00 0x392f54
    virtual void serializeAttributes(glitch::io::IAttributes *) const; // slot +0x0C 0x393022
    virtual void deserializeAttributes(glitch::io::IAttributes *); // slot +0x10 0x3931ee
    virtual void releaseDriverSpecificResources() = 0; // slot +0x14

    IShader(unsigned short, const char *, glitch::video::IVideoDriver *); // 0x392f9c
    unsigned short getParameterID(const char *, glitch::video::E_SHADER_STAGE, unsigned short) const; // 0x392daa
    unsigned short getParameterID(glitch::video::E_SHADER_PARAMETER_TYPE, glitch::video::E_SHADER_STAGE, unsigned short) const; // 0x392e72
    boost::intrusive_ptr<glitch::video::IBatchBaker> getBatchBaker() const; // 0x392eb4
    void removeBatchBaker() const; // 0x392eea

    glitch::video::IVideoDriver *m_videoDriver; // +0x8
    glitch::core::stringc m_name; // +0xC
    // the parameters of one stage (vertex shader, fragment shader): first the automatic ones, then the ones bound to a material
    struct SParameterList {
        SParameterList() : m_parameters(0), m_automaticCount(0), m_count(0) {}
        glitch::video::SShaderParameterDef *m_parameters; // +0x0
        unsigned short m_automaticCount; // +0x4
        unsigned short m_count; // +0x6
    };
    glitch::video::SShaderVertexAttributeDef *m_unk_10; // +0x10
    glitch::video::IShader::SParameterList m_parameterLists[2]; // +0x14
    int m_unk_24; // +0x24
    unsigned char m_unk_28; // +0x28, the number of vertex attributes
    unsigned char m_unk_29; // +0x29, the first light of the shader
    bool m_unk_2A; // +0x2A
    unsigned short m_unk_2C; // +0x2C, the id in the shader manager
};
}}
SIZE_IS(glitch::video::IShader, 0x30); // estimated
AT(glitch::video::IShader, m_videoDriver, 0x8);
AT(glitch::video::IShader, m_unk_10, 0x10);
AT(glitch::video::IShader, m_parameterLists, 0x14);

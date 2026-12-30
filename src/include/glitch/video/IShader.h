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
    UnknownRet getBatchBaker() const; // 0x392eb4
    void removeBatchBaker() const; // 0x392eea

    glitch::video::IVideoDriver *m_videoDriver; // +0x8
    glitch::core::stringc m_name; // +0xC
    glitch::core::stringw *m_unk_10; // +0x10
    glitch::core::stringw *m_name_14; // +0x14
    unsigned short m_unk_18; // +0x18
    unsigned short m_unk_1A; // +0x1A
    int m_unk_1C; // +0x1C
    unsigned short m_unk_20; // +0x20
    unsigned short m_unk_22; // +0x22
};
}}
SIZE_IS(glitch::video::IShader, 0x24); // estimated
AT(glitch::video::IShader, m_videoDriver, 0x8);
AT(glitch::video::IShader, m_unk_18, 0x18);
AT(glitch::video::IShader, m_unk_22, 0x22);

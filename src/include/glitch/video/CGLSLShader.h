#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/video/IShader.h"

namespace glitch { namespace video {
// size 0x40
struct CGLSLShader : glitch::video::IShader {
    virtual ~CGLSLShader(); // slot +0x00 0x368278
    virtual void serializeAttributes(glitch::io::IAttributes *) const; // slot +0x0C 0x367ada
    virtual void deserializeAttributes(glitch::io::IAttributes *); // slot +0x10 0x367ae0
    virtual void releaseDriverSpecificResources(); // slot +0x14 0x36831e

    CGLSLShader(unsigned short, const char *, const boost::intrusive_ptr<glitch::video::CGLSLShaderCode> &, const boost::intrusive_ptr<glitch::video::CGLSLShaderCode> &, glitch::video::CProgrammableGLDriver<glitch::video::CGLSLShaderHandler> *, bool); // 0x3681b2
    CGLSLShader(glitch::video::CProgrammableGLDriver<glitch::video::CGLSLShaderHandler> *); // 0x3683ae
    void deleteInfo(); // 0x367ae6
    bool linkProgram(); // 0x367b7c
    void releaseShaderCode(); // 0x3682dc

    int m_unk_24; // +0x24
    unsigned char m_unk_28; // +0x28
    unsigned char m_unk_29; // +0x29
    bool m_unk_2A; // +0x2A
    unsigned short m_unk_2C; // +0x2C
    boost::intrusive_ptr<glitch::video::CGLSLShaderCode> m_unk_30; // +0x30
    boost::intrusive_ptr<glitch::video::CGLSLShaderCode> m_unk_34; // +0x34
    int m_unk_38; // +0x38
    bool m_unk_3C; // +0x3C
};
}}
SIZE_IS(glitch::video::CGLSLShader, 0x40);
AT(glitch::video::CGLSLShader, m_unk_24, 0x24);
AT(glitch::video::CGLSLShader, m_unk_2C, 0x2C);
AT(glitch::video::CGLSLShader, m_unk_3C, 0x3C);

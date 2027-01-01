#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/video/IShaderCode.h"

namespace glitch { namespace video {
// size 0x18
struct CGLSLShaderCode : glitch::video::IShaderCode {
    virtual ~CGLSLShaderCode(); // slot +0x00 0x368490
    virtual void serializeAttributes(glitch::io::IAttributes *) const; // slot +0x0C 0x368434
    virtual void deserializeAttributes(glitch::io::IAttributes *); // slot +0x10 0x36843a

    CGLSLShaderCode(const char *, const char **, glitch::video::E_SHADER_TYPE, glitch::video::CProgrammableGLDriver<glitch::video::CGLSLShaderHandler> *, bool); // 0x3686b2
    void createShader(int, const char **, int); // 0x368440
    bool compileShader() const; // 0x3684f2
    bool isCompiled() const { return m_unk_14; } // only inlined in the original

    glitch::video::CProgrammableGLDriver<glitch::video::CGLSLShaderHandler> *m_unk_C; // +0xC
    int m_unk_10; // +0x10
    mutable bool m_unk_14; // +0x14
};
}}
SIZE_IS(glitch::video::CGLSLShaderCode, 0x18);
AT(glitch::video::CGLSLShaderCode, m_unk_C, 0xC);
AT(glitch::video::CGLSLShaderCode, m_unk_14, 0x14);

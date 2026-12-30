#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/video/IShader.h"

namespace glitch { namespace video {
// size 0x3C
struct CNullShader : glitch::video::IShader {
    virtual ~CNullShader(); // slot +0x00 0x39f0da
    virtual void serializeAttributes(glitch::io::IAttributes *) const; // slot +0x0C 0x39f0aa
    virtual void deserializeAttributes(glitch::io::IAttributes *); // slot +0x10 0x39f0fa
    virtual void releaseDriverSpecificResources(); // slot +0x14 0x39f09e
    virtual void bindShader() const; // slot +0x18 0x39f0a4
    virtual int getHashValue() const; // slot +0x1C 0x39f140
    virtual int getShaderSize() const; // slot +0x20 0x39f124

    CNullShader(glitch::video::CNullDriver *); // 0x39f15c
    CNullShader(unsigned short, const char *, glitch::video::CNullDriver *); // 0x39f192

    int m_unk_24; // +0x24
    char pad_28[4]; // +0x28
    unsigned short m_unk_2C; // +0x2C
    int m_unk_30; // +0x30
    bool m_unk_34; // +0x34
    int m_unk_38; // +0x38
};
}}
SIZE_IS(glitch::video::CNullShader, 0x3C);
AT(glitch::video::CNullShader, m_unk_24, 0x24);
AT(glitch::video::CNullShader, m_unk_30, 0x30);
AT(glitch::video::CNullShader, m_unk_38, 0x38);

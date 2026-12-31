#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace video {
// size about 0x28 (never allocated alone)
struct CFPSCounter {
    CFPSCounter(); // 0x36792e
    int getFPS() const; // 0x367966
    unsigned int getPrimitive() const; // 0x367970
    unsigned int getPrimitiveAverage() const; // 0x36797c
    unsigned int getPrimitiveTotal() const; // 0x367988
    unsigned int getDrawCalls() const; // 0x367994
    unsigned int getDrawCalls2D() const; // 0x3679a0
    unsigned int getTextureBindings() const; // 0x3679ac
    void registerFrame(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int); // 0x3679b8

    int m_fps; // +0x0
    unsigned int m_primitive; // +0x4
    unsigned int m_unk_8; // +0x8
    unsigned int m_unk_C; // +0xC, frames counted
    unsigned int m_unk_10; // +0x10, primitives counted
    int m_primitiveAverage; // +0x14
    int m_primitiveTotal; // +0x18
    unsigned int m_drawCalls; // +0x1C
    unsigned int m_drawCalls2D; // +0x20
    unsigned int m_textureBindings; // +0x24
};
}}
SIZE_IS(glitch::video::CFPSCounter, 0x28); // estimated
AT(glitch::video::CFPSCounter, m_fps, 0x0);
AT(glitch::video::CFPSCounter, m_primitiveAverage, 0x14);
AT(glitch::video::CFPSCounter, m_textureBindings, 0x24);

#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/vector3d.h"
#include "glitch/ps/PDomain.h"

namespace glitch { namespace ps {
// size 0x2C
struct PDSphere : glitch::ps::PDomain {
    virtual bool within(const glitch::core::vector3df &) const; // slot +0x00 0x2b1fee
    virtual glitch::core::vector3df generate(glitch::ps::PSRandom &) const; // slot +0x04 0x2b21c8
    virtual void transform(const glitch::core::matrix4 &); // slot +0x08 0x2b20f6
    virtual float size() const; // slot +0x0C 0x2b1bd2
    HEADER_INLINE virtual int getType() const; // slot +0x10 0x2b2aec
    virtual glitch::ps::PDomain *copy() const; // slot +0x14 0x2b1bde
    HEADER_INLINE virtual ~PDSphere(); // slot +0x18 0x2b2b0c

    PDSphere(const glitch::core::vector3df &, float, float); // 0x2b1ae4

    glitch::core::vector3df m_unk_4; // +0x4
    float m_unk_10; // +0x10
    float m_unk_14; // +0x14
    float m_unk_18; // +0x18
    float m_unk_1C; // +0x1C
    float m_unk_20; // +0x20
    float m_unk_24; // +0x24
    bool m_unk_28; // +0x28
};
}}
SIZE_IS(glitch::ps::PDSphere, 0x2C);
AT(glitch::ps::PDSphere, m_unk_4, 0x4);
AT(glitch::ps::PDSphere, m_unk_1C, 0x1C);
AT(glitch::ps::PDSphere, m_unk_28, 0x28);

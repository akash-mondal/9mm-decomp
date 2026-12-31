#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/vector3d.h"
#include "glitch/ps/PDomain.h"

namespace glitch { namespace ps {
// size 0x5C
struct PDBox : glitch::ps::PDomain {
    virtual bool within(const glitch::core::vector3df &) const; // slot +0x00 0x2b1f9c
    virtual glitch::core::vector3df generate(glitch::ps::PSRandom &) const; // slot +0x04 0x2b2116
    virtual void transform(const glitch::core::matrix4 &); // slot +0x08 0x2b2404
    virtual float size() const; // slot +0x0C 0x2b1acc
    HEADER_INLINE virtual int getType() const; // slot +0x10 0x2b2ada
    virtual glitch::ps::PDomain *copy() const; // slot +0x14 0x2b1ce0
    HEADER_INLINE virtual ~PDBox(); // slot +0x18 0x2b2b54

    PDBox(const glitch::core::vector3df &, const glitch::core::vector3df &); // 0x2b18d2
    PDBox(float, float, float); // 0x2b1a04

    glitch::core::vector3df m_unk_4; // +0x4
    glitch::core::vector3df m_unk_10; // +0x10
    glitch::core::vector3df m_unk_1C; // +0x1C maximum minus minimum
    float m_unk_28; // +0x28
    float m_unk_2C; // +0x2C width
    float m_unk_30; // +0x30 height
    float m_unk_34; // +0x34 depth
    glitch::core::vector3df m_unk_38; // +0x38 edge along x
    glitch::core::vector3df m_unk_44; // +0x44 edge along y
    glitch::core::vector3df m_unk_50; // +0x50 edge along z
};
}}
SIZE_IS(glitch::ps::PDBox, 0x5C);
AT(glitch::ps::PDBox, m_unk_4, 0x4);
AT(glitch::ps::PDBox, m_unk_38, 0x38);
AT(glitch::ps::PDBox, m_unk_50, 0x50);

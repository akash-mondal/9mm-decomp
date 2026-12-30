#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/vector3d.h"

namespace glitch { namespace ps {
// size 0x58
struct PDCylinder {
    virtual bool within(const glitch::core::vector3df &) const; // slot +0x00 0x2b2040
    virtual glitch::core::vector3df generate(glitch::ps::PSRandom &) const; // slot +0x04 0x2b22c2
    virtual void transform(const glitch::core::matrix4 &); // slot +0x08 0x2b275e
    virtual float size() const; // slot +0x0C 0x2b1ad8
    virtual int getType() const; // slot +0x10 0x2b2ae2
    virtual void copy() const; // slot +0x14 0x2b1c3e
    virtual ~PDCylinder(); // slot +0x18 0x2b2b30

    PDCylinder(float, float); // 0x2b1d86

    float m_unk_4; // +0x4
    float m_unk_8; // +0x8
    float m_unk_C; // +0xC
    float m_unk_10; // +0x10
    float m_unk_14; // +0x14
    float m_unk_18; // +0x18
    glitch::core::vector3df m_unk_1C; // +0x1C
    float m_unk_28; // +0x28
    float m_unk_2C; // +0x2C
    float m_unk_30; // +0x30
    float m_unk_34; // +0x34
    float m_unk_38; // +0x38
    float m_unk_3C; // +0x3C
    float m_unk_40; // +0x40
    float m_unk_44; // +0x44
    float m_unk_48; // +0x48
    float m_unk_4C; // +0x4C
    float m_unk_50; // +0x50
    bool m_unk_54; // +0x54
};
}}
SIZE_IS(glitch::ps::PDCylinder, 0x58);
AT(glitch::ps::PDCylinder, m_unk_4, 0x4);
AT(glitch::ps::PDCylinder, m_unk_30, 0x30);
AT(glitch::ps::PDCylinder, m_unk_54, 0x54);

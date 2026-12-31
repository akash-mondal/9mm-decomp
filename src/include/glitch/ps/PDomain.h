#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/vector3d.h"

namespace glitch { namespace ps {
// a part of space in which particles are born
struct PDomain {
    virtual bool within(const glitch::core::vector3df &) const = 0; // slot +0x00
    virtual glitch::core::vector3df generate(glitch::ps::PSRandom &) const = 0; // slot +0x04
    virtual void transform(const glitch::core::matrix4 &) = 0; // slot +0x08
    virtual float size() const = 0; // slot +0x0C
    virtual int getType() const = 0; // slot +0x10
    virtual glitch::ps::PDomain *copy() const = 0; // slot +0x14
    virtual ~PDomain() {} // slot +0x18
};
}}

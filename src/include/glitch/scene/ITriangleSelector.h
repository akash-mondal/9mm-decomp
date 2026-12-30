#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/IReferenceCounted.h"

namespace glitch { namespace scene {
// size about 0x8 (never allocated alone)
struct ITriangleSelector : glitch::IReferenceCounted {
    virtual ~ITriangleSelector() {} // slot +0x00
    virtual int getTriangleCount() const = 0; // slot +0x0C
    virtual void getTriangles(glitch::core::triangle3df *, int, int &, const glitch::core::matrix4 * = 0) const = 0; // slot +0x10
    virtual void getTriangles(glitch::core::triangle3df *, int, int &, const glitch::core::aabbox3df &, const glitch::core::matrix4 * = 0) const = 0; // slot +0x14
    virtual void getTriangles(glitch::core::triangle3df *, int, int &, const glitch::core::line3df &, const glitch::core::matrix4 * = 0) const = 0; // slot +0x18
};
}}
SIZE_IS(glitch::scene::ITriangleSelector, 0x8); // estimated

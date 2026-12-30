#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/IReferenceCounted.h"

namespace glitch { namespace video {
// size about 0xC (never allocated alone)
struct IShaderCode : glitch::IReferenceCounted {
    virtual ~IShaderCode(); // slot +0x00 0x3d28d0
    virtual void serializeAttributes(glitch::io::IAttributes *) const = 0; // slot +0x0C
    virtual void deserializeAttributes(glitch::io::IAttributes *) = 0; // slot +0x10

    IShaderCode(const char *); // 0x3d2900

    glitch::core::stringc m_unk_8; // +0x8
};
}}
SIZE_IS(glitch::video::IShaderCode, 0xC); // estimated
AT(glitch::video::IShaderCode, m_unk_8, 0x8);

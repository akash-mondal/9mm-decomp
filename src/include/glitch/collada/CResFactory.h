#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace collada {
// size about 0x4 (never allocated alone)
struct CResFactory {
    virtual ~CResFactory(); // slot +0x00 0x2e7528
    virtual boost::intrusive_ptr<glitch::video::ITexture> getTexture(glitch::collada::CResFile *, const glitch::core::stringc &, glitch::io::IReadFile *, glitch::video::CTextureManager *, glitch::collada::SImage *); // slot +0x08 0x2e7ece

    boost::intrusive_ptr<glitch::video::ITexture> getTextureImpl(const glitch::core::stringc &, glitch::io::IReadFile *, glitch::video::CTextureManager *, const char *, const char *); // 0x2e7cd6
};
}}
SIZE_IS(glitch::collada::CResFactory, 0x4); // estimated

#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/collada/CResFactory.h"

// size about 0x4 (never allocated alone)
struct CCustomResFactory : glitch::collada::CResFactory {
    HEADER_INLINE virtual ~CCustomResFactory() HEADER_EMPTY_BODY // slot +0x00 0x72b52
    virtual boost::intrusive_ptr<glitch::video::ITexture> getTexture(glitch::collada::CResFile *, const glitch::core::stringc &, glitch::io::IReadFile *, glitch::video::CTextureManager *, glitch::collada::SImage *); // slot +0x08 0x728d0

    static unsigned int skipTopMipmaps(const char *); // 0x72746
    void GetHashName(const glitch::core::stringc &, glitch::core::stringc &); // 0x72760
    boost::intrusive_ptr<glitch::video::ITexture> getTexture(const char *); // 0x72a4c
};
SIZE_IS(CCustomResFactory, 0x4); // estimated

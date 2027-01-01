#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/IReferenceCounted.h"

namespace glitch { namespace scene {
// size about 0x8 (never allocated alone)
struct IMeshLoader : glitch::IReferenceCounted {
    HEADER_INLINE virtual ~IMeshLoader() HEADER_EMPTY_BODY
    virtual bool isALoadableFileExtension(const char *) const = 0; // slot +0x0C
    virtual boost::intrusive_ptr<glitch::scene::IAnimatedMesh> createMesh(glitch::io::IReadFile *) = 0; // slot +0x10
    virtual bool createScene(glitch::io::IReadFile *) = 0; // slot +0x14
};
}}
SIZE_IS(glitch::scene::IMeshLoader, 0x8); // estimated

#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/video/IImageLoader.h"

namespace glitch { namespace video { namespace {
// size 0x24
struct IMappedWholeLoading : glitch::video::IImageLoader::ITextureDataLoading {
    virtual bool preprocess(); // slot +0x08 0x3c5fc2
    virtual bool process(glitch::video::E_TEXTURE_CUBE_MAP_FACE, unsigned char); // slot +0x0C 0x3c612c
};
}}}

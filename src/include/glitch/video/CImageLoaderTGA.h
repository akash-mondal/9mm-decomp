#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/video/IImageLoader.h"

namespace glitch { namespace video {
// size 0x8
struct CImageLoaderTGA : glitch::video::IImageLoader {
    HEADER_INLINE virtual ~CImageLoaderTGA(); // slot +0x00 0x36bb24
    virtual bool isALoadableFileExtension(const char *) const; // slot +0x0C 0x36b732
    virtual bool isALoadableFileFormat(glitch::io::IReadFile *) const; // slot +0x10 0x36b648
    virtual boost::intrusive_ptr<glitch::video::CImage> loadImage(glitch::io::IReadFile *) const; // slot +0x14 0x36b774
};
}}
SIZE_IS(glitch::video::CImageLoaderTGA, 0x8);

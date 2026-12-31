#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/video/IImageLoader.h"

namespace glitch { namespace video {
// size 0x8
struct CImageLoaderBMP : glitch::video::IImageLoader {
    HEADER_INLINE virtual ~CImageLoaderBMP() HEADER_EMPTY_BODY // slot +0x00 0x36adee
    virtual bool isALoadableFileExtension(const char *) const; // slot +0x0C 0x36a260
    virtual bool isALoadableFileFormat(glitch::io::IReadFile *) const; // slot +0x10 0x36a232
    virtual boost::intrusive_ptr<glitch::video::CImage> loadImage(glitch::io::IReadFile *) const; // slot +0x14 0x36a2c2
};
}}
SIZE_IS(glitch::video::CImageLoaderBMP, 0x8);

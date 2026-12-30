#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/video/anon/IMappedWholeLoading.h"

namespace glitch { namespace video { namespace {
// size about 0x24 (never allocated alone)
struct CPerFaceLoading : glitch::video::IMappedWholeLoading {
    virtual ~CPerFaceLoading(); // slot +0x00 0x3c6036
    virtual bool preprocess(); // slot +0x08 0x3c6b88

    char pad_22[2]; // +0x22
};
}}}
SIZE_IS(glitch::video::CPerFaceLoading, 0x24); // estimated

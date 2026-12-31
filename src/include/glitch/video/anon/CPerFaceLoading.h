#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/video/anon/IMappedWholeLoading.h"

namespace glitch { namespace video { namespace {
// size 0x24
struct CPerFaceLoading : glitch::video::IMappedWholeLoading {
    virtual bool preprocess(); // slot +0x08 0x3c6b88
};
}}}

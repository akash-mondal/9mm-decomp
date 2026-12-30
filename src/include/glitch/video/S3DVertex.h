#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/vector2d.h"
#include "glitch/core/vector3d.h"
#include "glitch/video/SColor.h"

namespace glitch { namespace video {
// size 0x24
struct S3DVertex {
    glitch::core::vector3df Pos; // +0x0
    glitch::core::vector3df Normal; // +0xC
    glitch::core::vector2d<float> TCoords; // +0x18
    glitch::video::SColor Color; // +0x20
};
}}
SIZE_IS(glitch::video::S3DVertex, 0x24);

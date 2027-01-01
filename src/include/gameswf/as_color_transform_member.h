#pragma once

namespace gameswf {
// size 0x4
enum as_color_transform_member {
    redMultiplier = 1,
    greenMultiplier,
    blueMultiplier,
    alphaMultiplier,
    redOffset,
    greenOffset,
    blueOffset,
    alphaOffset,
    rgb,
    invalidMember,

    AS_COLOR_TRANSFORM_MEMBER_COUNT
};
}

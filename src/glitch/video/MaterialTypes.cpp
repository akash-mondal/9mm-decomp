#include "glitch/ps/PSConstants.h"
#include "std.h"
#include "fwd.h"





// place unknown
namespace glitch {
namespace video {
const char *const *getStringsInternal(E_MATERIAL_TYPE *)
{
    static const char *const strings[] = {
        "Unlit Non Textured",
        "Unlit Non Textured Blend",
        "Unlit Non Textured Blend Material Color",
        "Unlit Non Textured No Depth",
        "Unlit Non Textured Blend No Depth",
        "**** TODO ****",
        "Unlit Textured Blend",
        "Unlit Textured Blend No Depth",
        "Unlit Textured Additive Blend No Depth No Culling",
        "Unlit Textured Blend Texture Alpha No Culling",
        "Unlit Textured Blend Texture Alpha No Culling No Depth",
        "Unlit Textured No Depth",
        "Unlit Cube Map No Depth",
        "Unlit Textured Blend Color Filter",
        "Unlit Multi Textured Blend",
        "Unlit Two Texture Lerp No Matrices",
        "Force Commit Texture",
        0
    };
    return strings;
}
}
}

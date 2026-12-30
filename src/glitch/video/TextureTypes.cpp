#include "glitch/ps/PSConstants.h"
#include "std.h"
#include "fwd.h"





// place unknown
namespace glitch {
namespace video {
const char *const *getStringsInternal(E_TEXTURE_TYPE *)
{
    static const char *strings[] = {
        "2D",
        "3D",
        "Cube Map",
        "Rectangle",
        0
    };
    return strings;
}
}
}

namespace glitch {
namespace video {
const char *const *getStringsInternal(E_TEXTURE_LAYOUT *)
{
    static const char *strings[] = {
        "Linear",
        "Linear Uniform Pitch",
        "Tiled 32",
        "Swizzled",
        0
    };
    return strings;
}
}
}

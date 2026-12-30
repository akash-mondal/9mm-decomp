#include "glitch/ps/PSConstants.h"
#include "std.h"
#include "fwd.h"





// place unknown
namespace glitch {
namespace video {
const char *const *getStringsInternal(E_LIGHT_TYPE *)
{
    static const char *strings[] = {
        "Point",
        "Spot",
        "Directional",
        "Ambient",
        0
    };
    return strings;
}
}
}

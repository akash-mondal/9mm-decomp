#include "std.h"
#include "fwd.h"

namespace glitch { namespace video {

const char *const *getStringsInternal(E_VERTEX_ATTRIBUTE *)
{
    static const char *names[] = {
        "Position",
        "TexCoord0",
        "TexCoord1",
        "TexCoord2",
        "TexCoord3",
        "TexCoord4",
        "TexCoord5",
        "TexCoord6",
        "TexCoord7",
        "TexCoord8",
        "TexCoord9",
        "TexCoord10",
        "TexCoord11",
        "TexCoord12",
        "TexCoord13",
        "TexCoord14",
        "TexCoord15",
        "Normal",
        "Color0",
        "Color1",
        "Tangent0",
        "Tangent1",
        "Tangent2",
        "Tangent3",
        "Binormal0",
        "Binormal1",
        "Binormal2",
        "Binormal3",
        "SkinWeights",
        "SkinIndices",
        0
    };
    return names;
}

}}

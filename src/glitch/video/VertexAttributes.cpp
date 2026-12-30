#include "glitch/ps/PSConstants.h"
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "glitch/core/SScopedEnableProcessBufferHeapExcess.h"
#include "glitch/core/SScopedProcessArray.h"
#include "glitch/core/SStringLess.h"
#include <boost/assign/list_of.hpp>
#include <algorithm>
#include <ctype.h>
#include <map>

namespace glitch {
namespace core {
inline SScopedEnableProcessBufferHeapExcess::SScopedEnableProcessBufferHeapExcess(bool enabled)
{
    m_unk_0 = isProcessBufferHeapExcessEnabled();
    setProcessBufferHeapExcessEnabled(enabled);
}
}
}
namespace glitch {
namespace video {
typedef std::map<const char *, E_VERTEX_ATTRIBUTE, core::SStringLess, core::SAllocator<std::pair<const char *const, E_VERTEX_ATTRIBUTE> > > VertexAttributeMap;
}
}
namespace glitch {
namespace video {
static inline void copyLowerCase(const char *text, int length, char *destination)
{
    std::transform(text, text + length, destination, ::tolower);
    destination[length] = '\0';
}
}
}

namespace glitch {
namespace video {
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
}
}

// place unknown
namespace glitch {
namespace video {
int guessShaderVertexAttribute(const char *name)
{
    using boost::assign::map_list_of;
    static const VertexAttributeMap VertexAttributeDictionary =
        map_list_of("vertex", EVA_POSITION)
            ("pos", EVA_POSITION)
            ("position", EVA_POSITION)
            ("vertices", EVA_POSITION)
            ("normal", EVA_NORMAL)
            ("normals", EVA_NORMAL)
            ("tangent", EVA_TANGENT0)
            ("tangents", EVA_TANGENT0)
            ("tangent0", EVA_TANGENT0)
            ("tangent1", EVA_TANGENT1)
            ("tangent2", EVA_TANGENT2)
            ("tangent3", EVA_TANGENT3)
            ("binormal", EVA_BINORMAL0)
            ("binormals", EVA_BINORMAL0)
            ("binormal0", EVA_BINORMAL0)
            ("binormal1", EVA_BINORMAL1)
            ("binormal2", EVA_BINORMAL2)
            ("binormal3", EVA_BINORMAL3)
            ("diffuse", EVA_COLOR0)
            ("color", EVA_COLOR0)
            ("color0", EVA_COLOR0)
            ("color1", EVA_COLOR1)
            ("secondarycolor", EVA_COLOR1)
            ("alternatecolor", EVA_COLOR1)
            ("coord", EVA_TEX_COORD0)
            ("coord0", EVA_TEX_COORD0)
            ("coord1", EVA_TEX_COORD1)
            ("coord2", EVA_TEX_COORD2)
            ("coord3", EVA_TEX_COORD3)
            ("coord4", EVA_TEX_COORD4)
            ("coord5", EVA_TEX_COORD5)
            ("coord6", EVA_TEX_COORD6)
            ("coord7", EVA_TEX_COORD7)
            ("texcoord", EVA_TEX_COORD0)
            ("texcoord0", EVA_TEX_COORD0)
            ("texcoord1", EVA_TEX_COORD1)
            ("texcoord2", EVA_TEX_COORD2)
            ("texcoord3", EVA_TEX_COORD3)
            ("texcoord4", EVA_TEX_COORD4)
            ("texcoord5", EVA_TEX_COORD5)
            ("texcoord6", EVA_TEX_COORD6)
            ("texcoord7", EVA_TEX_COORD7)
            ("skinweights", EVA_SKIN_WEIGHTS)
            ("skinweight", EVA_SKIN_WEIGHTS)
            ("skinindices", EVA_SKIN_INDICES)
            ("skinindex", EVA_SKIN_INDICES);

    // Only the part after a structure name counts.
    const char *dot = strchr(name, '.');
    if (dot)
        name = dot + 1;

    const int length = strlen(name);
    core::SScopedEnableProcessBufferHeapExcess enableHeapExcess(true);
    core::SScopedProcessArray<char> key(length + 1);
    copyLowerCase(name, length, key.get());

    VertexAttributeMap::const_iterator found = VertexAttributeDictionary.find(key.get());
    return found == VertexAttributeDictionary.end() ? 0xff : found->second;
}
}
}

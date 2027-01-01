// glitch/video/ShaderParameterNames.cpp
// Gangstar Vegas decompilation: github.com/Jaiden051/gangstar-vegas-decomp
#include "glitch/ps/PSHalf.h"
#include "glitch/core/SAllocator.h"
#include "glitch/core/SScopedEnableProcessBufferHeapExcess.h"
#include "glitch/core/SScopedProcessArray.h"
#include "glitch/core/SSharedString.h"
#include "glitch/video/SShaderParameterDef.h"
#include <algorithm>
#include <ctype.h>
#include <string.h>
#include <memory>

namespace glitch { namespace video {

namespace {

const unsigned char NO_SUB_ID = 0xff;

inline void copyLowerCase(const char *text, int length, char *destination)
{
    std::transform(text, text + length, destination, ::tolower);
    destination[length] = '\0';
}

inline bool isAutomatic(int type)
{
    return type >= ESPT_POINT_SIZE && type <= ESPT_TIME;
}

}

// Moves the parameters that the driver fills in itself to the front and returns their number.
unsigned short sortParameters(SShaderParameterDef *parameters, unsigned short count)
{
    unsigned short automaticCount = 0;
    if (count) {
        const int size = count;
        core::SScopedProcessArray<SShaderParameterDef> copy(size);
        SShaderParameterDef *dst = copy.get();
        for (SShaderParameterDef *src = parameters, *end = parameters + size; src != end; ++src, ++dst)
            new (dst) SShaderParameterDef(*src);

        SShaderParameterDef *other = copy.get();
        SShaderParameterDef *automatic = parameters;
        for (SShaderParameterDef *it = copy.get(), *end = it + size; it != end; ++it) {
            if (isAutomatic(it->m_type))
                *automatic++ = *it;
            else
                *other++ = *it;
        }
        std::copy(copy.get(), other, automatic);
        std::_Destroy(copy.get(), copy.get() + size);
        automaticCount = automatic - parameters;
    }
    return automaticCount;
}

// "myLight12Position" belongs to the parameter "light12"
core::SSharedString getLightParameterName(const char *name)
{
    core::SScopedEnableProcessBufferHeapExcess enableHeapExcess(true);
    const int length = strlen(name);
    core::SScopedProcessArray<char> buffer(length + 1);
    copyLowerCase(name, length, buffer.get());

    const char *begin = strstr(buffer.get(), "light");
    if (!begin)
        return core::SSharedString();

    begin += strlen("light");
    while (*begin && !isdigit(*begin))
        ++begin;
    if (!*begin)
        return core::SSharedString("light");

    const char *end = begin;
    while (isdigit(*end))
        ++end;
    const int digits = end - begin;
    strcpy(buffer.get(), "light");
    strncpy(buffer.get() + strlen("light"), begin, digits)[digits] = '\0';
    return core::SSharedString(buffer.get());
}

unsigned char guessSubIdFromName(const char *name, const char *prefix)
{
    core::SScopedEnableProcessBufferHeapExcess enableHeapExcess(true);
    const int length = strlen(name);
    core::SScopedProcessArray<char> buffer(length + 1);
    char *lower = buffer.get();
    copyLowerCase(name, length, lower);

    const char *text = strstr(lower, prefix);
    if (text) {
        text += strlen(prefix);
        while (*text && !isdigit(*text))
            ++text;
        if (*text) {
            unsigned char id = 0;
            for (; isdigit(*text); ++text)
                id = id * 10 + (*text - '0');
            return id;
        }
    }
    return NO_SUB_ID;
}

unsigned char guessSubIdFromName(const char *name, E_SHADER_PARAMETER_TYPE type)
{
    unsigned char id;
    int result = -1;
    if (type >= ESPT_LIGHT_POSITION && type <= ESPT_LIGHT_CONE_ANGLES) {
        id = guessSubIdFromName(name, "light");
        if (id != NO_SUB_ID)
            return id;
        result = 0;
    } else if (type == ESPT_CLIP_PLANE) {
        id = guessSubIdFromName(name, "clipplane");
        if (id != NO_SUB_ID)
            return id;
        id = guessSubIdFromName(name, "clip_plane");
        if (id != NO_SUB_ID)
            return id;
        result = 0;
    } else if (type == ESPT_BONE_QUATERNIONS) {
        id = guessSubIdFromName(name, "bonequat");
        if (id != NO_SUB_ID)
            return id;
        return guessSubIdFromName(name, "bone_quat");
    } else if (type >= ESPT_FOG_DENSITY && type <= ESPT_FOG_COLOR) {
        id = guessSubIdFromName(name, "fog");
        if (id != NO_SUB_ID)
            return id;
        result = 0;
    } else if (type == ESPT_TEXTURE_BIAS || type == ESPT_TEXTURE) {
        id = guessSubIdFromName(name, "sampler");
        if (id != NO_SUB_ID)
            return id;
        id = guessSubIdFromName(name, "texture");
        if (id != NO_SUB_ID)
            return id;
        result = 0;
    }
    return result;
}

}}

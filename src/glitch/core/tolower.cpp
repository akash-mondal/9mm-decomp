// glitch/core/tolower.cpp
#include <algorithm>
#include <cctype>
#include <cstring>

namespace glitch {
namespace core {

char *tolower(char *target, const char *source)
{
    const std::size_t length = strlen(source);
    std::transform(source, source + length, target, ::tolower);
    target[length] = 0;
    return target;
}

}
}

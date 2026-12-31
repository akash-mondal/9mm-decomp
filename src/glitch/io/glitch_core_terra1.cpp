// 9mm decompilation
#include "glitch/core/SAllocator.h"
#include "functions.h"
#include <cstdio>
#include <string>

namespace glitch {
namespace core {

typedef std::basic_string<char, std::char_traits<char>, SAllocator<char> > stringc;

stringc int2stringc(int value)
{
    char *buf = static_cast<char *>(allocProcessBuffer(17));
    std::snprintf(buf, 16, "%d", value);
    stringc result(buf);
    if (buf) {
        releaseProcessBuffer(buf);
    }
    return result;
}

}
}

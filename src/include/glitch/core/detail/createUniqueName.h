#pragma once
#include "std.h"
#include "glitch/core/SAllocator.h"

namespace glitch { namespace core { namespace detail {

template<typename M0> char *createUniqueName(const char *base, unsigned int maxLength, M0 exists)
{
    char *name = static_cast<char *>(allocProcessBuffer(maxLength + 1));
    strcpy(name, base);
    if (exists(name)) {
        const unsigned int length = strlen(base);
        char *end = name + length;
        memset(end + 1, 0, maxLength - length);
        *end = 'A';
        unsigned int last = length;
        while (exists(name)) {
            char *c = name + last;
            if (*c == 'Z') {
                ++last;
                if (last >= maxLength) {
                    releaseProcessBuffer(name);
                    return 0;
                }
                name[last] = 'A';
                for (unsigned int i = last; i > length; --i) {
                    char &letter = *c--;
                    if (letter != 'Z') {
                        ++letter;
                        break;
                    }
                    letter = 'A';
                }
            } else {
                ++*c;
            }
        }
    }
    return name;
}

}}}

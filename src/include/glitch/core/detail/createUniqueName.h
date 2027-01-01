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
            unsigned int next = last;
            if (*c == 'Z') {
                ++next;
                if (next >= maxLength) {
                    releaseProcessBuffer(name);
                    return 0;
                }
                name[next] = 'A';
                for (unsigned int i = next; i-- > length;) {
                    if (name[i] == 'Z') {
                        name[i] = 'A';
                    } else {
                        ++name[i];
                        break;
                    }
                }
            } else {
                ++*c;
            }
            last = next;
        }
    }
    return name;
}

}}}

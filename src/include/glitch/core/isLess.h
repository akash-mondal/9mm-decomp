#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"

namespace glitch { namespace core {
// the comparison of Irrlicht's string class
inline bool isLess(const stringc &a, const stringc &b)
{
    for (unsigned int i = 0; i < a.size() && i < b.size(); ++i) {
        const int difference = a[i] - b[i];
        if (difference)
            return difference < 0;
    }
    return a.size() < b.size();
}
}}

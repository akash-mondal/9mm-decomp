#pragma once
#include "std.h"
#include "fwd.h"

// the string functions of Irrlicht 1.5 that std::basic_string does not have; only inlined in the original
namespace glitch { namespace core {
template<typename T> FORCE_INLINE T lowerCase(T c) { return c >= 'A' && c <= 'Z' ? c + 0x20 : c; }

template<typename S> FORCE_INLINE void makeLower(S &text)
{
    for (unsigned int i = 0; i < text.size(); ++i)
        text[i] = lowerCase(text[i]);
}

template<typename S> FORCE_INLINE bool equalsIgnoreCase(const S &a, const S &b)
{
    for (unsigned int i = 0; a[i] && b[i]; ++i)
        if (lowerCase(a[i]) != lowerCase(b[i]))
            return false;
    return a.size() == b.size();
}
}}

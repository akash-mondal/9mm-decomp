#include "functions.h"

namespace glitch { namespace core {

stringw stringc2stringw(const stringc &text)
{
    return stringw(text.begin(), text.end());
}

stringc stringw2stringc(const stringw &text)
{
    return stringc(text.begin(), text.end());
}

}}

template wchar_t &std::basic_string<wchar_t, std::char_traits<wchar_t>, glitch::core::SAllocator<wchar_t, (glitch::memory::E_MEMORY_HINT)0> >::operator[](size_type);

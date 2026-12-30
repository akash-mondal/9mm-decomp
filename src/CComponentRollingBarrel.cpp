#ifdef __clang__
#pragma clang optimize off
#define _GLIBCXX_EXPORT_TEMPLATE
#include "std.h"
#undef _GLIBCXX_EXPORT_TEMPLATE
#include "fwd.h"
#include "glitch/core/SAllocator.h"

#pragma clang attribute push(__attribute__((noinline)), apply_to = function)
#include <bits/basic_string.tcc>
#pragma clang attribute pop

template <>
void std::basic_string<char, std::char_traits<char>,
    glitch::core::SAllocator<char, glitch::memory::EMH_0> >::_Rep::_M_destroy(
    const glitch::core::SAllocator<char, glitch::memory::EMH_0>&) throw()
    __attribute__((noinline));

template <>
void std::basic_string<char, std::char_traits<char>,
    glitch::core::SAllocator<char, glitch::memory::EMH_0> >::_Rep::_M_dispose(
        const glitch::core::SAllocator<char, glitch::memory::EMH_0>&)
    __attribute__((noinline));
#endif

#include "game/CComponentRollingBarrel.h"
#include "game/CMemoryStream.h"

CComponentRollingBarrel::CComponentRollingBarrel()
{
}

void CComponentRollingBarrel::Load(CMemoryStream *stream)
{
    stream->ReadString(m_unk_4);
    stream->ReadString(m_unk_8);
    stream->ReadString(m_unk_C);
    m_unk_10 = stream->ReadFloat();
    m_unk_14 = stream->ReadFloat();
    m_unk_18 = stream->ReadFloat();
    m_unk_1C = stream->ReadFloat();
}

CComponentRollingBarrel::~CComponentRollingBarrel()
{
}

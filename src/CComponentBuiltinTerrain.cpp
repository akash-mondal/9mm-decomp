#define _GLIBCXX_EXPORT_TEMPLATE
#include "std.h"
#undef _GLIBCXX_EXPORT_TEMPLATE
#include "fwd.h"
#include "glitch/core/SAllocator.h"

template <>
__attribute__((noinline))
void std::basic_string<char, std::char_traits<char>, glitch::core::SAllocator<char> >::_Rep::_M_destroy(
    const glitch::core::SAllocator<char, glitch::memory::E_MEMORY_HINT(0)> &) throw();

#include <bits/basic_string.tcc>
#include "game/CComponentBuiltinTerrain.h"
#include "game/CMemoryStream.h"

extern void *g_0051480c;
CComponentBuiltinTerrain::CComponentBuiltinTerrain()
    : m_unk_4(0)
    , m_unk_8(0)
    , m_unk_C(0)
    , m_unk_10(0)
{
    *reinterpret_cast<void **>(this) = reinterpret_cast<char *>(g_0051480c) + 8;
}

void CComponentBuiltinTerrain::Load(CMemoryStream *stream)
{
    m_unk_4 = stream->ReadInt();
    m_unk_8 = stream->ReadInt();
    m_unk_C = stream->ReadInt();
    m_unk_10 = stream->ReadInt();
    m_unk_14 = stream->ReadFloat();
    stream->ReadString(m_unk_18);
}

CComponentBuiltinTerrain::~CComponentBuiltinTerrain()
{
}

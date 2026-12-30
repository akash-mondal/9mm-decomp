#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "std.h"

extern "C" void CopyString(glitch::core::stringc *, const glitch::core::stringc &);
#pragma redefine_extname CopyString __ZNSbIcSt11char_traitsIcEN6glitch4core10SAllocatorIcLNS1_6memory13E_MEMORY_HINTE0EEEEC2ERKS7_

template <>
__attribute__((always_inline))
glitch::core::stringc::basic_string(const glitch::core::stringc &other)
    : _M_dataplus(other._M_data(), other.get_allocator())
{
    CopyString(this, other);
}

template <>
void std::basic_string<char, std::char_traits<char>,
    glitch::core::SAllocator<char, glitch::memory::EMH_0> >::_Rep::_M_dispose(
    const glitch::core::SAllocator<char, glitch::memory::EMH_0>&)
    __attribute__((noinline));

#include "game/CComponentMesh.h"
#include "game/CMemoryStream.h"

CComponentMesh::CComponentMesh()
{
}

void CComponentMesh::Load(CMemoryStream *stream)
{
    stream->ReadString(m_unk_4);
    m_unk_8 = stream->ReadChar() != '\0';
    m_unk_9 = stream->ReadChar() != '\0';
    m_unk_A = stream->ReadChar() != '\0';
    m_unk_B = stream->ReadChar() != '\0';
    m_unk_C = stream->ReadChar() != '\0';
    stream->ReadString(m_unk_10);
}

CComponentMesh::CComponentMesh(const CComponentMesh &other)
    : m_unk_4(other.m_unk_4),
      m_unk_8(other.m_unk_8),
      m_unk_9(other.m_unk_9),
      m_unk_A(other.m_unk_A),
      m_unk_B(other.m_unk_B),
      m_unk_C(other.m_unk_C),
      m_unk_10(other.m_unk_10)
{
}

CComponentMesh::~CComponentMesh()
{
}

#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "std.h"

template <>
__attribute__((noinline))
std::basic_string<char, std::char_traits<char>,
    glitch::core::SAllocator<char, glitch::memory::EMH_0> >::basic_string(
    const std::basic_string<char, std::char_traits<char>,
        glitch::core::SAllocator<char, glitch::memory::EMH_0> >&);

extern "C" void CopyString(
    std::basic_string<char, std::char_traits<char>,
        glitch::core::SAllocator<char, glitch::memory::EMH_0> > *,
    const std::basic_string<char, std::char_traits<char>,
        glitch::core::SAllocator<char, glitch::memory::EMH_0> > *);
#pragma redefine_extname CopyString __ZNSbIcSt11char_traitsIcEN6glitch4core10SAllocatorIcLNS1_6memory13E_MEMORY_HINTE0EEEEC2ERKS7_

template <>
std::basic_string<char, std::char_traits<char>,
    glitch::core::SAllocator<char, glitch::memory::EMH_0> >::basic_string(
    const std::basic_string<char, std::char_traits<char>,
        glitch::core::SAllocator<char, glitch::memory::EMH_0> >& other)
    : basic_string()
{
    CopyString(this, &other);
}

extern "C" void DestroyStringRep(
    void *, const glitch::core::SAllocator<char, glitch::memory::EMH_0> &);
#pragma redefine_extname DestroyStringRep __ZNSbIcSt11char_traitsIcEN6glitch4core10SAllocatorIcLNS1_6memory13E_MEMORY_HINTE0EEEE4_Rep10_M_destroyERKS6_

template <>
void std::basic_string<char, std::char_traits<char>,
    glitch::core::SAllocator<char, glitch::memory::EMH_0> >::_Rep::_M_destroy(
    const glitch::core::SAllocator<char, glitch::memory::EMH_0>& allocator) throw()
{
    DestroyStringRep(this, allocator);
}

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

__attribute__((optimize("O0")))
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

__attribute__((noinline, optimize("O0"))) inline CComponentMesh::~CComponentMesh()
{
}

#include "game/CComponentMesh.h"
#include "game/CMemoryStream.h"

template <>
std::basic_string<char, std::char_traits<char>,
    glitch::core::SAllocator<char, glitch::memory::EMH_0> >::basic_string(
    const std::basic_string<char, std::char_traits<char>,
        glitch::core::SAllocator<char, glitch::memory::EMH_0> >&)
    __attribute__((noinline));

template <>
void std::basic_string<char, std::char_traits<char>,
    glitch::core::SAllocator<char, glitch::memory::EMH_0> >::_Rep::_M_destroy(
    const glitch::core::SAllocator<char, glitch::memory::EMH_0>&) throw()
    __attribute__((noinline));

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

#pragma clang optimize off

__attribute__((noinline, optnone))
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

__attribute__((noinline, optnone)) CComponentMesh::~CComponentMesh()
{
}

#pragma clang optimize on

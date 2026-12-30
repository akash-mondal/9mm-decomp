#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "std.h"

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



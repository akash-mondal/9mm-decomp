#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"

#include "game/CContainerSoundsBack.h"
#include "game/CMemoryStream.h"

extern template class std::basic_string<char, std::char_traits<char>, glitch::core::SAllocator<char> >;

CContainerSoundsBack::CContainerSoundsBack()
    : m_unk_0()
    , m_unk_4()
{
}

void CContainerSoundsBack::Load(CMemoryStream *stream)
{
    stream->ReadString(m_unk_0);
    stream->ReadString(m_unk_4);
}

CContainerSoundsBack &CContainerSoundsBack::operator=(const CContainerSoundsBack &other)
{
    m_unk_0 = other.m_unk_0;
    m_unk_4 = other.m_unk_4;
    return *this;
}

CContainerSoundsBack::CContainerSoundsBack(const CContainerSoundsBack &other)
{
    memcpy(&m_unk_0, &other.m_unk_0, sizeof(m_unk_0));
    memcpy(&m_unk_4, &other.m_unk_4, sizeof(m_unk_4));
}

CContainerSoundsBack::~CContainerSoundsBack()
{
}

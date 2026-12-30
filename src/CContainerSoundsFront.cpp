#define _GLIBCXX_EXPORT_TEMPLATE
#include "std.h"
#undef _GLIBCXX_EXPORT_TEMPLATE
#include "fwd.h"
#include "glitch/core/SAllocator.h"

namespace std {
template<>
basic_string<char, char_traits<char>, glitch::core::SAllocator<char> >::basic_string(
    const basic_string<char, char_traits<char>, glitch::core::SAllocator<char> > &)
    __attribute__((noinline));
}

#include "game/CContainerSoundsFront.h"
#include "game/CMemoryStream.h"

CContainerSoundsFront::CContainerSoundsFront()
    : m_unk_0()
    , m_unk_4()
{
}

void CContainerSoundsFront::Load(CMemoryStream *stream)
{
    stream->ReadString(m_unk_0);
    stream->ReadString(m_unk_4);
}

CContainerSoundsFront &CContainerSoundsFront::operator=(const CContainerSoundsFront &other)
{
    m_unk_0 = other.m_unk_0;
    m_unk_4 = other.m_unk_4;
    return *this;
}

CContainerSoundsFront::CContainerSoundsFront(const CContainerSoundsFront &other)
    : m_unk_0(other.m_unk_0), m_unk_4(other.m_unk_4)
{
}

CContainerSoundsFront::~CContainerSoundsFront()
{
}

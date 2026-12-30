#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
extern template std::basic_string<char, std::char_traits<char>, glitch::core::SAllocator<char> >::basic_string(const std::basic_string<char, std::char_traits<char>, glitch::core::SAllocator<char> >&);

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

__attribute__((noinline, optnone))
CContainerSoundsFront::CContainerSoundsFront(const CContainerSoundsFront &other)
    : m_unk_0(other.m_unk_0), m_unk_4(other.m_unk_4)
{
}

CContainerSoundsFront::~CContainerSoundsFront()
{
}

// CContainerSounds_.cpp
#include "std.h"
#include "glitch/core/SAllocator.h"

extern template class std::basic_string<char, std::char_traits<char>, glitch::core::SAllocator<char> >;

#include "game/CContainerSounds_.h"
#include "game/CMemoryStream.h"

__attribute__((noinline, optnone))
static glitch::core::stringc CopyString(const glitch::core::stringc &value)
{
    return glitch::core::stringc(value);
}

CContainerSounds_::CContainerSounds_()
{
}

void CContainerSounds_::Load(CMemoryStream *stream)
{
    stream->ReadString(m_unk_0);
    stream->ReadString(m_unk_4);
}

CContainerSounds_ &CContainerSounds_::operator=(const CContainerSounds_ &other)
{
    m_unk_0 = other.m_unk_0;
    m_unk_4 = other.m_unk_4;
    return *this;
}

CContainerSounds_::CContainerSounds_(const CContainerSounds_ &other)
    : m_unk_0(CopyString(other.m_unk_0)), m_unk_4(CopyString(other.m_unk_4))
{
}

CContainerSounds_::~CContainerSounds_()
{
}

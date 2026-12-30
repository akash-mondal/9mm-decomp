#include "game/CContainerSounds_.h"
#include "game/CMemoryStream.h"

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
    : m_unk_0(other.m_unk_0), m_unk_4(other.m_unk_4)
{
}

DEFINED_IN_HEADER(CContainerSounds_::~CContainerSounds_() throw()
{
})

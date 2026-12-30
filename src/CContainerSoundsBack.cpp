#include "std.h"
#include "fwd.h"
#include "game/CContainerSoundsBack.h"
#include "game/CMemoryStream.h"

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

__attribute__((noinline, optnone))
CContainerSoundsBack::CContainerSoundsBack(const CContainerSoundsBack &other)
    : m_unk_0(other.m_unk_0)
    , m_unk_4(other.m_unk_4)
{
}

CContainerSoundsBack::~CContainerSoundsBack()
{
}

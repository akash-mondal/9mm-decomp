#define _GLIBCXX_EXPORT_TEMPLATE
#pragma clang optimize off
#include "game/CContainerHitProperty.h"
#include "game/CMemoryStream.h"
#pragma clang optimize on

#pragma clang optimize off

CContainerHitProperty::CContainerHitProperty()
{
}

__attribute__((noinline, optnone))
CContainerHitProperty::CContainerHitProperty(const CContainerHitProperty &other)
    : m_unk_0(other.m_unk_0)
    , m_unk_4(other.m_unk_4)
    , m_unk_8(other.m_unk_8)
{
}

__attribute__((noinline, optnone))
CContainerHitProperty::~CContainerHitProperty()
{
}

void CContainerHitProperty::Load(CMemoryStream *stream)
{
    m_unk_0 = stream->ReadInt();
    stream->ReadString(m_unk_4);
    stream->ReadString(m_unk_8);
}

CContainerHitProperty &CContainerHitProperty::operator=(const CContainerHitProperty &other)
{
    m_unk_0 = other.m_unk_0;
    m_unk_4 = other.m_unk_4;
    m_unk_8 = other.m_unk_8;
    return *this;
}

#pragma clang optimize on

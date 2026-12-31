// CComponentHealth_ctor.cpp
#include "game/CContainerAnimation.h"
#include "game/CContainerAnimation_.h"
#include "game/CContainerAnimation__.h"
#include "game/CComponentHealth.h"
#include "game/CMemoryStream.h"

void CContainerAnimation::Load(CMemoryStream *stream)
{
    stream->ReadString(m_unk_0);
    m_unk_4 = stream->ReadFloat();
}

CComponentHealth::CComponentHealth() throw()
{
}

#include "game/CContainerTracksAnimatedObject.h"
#include "game/CContainerTrackAnimatedEvent.h"
#include "game/CContainerTracksAnimatedPos.h"
#include "game/CContainerTracksAnimatedRot.h"
#include "game/CContainerTracksAnimatedScale.h"
#include "game/CContainerTrackAnimatedScript.h"
#include "game/CContainerTrackAnimatedScriptEvent.h"
#include "game/CContainerTrackAnimatedSound.h"
#include "game/CContainerTrackAnimatedSoundEvent.h"

CContainerTracksAnimatedObject::CContainerTracksAnimatedObject()
{
}

__attribute__((nothrow))
CContainerTracksAnimatedObject::~CContainerTracksAnimatedObject()
{
}

__attribute__((noinline, optnone))
CContainerTracksAnimatedObject::CContainerTracksAnimatedObject(const CContainerTracksAnimatedObject &other)
    : m_unk_0(other.m_unk_0)
    , m_unk_4(other.m_unk_4)
    , m_unk_10(other.m_unk_10)
    , m_unk_1C(other.m_unk_1C)
    , m_unk_28(other.m_unk_28)
    , m_unk_34(other.m_unk_34)
    , m_unk_40(other.m_unk_40)
{
}

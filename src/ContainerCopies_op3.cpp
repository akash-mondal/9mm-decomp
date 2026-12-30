// Memberwise copies. The original compiler wrote them itself, for the vectors of these types.
#include "game/CContainerGroup.h"
#include "game/CContainerMetaZone.h"
#include "game/CContainerSoundsBack.h"
#include "game/CContainerSoundsFront.h"
#include "game/CContainerTrackAnimatedSoundEvent.h"
#include "game/CContainerTrackPosEvent.h"
#include "game/CContainerTrackRotEvent.h"
#include "game/CContainerTracksAnimatedPos.h"
#include "game/CContainerTracksAnimatedRot.h"

CContainerSoundsFront::CContainerSoundsFront(const CContainerSoundsFront &other)
    : m_unk_0(other.m_unk_0), m_unk_4(other.m_unk_4)
{
}

CContainerSoundsBack::CContainerSoundsBack(const CContainerSoundsBack &other)
    : m_unk_0(other.m_unk_0), m_unk_4(other.m_unk_4)
{
}

CContainerSoundsFront &CContainerSoundsFront::operator=(const CContainerSoundsFront &other)
{
    m_unk_0 = other.m_unk_0;
    m_unk_4 = other.m_unk_4;
    return *this;
}

CContainerSoundsBack &CContainerSoundsBack::operator=(const CContainerSoundsBack &other)
{
    m_unk_0 = other.m_unk_0;
    m_unk_4 = other.m_unk_4;
    return *this;
}

CContainerTracksAnimatedRot &CContainerTracksAnimatedRot::operator=(const CContainerTracksAnimatedRot &other)
{
    m_unk_0 = other.m_unk_0;
    m_unk_4 = other.m_unk_4;
    return *this;
}

CContainerTracksAnimatedRot::CContainerTracksAnimatedRot(const CContainerTracksAnimatedRot &other)
    : m_unk_0(other.m_unk_0), m_unk_4(other.m_unk_4)
{
}

CContainerTrackAnimatedSoundEvent::CContainerTrackAnimatedSoundEvent(const CContainerTrackAnimatedSoundEvent &other)
    : m_unk_0(other.m_unk_0), m_unk_4(other.m_unk_4), m_unk_8(other.m_unk_8), m_unk_C(other.m_unk_C), m_unk_10(other.m_unk_10)
{
}

CContainerTracksAnimatedPos::CContainerTracksAnimatedPos(const CContainerTracksAnimatedPos &other)
    : m_unk_0(other.m_unk_0), m_unk_4(other.m_unk_4)
{
}

CContainerTracksAnimatedPos &CContainerTracksAnimatedPos::operator=(const CContainerTracksAnimatedPos &other)
{
    m_unk_0 = other.m_unk_0;
    m_unk_4 = other.m_unk_4;
    return *this;
}

CContainerTrackAnimatedSoundEvent &CContainerTrackAnimatedSoundEvent::operator=(const CContainerTrackAnimatedSoundEvent &other)
{
    m_unk_0 = other.m_unk_0;
    m_unk_4 = other.m_unk_4;
    m_unk_8 = other.m_unk_8;
    m_unk_C = other.m_unk_C;
    m_unk_10 = other.m_unk_10;
    return *this;
}

CContainerGroup &CContainerGroup::operator=(const CContainerGroup &other)
{
    m_unk_0 = other.m_unk_0;
    m_unk_C = other.m_unk_C;
    return *this;
}

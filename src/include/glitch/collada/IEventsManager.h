#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/IReferenceCounted.h"

namespace glitch { namespace collada {
// size about 0x18 (never allocated alone)
struct IEventsManager : glitch::IReferenceCounted {
    HEADER_INLINE virtual ~IEventsManager() HEADER_EMPTY_BODY // slot +0x00 0x2ba91c
    virtual void onUpdate(int, int) = 0; // slot +0x0C
    virtual void onUpdate(int, int, int, int) = 0; // slot +0x10
    virtual bool getEventTimeFromEventName(const char *) = 0; // slot +0x14

    int m_unk_8; // +0x8
    IComponent *m_component; // +0xC
    int m_unk_10; // +0x10
    const glitch::collada::SEventsTrack *m_eventsTrack; // +0x14
};
}}
SIZE_IS(glitch::collada::IEventsManager, 0x18); // estimated
AT(glitch::collada::IEventsManager, m_unk_8, 0x8);
AT(glitch::collada::IEventsManager, m_eventsTrack, 0x14);

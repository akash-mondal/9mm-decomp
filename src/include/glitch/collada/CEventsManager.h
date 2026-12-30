#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/collada/IEventsManager.h"

namespace glitch { namespace collada {
// size 0x18
struct CEventsManager : glitch::collada::IEventsManager {
    FORCE_INLINE CEventsManager(const glitch::collada::SEventsTrack *track) { m_unk_10 = -1; m_eventsTrack = track; }
    HEADER_INLINE virtual ~CEventsManager(); // slot +0x00 0x2ba92a
    HEADER_INLINE virtual void onUpdate(int, int); // slot +0x0C 0x2b9f38
    HEADER_INLINE virtual void onUpdate(int, int, int, int); // slot +0x10 0x2b9e5a
    HEADER_INLINE virtual int getEventTimeFromEventName(const char *); // slot +0x14 0x2bab70

    HEADER_INLINE int findEntry(int); // 0x2b9b8c
    HEADER_INLINE void dispatchEvents(int, int, int); // 0x2b9dd8
    template<typename M0, int M1> void dispatchEventsEx(int, int, int); // 0x2b9c28
    template<typename T, int FPS> FORCE_INLINE int findEntryEx(int);
    template<typename M0, int M1> int getEventTimeFromEventNameEx(const char *); // 0x2ba9c0
};
}}
SIZE_IS(glitch::collada::CEventsManager, 0x18);

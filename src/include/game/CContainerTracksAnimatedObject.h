#pragma once
#include "std.h"
#include "fwd.h"
#include "game/CContainerTrackAnimatedEvent.h"
#include "game/CContainerTracksAnimatedPos.h"
#include "game/CContainerTracksAnimatedRot.h"
#include "game/CContainerTracksAnimatedScale.h"
#include "game/CContainerTrackAnimatedScript.h"
#include "game/CContainerTrackAnimatedSound.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x4C
struct CContainerTracksAnimatedObject {
    HEADER_INLINE CContainerTracksAnimatedObject(); // 0x897b6
    HEADER_INLINE ~CContainerTracksAnimatedObject() throw() HEADER_EMPTY_BODY // 0x8f398
    HEADER_INLINE CContainerTracksAnimatedObject(const CContainerTracksAnimatedObject &); // 0x90026
    HEADER_INLINE CContainerTracksAnimatedObject &operator=(const CContainerTracksAnimatedObject &); // 0x9113a
    HEADER_INLINE void Load(CMemoryStream *); // 0x919a0

    int m_unk_0; // +0x0
    std::vector<CContainerTrackAnimatedEvent> m_unk_4; // +0x4
    std::vector<CContainerTracksAnimatedPos> m_unk_10; // +0x10
    std::vector<CContainerTracksAnimatedRot> m_unk_1C; // +0x1C
    std::vector<CContainerTracksAnimatedScale> m_unk_28; // +0x28
    std::vector<CContainerTrackAnimatedScript> m_unk_34; // +0x34
    std::vector<CContainerTrackAnimatedSound> m_unk_40; // +0x40
};
SIZE_IS(CContainerTracksAnimatedObject, 0x4C);
AT(CContainerTracksAnimatedObject, m_unk_0, 0x0);
AT(CContainerTracksAnimatedObject, m_unk_1C, 0x1C);
AT(CContainerTracksAnimatedObject, m_unk_40, 0x40);

#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponentBase.h"
#include "game/CContainerTrackCinematicCamera.h"
#include "game/CContainerTrackCinematicScript.h"
#include "game/CContainerTrackCinematicSound.h"
#include "game/CContainerTracksAnimatedObject.h"
#include "game/CContainerTracksGame.h"

// size 0x50
struct CComponentCinematic : IComponentBase {
    HEADER_INLINE virtual ~CComponentCinematic() HEADER_EMPTY_BODY // slot +0x00 0x8fd40

    HEADER_INLINE CComponentCinematic(); // 0x89846
    HEADER_INLINE void Load(CMemoryStream *); // 0x9212e

    int m_unk_4; // +0x4
    bool m_unk_8; // +0x8
    float m_unk_C; // +0xC
    bool m_unk_10; // +0x10
    bool m_unk_11; // +0x11
    unsigned char m_unk_12; // +0x12
    std::vector<CContainerTracksGame> m_unk_14; // +0x14
    std::vector<CContainerTrackCinematicSound> m_unk_20; // +0x20
    std::vector<CContainerTrackCinematicScript> m_unk_2C; // +0x2C
    std::vector<CContainerTrackCinematicCamera> m_unk_38; // +0x38
    std::vector<CContainerTracksAnimatedObject> m_unk_44; // +0x44
};
SIZE_IS(CComponentCinematic, 0x50);
AT(CComponentCinematic, m_unk_4, 0x4);
AT(CComponentCinematic, m_unk_12, 0x12);
AT(CComponentCinematic, m_unk_44, 0x44);

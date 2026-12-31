#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/IReferenceCounted.h"

namespace glitch { namespace scene {
// size about 0x10 (never allocated alone)
struct ITimeController : virtual glitch::IReferenceCounted {
    ITimeController() : m_unk_4(0) {}
    HEADER_INLINE virtual void update(int); // slot +0x00 0x2f0598
    HEADER_INLINE virtual ~ITimeController(); // slot +0x04 0x2f079a

    int m_unk_4; // +0x4
};
}}
SIZE_IS(glitch::scene::ITimeController, 0x10); // estimated
AT(glitch::scene::ITimeController, m_unk_4, 0x4);

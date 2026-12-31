#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/collada/animation_track/CApplicatorInfo.h"

namespace glitch { namespace collada { namespace animation_track {
// size 0xC
struct CMaterialApplicatorInfo : CApplicatorInfo {
    HEADER_IMPLICIT(virtual ~CMaterialApplicatorInfo();) // slot +0x00 0x2f2352
    HEADER_INLINE virtual glitch::collada::animation_track::CMaterialApplicatorInfo *clone() const; // slot +0x08 0x2f2360

    CMaterialApplicatorInfo() : m_unk_4(0), m_unk_8(-1) {}

    const char *m_unk_4; // +0x4
    int m_unk_8; // +0x8
};
}}}
SIZE_IS(glitch::collada::animation_track::CMaterialApplicatorInfo, 0xC);
AT(glitch::collada::animation_track::CMaterialApplicatorInfo, m_unk_4, 0x4);
AT(glitch::collada::animation_track::CMaterialApplicatorInfo, m_unk_8, 0x8);

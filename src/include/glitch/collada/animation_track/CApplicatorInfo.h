#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace collada { namespace animation_track {
// size about 0xC (never allocated alone)
struct CApplicatorInfo {
    virtual ~CApplicatorInfo() {} // slot +0x00
    virtual glitch::collada::animation_track::CApplicatorInfo *clone() const = 0; // slot +0x08

    char pad_4[4]; // +0x4
    unsigned short m_unk_8; // +0x8
    char pad_A[2]; // +0xA
};
}}}
SIZE_IS(glitch::collada::animation_track::CApplicatorInfo, 0xC); // estimated
AT(glitch::collada::animation_track::CApplicatorInfo, m_unk_8, 0x8);

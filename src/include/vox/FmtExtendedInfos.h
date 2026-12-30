#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace vox {
// Extra part of the format chunk of MS ADPCM.
struct FmtExtendedInfos {
    FmtExtendedInfos() : m_size(0), m_samplesPerBlock(0), m_coefficientCount(0) {}

    unsigned short m_size; // +0x0
    short m_samplesPerBlock; // +0x2
    short m_coefficientCount; // +0x4
    short m_coefficients[256][2]; // +0x6
};
}
SIZE_IS(vox::FmtExtendedInfos, 0x406);
AT(vox::FmtExtendedInfos, m_coefficients, 0x6);

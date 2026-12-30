#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IFpsParticleSpinAffector.h"

// size 0x20
struct CFpsParticleSpinAffector : IFpsParticleSpinAffector {
    HEADER_INLINE virtual ~CFpsParticleSpinAffector(); // slot +0x08 0x123cb6
    virtual void affect(unsigned int, unsigned int, CParticleArray &, unsigned int); // slot +0x10 0x123804
    virtual void Serialize(CMemoryStream &); // slot +0x24 0x123798
    virtual int Deserialize(CMemoryStream &); // slot +0x28 0x12373a
    HEADER_INLINE virtual void setMinSpin(int); // slot +0x2C 0x123ace
    HEADER_INLINE virtual void setMaxSpin(int); // slot +0x30 0x123adc
    HEADER_INLINE virtual void setStartTimePercent(float); // slot +0x34 0x123aea
    HEADER_INLINE virtual void setEndTimePercent(float); // slot +0x38 0x123af8
    HEADER_INLINE virtual int getMinSpin() const; // slot +0x3C 0x123b06
    HEADER_INLINE virtual int getMaxSpin() const; // slot +0x40 0x123b12
    HEADER_INLINE virtual float getStartTimePercent() const; // slot +0x44 0x123b1e
    HEADER_INLINE virtual float getEndTimePercent() const; // slot +0x48 0x123b2a

    CFpsParticleSpinAffector(int, int, float, float); // 0x123a2e

    int m_minSpin; // +0x8
    int m_maxSpin; // +0xC
    float m_startTimePercent; // +0x10
    float m_endTimePercent; // +0x14
};
SIZE_IS(CFpsParticleSpinAffector, 0x20);
AT(CFpsParticleSpinAffector, m_minSpin, 0x8);
AT(CFpsParticleSpinAffector, m_endTimePercent, 0x14);

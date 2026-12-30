#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IFpsParticleSpinAffector.h"

// size 0x20
struct CFpsParticleSpinAffector : IFpsParticleSpinAffector {
    virtual void affect(unsigned int, unsigned int, CParticleArray &, unsigned int); // slot +0x10 0x123804
    virtual void Serialize(CMemoryStream &); // slot +0x24 0x123798
    virtual int Deserialize(CMemoryStream &); // slot +0x28 0x12373a
    virtual void setMinSpin(int minSpin) { m_minSpin = minSpin; } // slot +0x2C 0x123ace
    virtual void setMaxSpin(int maxSpin) { m_maxSpin = maxSpin; } // slot +0x30 0x123adc
    virtual void setStartTimePercent(float startTimePercent) { m_startTimePercent = startTimePercent; } // slot +0x34 0x123aea
    virtual void setEndTimePercent(float endTimePercent) { m_endTimePercent = endTimePercent; } // slot +0x38 0x123af8
    virtual int getMinSpin() const { return m_minSpin; } // slot +0x3C 0x123b06
    virtual int getMaxSpin() const { return m_maxSpin; } // slot +0x40 0x123b12
    virtual float getStartTimePercent() const { return m_startTimePercent; } // slot +0x44 0x123b1e
    virtual float getEndTimePercent() const { return m_endTimePercent; } // slot +0x48 0x123b2a

    CFpsParticleSpinAffector(int, int, float, float); // 0x123a2e

    int m_minSpin; // +0x8
    int m_maxSpin; // +0xC
    float m_startTimePercent; // +0x10
    float m_endTimePercent; // +0x14
};
SIZE_IS(CFpsParticleSpinAffector, 0x20);
AT(CFpsParticleSpinAffector, m_minSpin, 0x8);
AT(CFpsParticleSpinAffector, m_endTimePercent, 0x14);

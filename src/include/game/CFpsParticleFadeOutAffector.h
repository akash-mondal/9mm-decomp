#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IFpsParticleFadeOutAffector.h"
#include "glitch/video/SColor.h"

// size 0x1C
struct CFpsParticleFadeOutAffector : IFpsParticleFadeOutAffector {
    HEADER_INLINE virtual ~CFpsParticleFadeOutAffector(); // slot +0x08 0x12209e
    virtual void affect(unsigned int, unsigned int, CParticleArray &, unsigned int); // slot +0x10 0x121cec
    virtual void Serialize(CMemoryStream &); // slot +0x24 0x121c74
    virtual int Deserialize(CMemoryStream &); // slot +0x28 0x121c0c
    HEADER_INLINE virtual void setTargetColor(const glitch::video::SColor &); // slot +0x2C 0x121ece
    HEADER_INLINE virtual void setStartTimePercent(float); // slot +0x30 0x121ede
    HEADER_INLINE virtual void setEndTimePercent(float); // slot +0x34 0x121eec
    HEADER_INLINE virtual const glitch::video::SColor &getTargetColor() const; // slot +0x38 0x121efa
    HEADER_INLINE virtual float getStartTimePercent() const; // slot +0x3C 0x121f06
    HEADER_INLINE virtual float getEndTimePercent() const; // slot +0x40 0x121f12

    CFpsParticleFadeOutAffector(const glitch::video::SColor &, float, float); // 0x121b7a

    glitch::video::SColor m_targetColor; // +0x5
    float m_startTimePercent; // +0xC
    float m_endTimePercent; // +0x10
};
SIZE_IS(CFpsParticleFadeOutAffector, 0x1C);
AT(CFpsParticleFadeOutAffector, m_targetColor, 0x5);
AT(CFpsParticleFadeOutAffector, m_endTimePercent, 0x10);

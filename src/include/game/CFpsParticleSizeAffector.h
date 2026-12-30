#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IFpsParticleSizeAffector.h"

// size 0x24
struct CFpsParticleSizeAffector : IFpsParticleSizeAffector {
    HEADER_INLINE virtual ~CFpsParticleSizeAffector(); // slot +0x08 0x1236ba
    virtual void affect(unsigned int, unsigned int, CParticleArray &, unsigned int); // slot +0x10 0x12319c
    virtual void Serialize(CMemoryStream &); // slot +0x24 0x123122
    virtual int Deserialize(CMemoryStream &); // slot +0x28 0x1230ba
    HEADER_INLINE virtual void setTargetWidth(float); // slot +0x2C 0x1234b8
    HEADER_INLINE virtual void setTargetHeight(float); // slot +0x30 0x1234c6
    HEADER_INLINE virtual void setVariation(int); // slot +0x34 0x1234d4
    HEADER_INLINE virtual void setStartTimePercent(float); // slot +0x38 0x1234e2
    HEADER_INLINE virtual void setEndTimePercent(float); // slot +0x3C 0x1234f0
    HEADER_INLINE virtual float getTargetWidth() const; // slot +0x40 0x1234fe
    HEADER_INLINE virtual float getTargetHeight() const; // slot +0x44 0x12350a
    HEADER_INLINE virtual int getVariation() const; // slot +0x48 0x123516
    HEADER_INLINE virtual float getStartTimePercent() const; // slot +0x4C 0x123522
    HEADER_INLINE virtual float getEndTimePercent() const; // slot +0x50 0x12352e

    CFpsParticleSizeAffector(float, float, unsigned int, float, float); // 0x123412

    float m_targetWidth; // +0x8
    float m_targetHeight; // +0xC
    int m_variation; // +0x10
    float m_startTimePercent; // +0x14
    float m_endTimePercent; // +0x18
};
SIZE_IS(CFpsParticleSizeAffector, 0x24);
AT(CFpsParticleSizeAffector, m_targetWidth, 0x8);
AT(CFpsParticleSizeAffector, m_variation, 0x10);
AT(CFpsParticleSizeAffector, m_endTimePercent, 0x18);

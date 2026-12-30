#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IFpsParticleSizeAffector.h"

// size 0x24
struct CFpsParticleSizeAffector : IFpsParticleSizeAffector {
    virtual void affect(unsigned int, unsigned int, CParticleArray &, unsigned int); // slot +0x10 0x12319c
    virtual void Serialize(CMemoryStream &); // slot +0x24 0x123122
    virtual int Deserialize(CMemoryStream &); // slot +0x28 0x1230ba
    virtual void setTargetWidth(float targetWidth) { m_targetWidth = targetWidth; } // slot +0x2C 0x1234b8
    virtual void setTargetHeight(float targetHeight) { m_targetHeight = targetHeight; } // slot +0x30 0x1234c6
    virtual void setVariation(int variation) { m_variation = variation; } // slot +0x34 0x1234d4
    virtual void setStartTimePercent(float startTimePercent) { m_startTimePercent = startTimePercent; } // slot +0x38 0x1234e2
    virtual void setEndTimePercent(float endTimePercent) { m_endTimePercent = endTimePercent; } // slot +0x3C 0x1234f0
    virtual float getTargetWidth() const { return m_targetWidth; } // slot +0x40 0x1234fe
    virtual float getTargetHeight() const { return m_targetHeight; } // slot +0x44 0x12350a
    virtual int getVariation() const { return m_variation; } // slot +0x48 0x123516
    virtual float getStartTimePercent() const { return m_startTimePercent; } // slot +0x4C 0x123522
    virtual float getEndTimePercent() const { return m_endTimePercent; } // slot +0x50 0x12352e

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

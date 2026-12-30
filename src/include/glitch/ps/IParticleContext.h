#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "glitch/core/vector3d.h"
#include "vox/SAllocator.h"

namespace glitch { namespace ps {
// size about 0x5C (never allocated alone), from glitch::ps::IParticleContext<glitch::ps::SParticle>
template<typename T0> struct IParticleContext {
    typedef typename std::vector<T0, glitch::core::SAllocator<T0> >::iterator ParticleItt;
    virtual ~IParticleContext(); // slot +0x00
    virtual glitch::ps::PRenderData *getRenderData(int) = 0; // slot +0x08
    virtual boost::intrusive_ptr<glitch::video::CVertexStreams> getRenderVertexStreams() = 0; // slot +0x0C
    virtual int getRenderBufferSizeNeeded() const = 0; // slot +0x10
    virtual void setRenderBuffer(void *, unsigned long) = 0; // slot +0x14
    virtual glitch::ps::PSRandom *getPRand() = 0; // slot +0x18
    virtual bool hasColorAnimationTrack() = 0; // slot +0x1C
    virtual const glitch::core::matrix4 *getWorldMatrixPtr() const = 0; // slot +0x20
    virtual void initGenerationModel() = 0; // slot +0x24
    virtual ParticleItt generateParticles() = 0; // slot +0x28
    virtual void initPSizeModel() = 0; // slot +0x2C
    virtual void initPSize(ParticleItt, ParticleItt) = 0; // slot +0x30
    virtual void applyPSize(ParticleItt, ParticleItt) = 0; // slot +0x34
    virtual void initPColorModel() = 0; // slot +0x38
    virtual void initPColor(ParticleItt, ParticleItt) = 0; // slot +0x3C
    virtual void applyPColor(ParticleItt, ParticleItt) = 0; // slot +0x40
    virtual void initPEmitterModel() = 0; // slot +0x44
    virtual void initPPosition(ParticleItt, ParticleItt) = 0; // slot +0x48
    virtual void initPMotionModel() = 0; // slot +0x4C
    virtual void initPMotion(ParticleItt, ParticleItt) = 0; // slot +0x50
    virtual void applyPMotion(ParticleItt, ParticleItt) = 0; // slot +0x54
    virtual int addPForce(glitch::ps::PForce<T0> *) = 0; // slot +0x58
    virtual void removePForce(glitch::ps::PForce<T0> *) = 0; // slot +0x5C
    virtual void removePForce(int) = 0; // slot +0x60
    virtual void initPForcesModel() = 0; // slot +0x64
    virtual void initPForces(ParticleItt, ParticleItt) = 0; // slot +0x68
    virtual void applyPForces(ParticleItt, ParticleItt) = 0; // slot +0x6C
    virtual void initPSpinModel() = 0; // slot +0x70
    virtual void initPSpin(ParticleItt, ParticleItt) = 0; // slot +0x74
    virtual void applyPSpin(ParticleItt, ParticleItt) = 0; // slot +0x78
    virtual void initPLifeModel() = 0; // slot +0x7C
    virtual void initPLife(ParticleItt, ParticleItt) = 0; // slot +0x80
    virtual void applyPLife(ParticleItt, ParticleItt) = 0; // slot +0x84
    virtual void initPRenderDataModel() = 0; // slot +0x88
    virtual void initPRenderData(ParticleItt, ParticleItt) = 0; // slot +0x8C
    virtual void applyPRenderData(ParticleItt, ParticleItt) = 0; // slot +0x90

    HEADER_INLINE IParticleContext(); // 0x2e53f6
    HEADER_INLINE void lockAxis(unsigned int, glitch::core::vector3df); // 0x2d44ee
    void faceCamera() { m_unk_20 = true; m_unk_4[0] = false; m_unk_4[1] = true; }
    HEADER_INLINE unsigned int hashString(const char *); // 0x2df954
    HEADER_INLINE void *getParameter(const char *); // 0x2e1870
    template<typename M0> void registerPParameter(M0 &, const char *); // 0x2dffca
    template<typename M0> void setParameter(const char *, M0); // 0x2e1636

    bool m_unk_4[2]; // +0x4, which axis is locked
    glitch::core::vector3df m_unk_8[2]; // +0x8, the locked axes
    bool m_unk_20; // +0x20
    bool m_unk_21; // +0x21
    std::vector<T0, glitch::core::SAllocator<T0> > m_unk_24; // +0x24
    std::map<unsigned long, void *, std::less<unsigned long>, glitch::core::SAllocator<std::pair<const unsigned long, void *> > > m_unk_30; // +0x30
    float m_unk_48; // +0x48
    float m_unk_4C; // +0x4C
    float m_unk_50; // +0x50
    bool m_unk_54; // +0x54
    glitch::collada::SAnimationData *m_animationData; // +0x58
};
}}

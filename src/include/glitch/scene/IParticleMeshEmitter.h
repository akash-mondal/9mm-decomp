#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/scene/IParticleEmitter.h"

namespace glitch { namespace scene {
// size about 0xC (never allocated alone)
struct IParticleMeshEmitter : glitch::scene::IParticleEmitter {
    HEADER_INLINE virtual ~IParticleMeshEmitter(); // slot +0x08 0x345df0
    HEADER_INLINE virtual int getType() const; // slot +0x40 0x345c06
    virtual void setMesh(const boost::intrusive_ptr<const glitch::scene::IMesh> &) = 0; // slot +0x44
    virtual void setUseNormalDirection(bool = true) = 0; // slot +0x48
    virtual void setNormalDirectionModifier(float) = 0; // slot +0x4C
    virtual void setEveryMeshVertex(bool = true) = 0; // slot +0x50
    virtual const boost::intrusive_ptr<const glitch::scene::IMesh> &getMesh() const = 0; // slot +0x54
    virtual bool isUsingNormalDirection() const = 0; // slot +0x58
    virtual float getNormalDirectionModifier() const = 0; // slot +0x5C
    virtual bool getEveryMeshVertex() const = 0; // slot +0x60
};
}}
SIZE_IS(glitch::scene::IParticleMeshEmitter, 0xC); // estimated

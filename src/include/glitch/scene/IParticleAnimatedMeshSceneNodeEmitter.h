#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/scene/IParticleEmitter.h"

namespace glitch { namespace scene {
// size about 0xC (never allocated alone)
struct IParticleAnimatedMeshSceneNodeEmitter : glitch::scene::IParticleEmitter {
    HEADER_INLINE virtual ~IParticleAnimatedMeshSceneNodeEmitter(); // slot +0x08 0x343262
    HEADER_INLINE virtual int getType() const; // slot +0x40 0x3430a8
    virtual void setAnimatedMeshSceneNode(glitch::scene::IAnimatedMeshSceneNode *) = 0; // slot +0x44
    virtual void setUseNormalDirection(bool = true) = 0; // slot +0x48
    virtual void setNormalDirectionModifier(float) = 0; // slot +0x4C
    virtual void setEveryMeshVertex(bool = true) = 0; // slot +0x50
    virtual glitch::scene::IAnimatedMeshSceneNode *getAnimatedMeshSceneNode() const = 0; // slot +0x54
    virtual bool isUsingNormalDirection() const = 0; // slot +0x58
    virtual float getNormalDirectionModifier() const = 0; // slot +0x5C
    virtual bool getEveryMeshVertex() const = 0; // slot +0x60
};
}}
SIZE_IS(glitch::scene::IParticleAnimatedMeshSceneNodeEmitter, 0xC); // estimated

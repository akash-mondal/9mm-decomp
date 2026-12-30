#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/scene/ISceneNode.h"

namespace glitch { namespace scene {
// size about 0x120 (never allocated alone)
struct IAnimatedMeshSceneNode : glitch::scene::ISceneNode {
    HEADER_INLINE virtual ~IAnimatedMeshSceneNode(); // slot +0x08 0x334976
    virtual glitch::scene::ISceneNode *clone() = 0; // slot +0xC0
    virtual void setCurrentFrame(float) = 0; // slot +0xF4
    virtual bool setFrameLoop(int, int) = 0; // slot +0xF8
    virtual void setAnimationSpeed(float) = 0; // slot +0xFC
    virtual glitch::scene::CShadowVolumeSceneNode *addShadowVolumeSceneNode(const boost::intrusive_ptr<const glitch::scene::IMesh> & = 0, int = -1, bool = true, float = 10000.0f) = 0; // slot +0x100
    virtual float getFrameNr() const = 0; // slot +0x104
    virtual int getStartFrame() const = 0; // slot +0x108
    virtual int getEndFrame() const = 0; // slot +0x10C
    virtual void setLoopMode(bool) = 0; // slot +0x110
    virtual void setAnimationEndCallback(glitch::scene::IAnimationEndCallBack * = 0) = 0; // slot +0x114
    virtual void setMesh(const boost::intrusive_ptr<glitch::scene::IAnimatedMesh> &) = 0; // slot +0x118
    virtual boost::intrusive_ptr<glitch::scene::IAnimatedMesh> getMesh() const = 0; // slot +0x11C
    virtual void setRenderFromIdentity(bool) = 0; // slot +0x120

    HEADER_INLINE IAnimatedMeshSceneNode(int, const glitch::core::vector3df &, const glitch::core::quaternion &, const glitch::core::vector3df &); // 0x3346ee
};
}}
SIZE_IS(glitch::scene::IAnimatedMeshSceneNode, 0x120); // estimated

#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/IEventReceiver.h"
#include "glitch/scene/ISceneNode.h"

namespace glitch { namespace scene {
// size about 0x128 (never allocated alone)
struct ICameraSceneNode : glitch::scene::ISceneNode, glitch::IEventReceiver {
    HEADER_INLINE virtual ~ICameraSceneNode() HEADER_EMPTY_BODY // slot +0x08 0x11a1fe
    virtual void setProjectionMatrix(const glitch::core::matrix4 &, bool = false) = 0; // slot +0xF4
    virtual const glitch::core::matrix4 &getProjectionMatrix() const = 0; // slot +0xF8
    virtual const glitch::core::matrix4 &getViewMatrix() const = 0; // slot +0xFC
    virtual bool onEvent(const glitch::SEvent &) = 0; // slot +0x100
    virtual void setTarget(const glitch::core::vector3df &) = 0; // slot +0x104
    virtual const glitch::core::vector3df &getTarget() const = 0; // slot +0x108
    HEADER_INLINE virtual glitch::scene::ISceneNode *getTargetNode() const; // slot +0x10C 0x11a056
    HEADER_INLINE virtual bool getTargetNode(); // slot +0x110 0x11a05e
    virtual void setUpVector(const glitch::core::vector3df &) = 0; // slot +0x114
    virtual const glitch::core::vector3df &getUpVector() const = 0; // slot +0x118
    virtual float getNearValue() const = 0; // slot +0x11C
    virtual float getFarValue() const = 0; // slot +0x120
    virtual float getAspectRatio() const = 0; // slot +0x124
    virtual float getFOV() const = 0; // slot +0x128
    virtual bool getFarToInifinity() = 0; // slot +0x12C
    virtual void setNearValue(float) = 0; // slot +0x130
    virtual void setFarValue(float) = 0; // slot +0x134
    virtual void setAspectRatio(float) = 0; // slot +0x138
    virtual void setFOV(float) = 0; // slot +0x13C
    virtual void setFarToInifinity(bool) = 0; // slot +0x140
    virtual const glitch::scene::SViewFrustum &getViewFrustum() const = 0; // slot +0x144
    virtual void setInputReceiverEnabled(bool) = 0; // slot +0x148
    virtual bool isInputReceiverEnabled() const = 0; // slot +0x14C
    HEADER_INLINE virtual bool isOrthogonal() const; // slot +0x150 0x11a066

    HEADER_INLINE ICameraSceneNode(int, const glitch::core::vector3df &, const glitch::core::vector3df &, const glitch::core::vector3df &); // 0x33cc98

    bool m_isOrthogonal; // +0x11C
    char pad_11D[3]; // +0x11D
};
}}
SIZE_IS(glitch::scene::ICameraSceneNode, 0x128); // estimated
AT(glitch::scene::ICameraSceneNode, m_isOrthogonal, 0x11C);

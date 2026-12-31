#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/vector3d.h"
#include "glitch/scene/ICameraSceneNode.h"
#include "glitch/scene/SViewFrustum.h"

namespace glitch { namespace scene {
// size 0x374
struct CCameraSceneNode : glitch::scene::ICameraSceneNode {
    virtual void serializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions * = 0) const; // slot +0x00 0x33c026
    virtual void deserializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions * = 0); // slot +0x04 0x33c63a
    HEADER_INLINE virtual ~CCameraSceneNode() HEADER_EMPTY_BODY // slot +0x08 0x2b6c4c
    virtual bool onRegisterSceneNode(); // slot +0x10 0x33c8b2
    virtual void render(void *); // slot +0x1C 0x33c3ba
    virtual const glitch::core::aabbox3df &getBoundingBox() const; // slot +0x30 0x33bfe4
    virtual void remove(); // slot +0x68 0x33c412
    virtual glitch::scene::E_SCENE_NODE_TYPE getType() const; // slot +0xBC 0x33be84
    virtual void onChangedSceneManager(); // slot +0xF0 0x33c928
    virtual void setProjectionMatrix(const glitch::core::matrix4 &, bool = false); // slot +0xF4 0x33c120
    virtual const glitch::core::matrix4 &getProjectionMatrix() const; // slot +0xF8 0x33beb0
    virtual const glitch::core::matrix4 &getViewMatrix() const; // slot +0xFC 0x33bebe
    virtual bool onEvent(const glitch::SEvent &); // slot +0x100 0x33c458
    virtual void setTarget(const glitch::core::vector3df &); // slot +0x104 0x33c000
    virtual const glitch::core::vector3df &getTarget() const; // slot +0x108 0x33becc
    virtual void setUpVector(const glitch::core::vector3df &); // slot +0x114 0x33c394
    virtual const glitch::core::vector3df &getUpVector() const; // slot +0x118 0x33beda
    virtual float getNearValue() const; // slot +0x11C 0x33bee8
    virtual float getFarValue() const; // slot +0x120 0x33bef6
    virtual float getAspectRatio() const; // slot +0x124 0x33bf04
    virtual float getFOV() const; // slot +0x128 0x33bf12
    virtual bool getFarToInifinity(); // slot +0x12C 0x33bf20
    virtual void setNearValue(float); // slot +0x130 0x33bf30
    virtual void setFarValue(float); // slot +0x134 0x33bf4e
    virtual void setAspectRatio(float); // slot +0x138 0x33bf6c
    virtual void setFOV(float); // slot +0x13C 0x33bf8a
    virtual void setFarToInifinity(bool); // slot +0x140 0x33bfc6
    virtual const glitch::scene::SViewFrustum &getViewFrustum() const; // slot +0x144 0x33bff2
    virtual void setInputReceiverEnabled(bool); // slot +0x148 0x33be8e
    virtual bool isInputReceiverEnabled() const; // slot +0x14C 0x33bea0
    virtual void setMAG(float); // slot +0x154 0x33bfa8
    virtual void recalculateProjectionMatrix(); // slot +0x158 0x33c16a

    CCameraSceneNode(int, const glitch::core::vector3df &, const glitch::core::vector3df &, bool); // 0x33c270
    void recalculateViewArea(); // 0x33c5e6
    void recalculateMatrices(); // 0x33c762

    glitch::core::vector3df m_target; // +0x120
    glitch::core::vector3df m_upVector; // +0x12C
    float m_unk_138; // +0x138
    float m_fov; // +0x13C
    float m_aspectRatio; // +0x140
    float m_nearValue; // +0x144
    float m_farValue; // +0x148
    bool m_farToInifinity; // +0x14C
    bool m_isInputReceiverEnabled; // +0x14D
    glitch::scene::SViewFrustum m_viewFrustum; // +0x150
};
}}
SIZE_IS(glitch::scene::CCameraSceneNode, 0x374);
AT(glitch::scene::CCameraSceneNode, m_target, 0x120);
AT(glitch::scene::CCameraSceneNode, m_nearValue, 0x144);
AT(glitch::scene::CCameraSceneNode, m_viewFrustum, 0x150);

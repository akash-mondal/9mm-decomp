#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/position2d.h"
#include "glitch/core/vector3d.h"
#include "glitch/scene/ISceneNodeAnimatorCameraMaya.h"

namespace glitch { namespace scene {
// size 0x80
struct CSceneNodeAnimatorCameraMaya : glitch::scene::ISceneNodeAnimatorCameraMaya {
    virtual ~CSceneNodeAnimatorCameraMaya(); // slot +0x08 0x358118
    virtual void animateNode(glitch::scene::ISceneNode *, unsigned int); // slot +0x10 0x3578fa
    virtual glitch::scene::ISceneNodeAnimator *createClone(); // slot +0x18 0x3578ae
    HEADER_INLINE virtual bool isEventReceiverEnabled() const; // slot +0x1C 0x358162
    virtual bool onEvent(const glitch::SEvent &); // slot +0x20 0x357722
    HEADER_INLINE virtual glitch::scene::E_SCENE_NODE_ANIMATOR_TYPE getType() const; // slot +0x24 0x35816c
    virtual float getMoveSpeed() const; // slot +0x54 0x357700
    virtual void setMoveSpeed(float); // slot +0x58 0x3576d8
    virtual float getRotateSpeed() const; // slot +0x5C 0x3576f4
    virtual void setRotateSpeed(float); // slot +0x60 0x3576ca
    virtual float getZoomSpeed() const; // slot +0x64 0x35770c
    virtual void setZoomSpeed(float); // slot +0x68 0x3576e6

    CSceneNodeAnimatorCameraMaya(glitch::gui::ICursorControl *, float = -1500.0f, float = 200.0f, float = 1500.0f); // 0x3577ae
    bool isMouseKeyDown(int key); // only inlined in the original
    void allKeysUp(); // only inlined in the original

    bool m_unk_C[3]; // +0xC
    glitch::gui::ICursorControl *m_cursorControl; // +0x10
    glitch::core::vector3df m_unk_14; // +0x14
    bool m_unk_20; // +0x20
    bool m_unk_21; // +0x21
    bool m_unk_22; // +0x22
    bool m_unk_23; // +0x23
    float m_zoomSpeed; // +0x24
    float m_rotateSpeed; // +0x28
    float m_moveSpeed; // +0x2C
    glitch::core::position2d<float> m_unk_30; // +0x30
    glitch::core::position2d<float> m_unk_38; // +0x38
    glitch::core::position2d<float> m_unk_40; // +0x40
    float m_unk_48; // +0x48
    float m_unk_4C; // +0x4C
    float m_unk_50; // +0x50
    glitch::core::vector3df m_unk_54; // +0x54
    float m_unk_60; // +0x60
    float m_unk_64; // +0x64
    float m_unk_68; // +0x68
    glitch::scene::ICameraSceneNode *m_sceneNode; // +0x6C
    glitch::core::position2d<float> m_unk_70; // +0x70
};
}}
SIZE_IS(glitch::scene::CSceneNodeAnimatorCameraMaya, 0x80);
AT(glitch::scene::CSceneNodeAnimatorCameraMaya, m_unk_C, 0xC);
AT(glitch::scene::CSceneNodeAnimatorCameraMaya, m_unk_38, 0x38);
AT(glitch::scene::CSceneNodeAnimatorCameraMaya, m_unk_70, 0x70);

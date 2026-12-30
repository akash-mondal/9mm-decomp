#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/scene/ISceneNodeAnimatorCameraFPS.h"

namespace glitch { namespace scene {
// size 0x64
struct CSceneNodeAnimatorCameraFPS : glitch::scene::ISceneNodeAnimatorCameraFPS {
    struct SCamKeyMap;
    // size about 0x8 (never allocated alone)
    struct SCamKeyMap {

        int m_unk_0; // +0x0
        int m_unk_4; // +0x4
    };
    virtual ~CSceneNodeAnimatorCameraFPS(); // slot +0x08 0x3573c2
    virtual void animateNode(glitch::scene::ISceneNode *, unsigned int); // slot +0x10 0x356b34
    virtual glitch::scene::ISceneNodeAnimator *createClone(); // slot +0x18 0x356acc
    HEADER_INLINE virtual bool isEventReceiverEnabled() const; // slot +0x1C 0x357418
    virtual bool onEvent(const glitch::SEvent &); // slot +0x20 0x35684c
    HEADER_INLINE virtual glitch::scene::E_SCENE_NODE_ANIMATOR_TYPE getType() const; // slot +0x24 0x357422
    virtual float getMoveSpeed() const; // slot +0x54 0x356780
    virtual void setMoveSpeed(float); // slot +0x58 0x356766
    virtual float getRotateSpeed() const; // slot +0x5C 0x356774
    virtual void setRotateSpeed(float); // slot +0x60 0x356758
    virtual void setKeyMap(glitch::SKeyMap *, unsigned int); // slot +0x64 0x35679e
    virtual void setVerticalMovement(bool); // slot +0x68 0x35678c

    CSceneNodeAnimatorCameraFPS(glitch::gui::ICursorControl *, float, float, float, glitch::SKeyMap *, unsigned int, bool); // 0x356928

    glitch::gui::ICursorControl *m_cursorControl; // +0xC
    float m_unk_10; // +0x10
    float m_moveSpeed; // +0x14
    float m_rotateSpeed; // +0x18
    float m_unk_1C; // +0x1C
    unsigned int m_unk_20; // +0x20
    float m_unk_24; // +0x24
    float m_unk_28; // +0x28
    float m_unk_2C; // +0x2C
    std::vector<glitch::scene::CSceneNodeAnimatorCameraFPS::SCamKeyMap, glitch::core::SAllocator<glitch::scene::CSceneNodeAnimatorCameraFPS::SCamKeyMap> > m_unk_30; // +0x30
    float m_unk_3C; // +0x3C
    float m_unk_40; // +0x40
    float m_unk_44; // +0x44
    float m_unk_48; // +0x48
    bool m_unk_4C[8]; // +0x4C
    glitch::SKeyMap *m_keyMap; // +0x54
    unsigned int m_unk_58; // +0x58
};
}}
SIZE_IS(glitch::scene::CSceneNodeAnimatorCameraFPS, 0x64);
AT(glitch::scene::CSceneNodeAnimatorCameraFPS, m_cursorControl, 0xC);
AT(glitch::scene::CSceneNodeAnimatorCameraFPS, m_unk_2C, 0x2C);
AT(glitch::scene::CSceneNodeAnimatorCameraFPS, m_unk_58, 0x58);
SIZE_IS(glitch::scene::CSceneNodeAnimatorCameraFPS::SCamKeyMap, 0x8); // estimated
AT(glitch::scene::CSceneNodeAnimatorCameraFPS::SCamKeyMap, m_unk_0, 0x0);
AT(glitch::scene::CSceneNodeAnimatorCameraFPS::SCamKeyMap, m_unk_4, 0x4);

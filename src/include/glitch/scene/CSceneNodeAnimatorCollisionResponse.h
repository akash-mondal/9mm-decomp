#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/triangle3d.h"
#include "glitch/core/vector3d.h"
#include "glitch/scene/ISceneNodeAnimatorCollisionResponse.h"

namespace glitch { namespace scene {
// size 0x84
struct CSceneNodeAnimatorCollisionResponse : glitch::scene::ISceneNodeAnimatorCollisionResponse {
    virtual void serializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions * = 0) const; // slot +0x00 0x3582c4
    virtual void deserializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions * = 0); // slot +0x04 0x3583f2
    virtual ~CSceneNodeAnimatorCollisionResponse(); // slot +0x08 0x358ad2
    virtual void animateNode(glitch::scene::ISceneNode *, unsigned int); // slot +0x10 0x358562
    virtual glitch::scene::ISceneNodeAnimator *createClone(); // slot +0x18 0x3589be
    HEADER_INLINE virtual glitch::scene::E_SCENE_NODE_ANIMATOR_TYPE getType() const; // slot +0x24 0x358b1c
    virtual bool isFalling() const; // slot +0x54 0x358292
    virtual void setEllipsoidRadius(const glitch::core::vector3df &); // slot +0x58 0x3583d6
    virtual glitch::core::vector3df getEllipsoidRadius() const; // slot +0x5C 0x358502
    virtual void setGravity(const glitch::core::vector3df &); // slot +0x60 0x358362
    virtual glitch::core::vector3df getGravity() const; // slot +0x64 0x3584e4
    virtual void setEllipsoidTranslation(const glitch::core::vector3df &); // slot +0x68 0x3584aa
    virtual glitch::core::vector3df getEllipsoidTranslation() const; // slot +0x6C 0x3584c6
    virtual void setWorld(glitch::scene::ITriangleSelector *); // slot +0x70 0x358520
    virtual glitch::scene::ITriangleSelector *getWorld() const; // slot +0x74 0x3582b8
    virtual void setSlidingSpeed(float); // slot +0x78 0x35829e
    virtual float getSlidingSpeed() const; // slot +0x7C 0x3582ac

    CSceneNodeAnimatorCollisionResponse(glitch::scene::CSceneManager *, glitch::scene::ITriangleSelector *, glitch::scene::ISceneNode *, const glitch::core::vector3df & = core::vector3df(30,60,30), const glitch::core::vector3df & = core::vector3df(0,-100.0f,0), const glitch::core::vector3df & = core::vector3df(0,0,0), float = 0.0005f); // 0x358880
    void setNode(glitch::scene::ISceneNode *); // 0x35837e

    glitch::core::vector3df m_unk_C; // +0xC
    glitch::core::vector3df m_ellipsoidRadius; // +0x18
    glitch::core::vector3df m_gravity; // +0x24
    glitch::core::vector3df m_ellipsoidTranslation; // +0x30
    glitch::scene::ITriangleSelector *m_world; // +0x3C
    glitch::scene::ISceneNode *m_sceneNode; // +0x40
    glitch::scene::CSceneManager *m_sceneManager; // +0x44
    unsigned int m_unk_48; // +0x48
    unsigned int m_unk_4C; // +0x4C
    float m_slidingSpeed; // +0x50
    bool m_isFalling; // +0x54
    bool m_unk_55; // +0x55
    bool m_animateCameraTarget; // +0x56
    glitch::core::triangle3df m_unk_58; // +0x58
};
}}
SIZE_IS(glitch::scene::CSceneNodeAnimatorCollisionResponse, 0x84);
AT(glitch::scene::CSceneNodeAnimatorCollisionResponse, m_unk_C, 0xC);
AT(glitch::scene::CSceneNodeAnimatorCollisionResponse, m_isFalling, 0x54);
AT(glitch::scene::CSceneNodeAnimatorCollisionResponse, m_unk_58, 0x58);

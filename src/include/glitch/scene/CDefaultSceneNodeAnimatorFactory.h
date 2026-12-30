#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/scene/ISceneNodeAnimatorFactory.h"
#include "glitch/scene/CSceneNodeAnimatorCameraMaya.h"

namespace glitch { namespace scene {
// size 0x10
struct CDefaultSceneNodeAnimatorFactory : glitch::scene::ISceneNodeAnimatorFactory {
    virtual ~CDefaultSceneNodeAnimatorFactory(); // slot +0x00 0x33d5c4
    virtual glitch::scene::CSceneNodeAnimatorCameraMaya *createSceneNodeAnimator(glitch::scene::E_SCENE_NODE_ANIMATOR_TYPE, glitch::scene::ISceneNode *); // slot +0x0C 0x33d5ec
    virtual glitch::scene::ISceneNodeAnimator *createSceneNodeAnimator(const char *, glitch::scene::ISceneNode *); // slot +0x10 0x33d9ac
    virtual unsigned int getCreatableSceneNodeAnimatorTypeCount() const; // slot +0x14 0x33d54e
    virtual glitch::scene::E_SCENE_NODE_ANIMATOR_TYPE getCreateableSceneNodeAnimatorType(unsigned int) const; // slot +0x18 0x33d558
    virtual const char *getCreateableSceneNodeAnimatorTypeName(unsigned int) const; // slot +0x1C 0x33d56c
    virtual const char *getCreateableSceneNodeAnimatorTypeName(glitch::scene::E_SCENE_NODE_ANIMATOR_TYPE) const; // slot +0x20 0x33d582

    CDefaultSceneNodeAnimatorFactory(glitch::scene::CSceneManager *, glitch::gui::ICursorControl *); // 0x33d984
    E_SCENE_NODE_ANIMATOR_TYPE getTypeFromName(const char * name) const; // only inlined in the original

    glitch::scene::CSceneManager *m_sceneManager; // +0x8
    glitch::gui::ICursorControl *m_cursorControl; // +0xC
};
}}
SIZE_IS(glitch::scene::CDefaultSceneNodeAnimatorFactory, 0x10);
AT(glitch::scene::CDefaultSceneNodeAnimatorFactory, m_sceneManager, 0x8);
AT(glitch::scene::CDefaultSceneNodeAnimatorFactory, m_cursorControl, 0xC);

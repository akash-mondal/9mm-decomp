#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/scene/CDefaultSceneNodeFactory.h"

namespace glitch { namespace scene {
// size 0x20
struct CCustomSceneNodeFactory : glitch::scene::CDefaultSceneNodeFactory {
    HEADER_INLINE virtual ~CCustomSceneNodeFactory(); // slot +0x00 0x3f3a8
    virtual glitch::scene::CCameraSceneNode *addSceneNode(glitch::scene::E_SCENE_NODE_TYPE, glitch::scene::ISceneNode *); // slot +0x0C 0x3f298

    CCustomSceneNodeFactory(glitch::scene::CSceneManager *, glitch::gui::ICursorControl *, const boost::intrusive_ptr<glitch::io::IFileSystem> &); // 0x3f2a2
};
}}
SIZE_IS(glitch::scene::CCustomSceneNodeFactory, 0x20);

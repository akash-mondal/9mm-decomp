#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/scene/CCameraSceneNode.h"

namespace glitch { namespace collada {
// size 0x388
struct CCameraSceneNode : glitch::scene::CCameraSceneNode {
    virtual ~CCameraSceneNode(); // slot +0x08 0x2b6bb8
    virtual bool onRegisterSceneNode(); // slot +0x10 0x2b64c8
    virtual char *getUID() const; // slot +0x54 0x2b64b8
    virtual glitch::scene::E_SCENE_NODE_TYPE getType() const; // slot +0xBC 0x2b64ae
    HEADER_INLINE virtual glitch::scene::ISceneNode *getTargetNode() const; // slot +0x10C 0x11a076

    CCameraSceneNode(const glitch::collada::CColladaDatabase &, glitch::collada::SCamera &); // 0x2b664a
    HEADER_INLINE void attach(glitch::scene::ISceneNode *); // 0x2ea616

    char pad_36C[8]; // +0x36C
    glitch::collada::CColladaFactory *m_colladaFactory; // +0x374
    glitch::scene::ISceneNode *m_targetNode; // +0x378
    glitch::collada::SCamera *m_camera; // +0x37C
};
}}
SIZE_IS(glitch::collada::CCameraSceneNode, 0x388);
AT(glitch::collada::CCameraSceneNode, m_colladaFactory, 0x374);
AT(glitch::collada::CCameraSceneNode, m_camera, 0x37C);

#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/scene/CEmptySceneNode.h"

namespace glitch { namespace collada {
// size 0x148
struct CSceneNode : glitch::scene::CEmptySceneNode {
    HEADER_INLINE virtual ~CSceneNode(); // slot +0x08 0x2ea898
    virtual char *getUID() const; // slot +0x54 0x2ea958
    virtual int getScopeID() const; // slot +0x58 0x2ea926
    virtual int getUserProperty() const; // slot +0xA8 0x2ea940
    virtual bool getUserPropertyStr() const; // slot +0xAC 0x2eaa84
    virtual glitch::scene::E_SCENE_NODE_TYPE getType() const; // slot +0xBC 0x2ea91c
    virtual void resetTransform(bool); // slot +0xE0 0x2eaaa4
    virtual void computeBoundingBox(); // slot +0xF4 0x2eab86

    CSceneNode(const glitch::collada::CColladaDatabase &, glitch::collada::SNode *); // 0x2ea972

    char pad_130[8]; // +0x130
    glitch::collada::CColladaFactory *m_colladaFactory; // +0x138
    glitch::collada::SNode *m_node; // +0x13C
};
}}
SIZE_IS(glitch::collada::CSceneNode, 0x148);
AT(glitch::collada::CSceneNode, m_colladaFactory, 0x138);
AT(glitch::collada::CSceneNode, m_node, 0x13C);

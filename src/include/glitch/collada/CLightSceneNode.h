#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/scene/CLightSceneNode.h"

namespace glitch { namespace collada {
// size 0x154
struct CLightSceneNode : glitch::scene::CLightSceneNode {
    HEADER_INLINE virtual ~CLightSceneNode(); // slot +0x08 0x2d8994
    virtual char *getUID() const; // slot +0x54 0x2d86a2

    CLightSceneNode(const glitch::collada::CColladaDatabase &, glitch::collada::SLight &); // 0x2d86b2

    char pad_13C[8]; // +0x13C
    glitch::collada::CColladaFactory *m_colladaFactory; // +0x144
    glitch::collada::SLight *m_light; // +0x148
};
}}
SIZE_IS(glitch::collada::CLightSceneNode, 0x154);
AT(glitch::collada::CLightSceneNode, m_colladaFactory, 0x144);
AT(glitch::collada::CLightSceneNode, m_light, 0x148);

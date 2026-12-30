#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/collada/CColladaDatabase.h"
#include "glitch/scene/ISceneNode.h"

namespace glitch { namespace collada { namespace particle_system {
// size about 0x130 (never allocated alone)
struct CForceSceneNode : glitch::scene::ISceneNode {
    HEADER_INLINE virtual ~CForceSceneNode(); // slot +0x08 0x2d63dc
    HEADER_INLINE virtual void render(void *); // slot +0x1C 0x2d3ee8
    HEADER_INLINE virtual const glitch::core::aabbox3df &getBoundingBox() const; // slot +0x30 0x2d4858
    HEADER_INLINE virtual glitch::scene::E_SCENE_NODE_TYPE getType() const; // slot +0xBC 0x2d3ede
    HEADER_INLINE virtual void bind(glitch::collada::CParticleSystemSceneNode *); // slot +0xF4 0x2d3ed2
    HEADER_INLINE virtual void bind(glitch::collada::CGlitchNewParticleSystemSceneNode *); // slot +0xF8 0x2d3ed8

    HEADER_INLINE CForceSceneNode(const glitch::collada::CColladaDatabase &, const glitch::collada::SForce &); // 0x2d48b2

    int m_unk_118; // +0x118
    glitch::collada::CColladaDatabase m_colladaDatabase; // +0x11C
    const glitch::collada::SForce *m_force; // +0x124
};
}}}
SIZE_IS(glitch::collada::particle_system::CForceSceneNode, 0x130); // estimated
AT(glitch::collada::particle_system::CForceSceneNode, m_unk_118, 0x118);
AT(glitch::collada::particle_system::CForceSceneNode, m_force, 0x124);

#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/collada/particle_system/CForceSceneNode.h"
#include "glitch/ps/PGravity.h"

namespace glitch { namespace collada { namespace particle_system {
// size 0x140
struct CGravityForceSceneNode : glitch::collada::particle_system::CForceSceneNode {
    HEADER_INLINE virtual void serializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *) const; // slot +0x00 0x2d4120
    HEADER_INLINE virtual void deserializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *); // slot +0x04 0x2d435a
    HEADER_INLINE virtual ~CGravityForceSceneNode(); // slot +0x08 0x2d6560
    HEADER_INLINE virtual void bind(glitch::collada::CParticleSystemSceneNode *); // slot +0xF4 0x2d4edc
    HEADER_INLINE virtual void bind(glitch::collada::CGlitchNewParticleSystemSceneNode *); // slot +0xF8 0x2d4e98

    HEADER_INLINE CGravityForceSceneNode(const glitch::collada::CColladaDatabase &, const glitch::collada::SForce &); // 0x2d4a22

    glitch::ps::PGravity::parameters_type m_parameters_type; // +0x128
    float m_strength; // +0x12C
    float m_decay; // +0x130
    int m_type; // +0x134
};
}}}
SIZE_IS(glitch::collada::particle_system::CGravityForceSceneNode, 0x140);
AT(glitch::collada::particle_system::CGravityForceSceneNode, m_parameters_type, 0x128);
AT(glitch::collada::particle_system::CGravityForceSceneNode, m_type, 0x134);

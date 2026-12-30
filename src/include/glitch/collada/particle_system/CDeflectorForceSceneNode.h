#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/collada/particle_system/CForceSceneNode.h"
#include "glitch/ps/PDeflector.h"

namespace glitch { namespace collada { namespace particle_system {
// size 0x150
struct CDeflectorForceSceneNode : glitch::collada::particle_system::CForceSceneNode {
    HEADER_INLINE virtual void serializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *) const; // slot +0x00 0x2d41ae
    HEADER_INLINE virtual void deserializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *); // slot +0x04 0x2d43b4
    HEADER_INLINE virtual ~CDeflectorForceSceneNode(); // slot +0x08 0x2d64a0
    HEADER_INLINE virtual void bind(glitch::collada::CParticleSystemSceneNode *); // slot +0xF4 0x2d4efe
    HEADER_INLINE virtual void bind(glitch::collada::CGlitchNewParticleSystemSceneNode *); // slot +0xF8 0x2d47c6

    HEADER_INLINE CDeflectorForceSceneNode(const glitch::collada::CColladaDatabase &, const glitch::collada::SForce &); // 0x2d4ab8

    glitch::ps::PDeflector::Parameters m_parameters; // +0x128
};
}}}
SIZE_IS(glitch::collada::particle_system::CDeflectorForceSceneNode, 0x150);

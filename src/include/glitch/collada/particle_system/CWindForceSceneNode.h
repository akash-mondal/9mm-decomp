#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/collada/particle_system/CForceSceneNode.h"

namespace glitch { namespace collada { namespace particle_system {
// size 0x14C
struct CWindForceSceneNode : glitch::collada::particle_system::CForceSceneNode {
    HEADER_INLINE virtual void serializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *) const; // slot +0x00 0x2d404e
    HEADER_INLINE virtual void deserializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *); // slot +0x04 0x2d42c4
    HEADER_INLINE virtual ~CWindForceSceneNode(); // slot +0x08 0x2d6620
    HEADER_INLINE virtual void bind(glitch::collada::CParticleSystemSceneNode *); // slot +0xF4 0x2d4eba
    HEADER_INLINE virtual void bind(glitch::collada::CGlitchNewParticleSystemSceneNode *); // slot +0xF8 0x2d4e76

    HEADER_INLINE CWindForceSceneNode(const glitch::collada::CColladaDatabase &, const glitch::collada::SForce &); // 0x2d4968

    const glitch::core::matrix4 *m_unk_128; // +0x128
    float m_unk_12C; // +0x12C
    float m_unk_130; // +0x130
    float m_unk_134; // +0x134
    float m_unk_138; // +0x138
    float m_unk_13C; // +0x13C
    float m_unk_140; // +0x140
};
}}}
SIZE_IS(glitch::collada::particle_system::CWindForceSceneNode, 0x14C);

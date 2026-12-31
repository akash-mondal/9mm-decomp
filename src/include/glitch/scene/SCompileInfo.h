#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace scene {
// size about 0x10 (never allocated alone)
struct SCompileInfo {
    HEADER_IMPLICIT(HEADER_INLINE ~SCompileInfo();) // 0x3538ea

    boost::intrusive_ptr<const glitch::video::CVertexStreams> m_vertexStreams; // +0x0
    const glitch::video::CPrimitiveStream *m_primitiveStream; // +0x4
    boost::intrusive_ptr<const glitch::scene::CMeshBuffer> m_meshBuffer; // +0x8
    glitch::scene::CSceneManager *m_sceneManager; // +0xC
};
}}
SIZE_IS(glitch::scene::SCompileInfo, 0x10); // estimated
AT(glitch::scene::SCompileInfo, m_vertexStreams, 0x0);
AT(glitch::scene::SCompileInfo, m_meshBuffer, 0x8);

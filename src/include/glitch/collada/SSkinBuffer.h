#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace collada {
// size about 0x14 (never allocated alone)
struct SSkinBuffer {
    explicit SSkinBuffer(const boost::intrusive_ptr<glitch::scene::CMeshBuffer> &meshBuffer = 0) : m_meshBuffer(meshBuffer), m_unk_C(0), m_unk_10(0xff), m_unk_11(0xff), m_unk_12(0xff) {} // only inlined in the original
    HEADER_IMPLICIT(HEADER_INLINE ~SSkinBuffer();) // 0x2efb04
    HEADER_IMPLICIT(HEADER_INLINE glitch::collada::SSkinBuffer &operator=(const glitch::collada::SSkinBuffer &);) // 0x2efa42

    boost::intrusive_ptr<glitch::scene::CMeshBuffer> m_meshBuffer; // +0x0
    boost::intrusive_ptr<glitch::video::CMaterial> m_unk_4; // +0x4
    boost::intrusive_ptr<glitch::video::CMaterialVertexAttributeMap> m_unk_8; // +0x8
    mutable glitch::collada::detail::IColladaSkinTechnique *m_unk_C; // +0xC
    mutable unsigned char m_unk_10; // +0x10, the technique of the material
    unsigned char m_unk_11; // +0x11, the technique that is prepared
    unsigned char m_unk_12; // +0x12
};
}}
SIZE_IS(glitch::collada::SSkinBuffer, 0x14); // estimated
AT(glitch::collada::SSkinBuffer, m_meshBuffer, 0x0);
AT(glitch::collada::SSkinBuffer, m_unk_C, 0xC);
AT(glitch::collada::SSkinBuffer, m_unk_12, 0x12);

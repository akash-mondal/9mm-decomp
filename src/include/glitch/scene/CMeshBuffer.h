#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/IReferenceCounted.h"
#include "glitch/video/CPrimitiveStream.h"
#include "glitch/video/CVertexStreams.h"

namespace glitch { namespace scene {
// size 0x2C
struct CMeshBuffer : glitch::IReferenceCounted {
    virtual ~CMeshBuffer(); // slot +0x00 0x39ba96
    virtual void onDelete(); // slot +0x08 0x39ba7c

    CMeshBuffer(const boost::intrusive_ptr<glitch::video::CVertexStreams> &vertexStreams, const glitch::video::CPrimitiveStream &primitiveStream, bool value = false) // only inlined in the original
        : glitch::IReferenceCounted(0), m_unk_8(vertexStreams), m_primitiveStream(primitiveStream), m_unk_24(0), m_unk_28(value) {}
    HEADER_INLINE CMeshBuffer(unsigned int streams, const glitch::video::CPrimitiveStream &primitives, bool value)
        HEADER_BODY(: IReferenceCounted(0), m_unk_8(glitch::video::CVertexStreams::allocate(streams)), m_primitiveStream(primitives), m_unk_24(0), m_unk_28(value) {}) // 0x2d4b7e
    CMeshBuffer(glitch::video::IVideoDriver *, glitch::collada::SMesh &, unsigned int, const glitch::collada::SBufferConfig &, const glitch::collada::SBufferConfig &); // 0x39bd12

    boost::intrusive_ptr<const glitch::video::CVertexStreams> getVertexStreams() const { return m_unk_8; } // only inlined in the original
    FORCE_INLINE unsigned int getVertexCount() const { return getVertexStreams()->m_data; }
    const glitch::video::CPrimitiveStream &getPrimitiveStream() const { return m_primitiveStream; } // only inlined in the original
    boost::intrusive_ptr<glitch::video::CVertexStreams> m_unk_8; // +0x8
    glitch::video::CPrimitiveStream m_primitiveStream; // +0xC
    glitch::video::CDriverBinding *m_unk_24; // +0x24
    bool m_unk_28; // +0x28
    char pad_29[3]; // +0x29
};
}}
SIZE_IS(glitch::scene::CMeshBuffer, 0x2C);
AT(glitch::scene::CMeshBuffer, m_unk_8, 0x8);
AT(glitch::scene::CMeshBuffer, m_unk_28, 0x28);

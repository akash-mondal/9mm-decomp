#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace collada {
// size about 0x14 (never allocated alone)
struct SMesh {
    struct SInterleavedVertices {
        char pad_0[0x28]; // +0x0
        boost::intrusive_ptr<glitch::video::IBuffer> m_buffer; // +0x28
    };
    struct SVertexStream {
        char pad_0[0x10]; // +0x0
        boost::intrusive_ptr<glitch::video::IBuffer> m_buffer; // +0x10
    };
    struct SPrimitives {
        char pad_0[0x30]; // +0x0
        boost::intrusive_ptr<glitch::video::IBuffer> m_indexBuffer; // +0x30
        boost::intrusive_ptr<glitch::scene::CMeshBuffer> m_meshBuffer; // +0x34
    };

    int m_isInterleaved; // +0x0
    int m_streamCount; // +0x4
    union {
        SInterleavedVertices *m_interleaved; // +0x8
        SVertexStream *m_streams;
    };
    int m_primitivesCount; // +0xC
    SPrimitives *m_primitives; // +0x10
};
}}
SIZE_IS(glitch::collada::SMesh, 0x14); // estimated
AT(glitch::collada::SMesh, m_primitives, 0x10);

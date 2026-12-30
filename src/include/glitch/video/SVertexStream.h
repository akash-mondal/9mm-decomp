#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace video {
// size about 0x10 (never allocated alone)
struct SVertexStream {
    template<typename T0> struct SMapBuffer;
    // size about 0x8 (never allocated alone), from glitch::video::SVertexStream::SMapBuffer<void>
    template<typename T0> struct SMapBuffer {
        HEADER_INLINE void reset(glitch::video::SVertexStream &, glitch::video::E_BUFFER_MAP_ACCESS); // 0x3ae2a8
        HEADER_INLINE void reset(const glitch::video::SVertexStream &, glitch::video::E_BUFFER_READ_MAP_ACCESS); // 0x2dd620

        glitch::video::SVertexStream *m_vertexStream; // +0x0
        int m_unk_4; // +0x4
    };
    HEADER_INLINE glitch::video::SVertexStream &operator=(const glitch::video::SVertexStreamData &); // 0x38b9ea
    void copyStream(const glitch::video::SVertexStream &, unsigned int, unsigned int, int); // 0x3af028

    boost::intrusive_ptr<glitch::video::IBuffer> m_unk_0; // +0x0
    int m_unk_4; // +0x4
    unsigned short m_unk_8; // +0x8
    unsigned short m_unk_A; // +0xA
    unsigned short m_unk_C; // +0xC
    unsigned short m_unk_E; // +0xE
};
}}
SIZE_IS(glitch::video::SVertexStream, 0x10); // estimated
AT(glitch::video::SVertexStream, m_unk_0, 0x0);
AT(glitch::video::SVertexStream, m_unk_C, 0xC);

#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace video {
// size about 0x20 (never allocated alone)
struct SVertexStream {
    template<typename T0> struct SMapBuffer;
    // size about 0x8 (never allocated alone), from glitch::video::SVertexStream::SMapBuffer<void>
    template<typename T0> struct SMapBuffer {
        void reset(glitch::video::SVertexStream &, glitch::video::E_BUFFER_MAP_ACCESS); // 0x3ae2a8
        void reset(const glitch::video::SVertexStream &, glitch::video::E_BUFFER_READ_MAP_ACCESS); // 0x2dd620

        glitch::video::SVertexStream *m_vertexStream; // +0x0
        int m_unk_4; // +0x4
    };
    glitch::video::SVertexStream &operator=(const glitch::video::SVertexStreamData &); // 0x38b9ea
    void copyStream(const glitch::video::SVertexStream &, unsigned int, unsigned int, int); // 0x3af028

    glitch::video::IBuffer *m_unk_0; // +0x0
    glitch::video::IBuffer *m_unk_4; // +0x4
    glitch::video::CVertexStreams *m_vertexStreams; // +0x8
    glitch::video::IBuffer *m_unk_C; // +0xC
    glitch::video::IBuffer *m_unk_10; // +0x10
    float m_unk_14; // +0x14
    char pad_18[8]; // +0x18
};
}}
SIZE_IS(glitch::video::SVertexStream, 0x20); // estimated
AT(glitch::video::SVertexStream, m_unk_0, 0x0);
AT(glitch::video::SVertexStream, m_unk_C, 0xC);
AT(glitch::video::SVertexStream, m_unk_14, 0x14);

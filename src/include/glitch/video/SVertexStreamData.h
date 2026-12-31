#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/video/SVertexStream.h"

namespace glitch { namespace video {
// size 0x10
struct SVertexStreamData {
    SVertexStreamData() : m_buffer(0), m_unk_8(static_cast<glitch::video::E_VERTEX_ATTRIBUTE_VALUE_TYPE>(0xff)), m_unk_C(0), m_unk_E(0) {}
    explicit SVertexStreamData(const glitch::video::SVertexStream &stream)
        : m_referenceCounted(stream.m_unk_0), m_buffer(stream.m_unk_4), m_unk_8(static_cast<glitch::video::E_VERTEX_ATTRIBUTE_VALUE_TYPE>(stream.m_unk_A)), m_unk_C(stream.m_unk_C), m_unk_E(stream.m_unk_E) {}
    SVertexStreamData(const boost::intrusive_ptr<glitch::video::IBuffer> &buffer, unsigned int offset, glitch::video::E_VERTEX_ATTRIBUTE_VALUE_TYPE type, unsigned short count, unsigned short stride)
        : m_referenceCounted(buffer), m_buffer(offset), m_unk_8(type), m_unk_C(count), m_unk_E(stride) {}
    HEADER_INLINE glitch::video::SVertexStreamData &operator=(glitch::video::SVertexStream &); // 0x2dbb3a

    boost::intrusive_ptr<glitch::video::IBuffer> m_referenceCounted; // +0x0
    unsigned int m_buffer; // +0x4
    glitch::video::E_VERTEX_ATTRIBUTE_VALUE_TYPE m_unk_8; // +0x8
    unsigned short m_unk_C; // +0xC
    unsigned short m_unk_E; // +0xE
};
}}
SIZE_IS(glitch::video::SVertexStreamData, 0x10);
AT(glitch::video::SVertexStreamData, m_referenceCounted, 0x0);
AT(glitch::video::SVertexStreamData, m_unk_8, 0x8);
AT(glitch::video::SVertexStreamData, m_unk_E, 0xE);

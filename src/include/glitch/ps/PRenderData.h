#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace ps {
// size about 0x20 (never allocated alone)
struct PRenderData {
    HEADER_INLINE ~PRenderData(); // 0x3ce518
    HEADER_INLINE void setRenderDataInfo(glitch::scene::CMeshBuffer *, glitch::video::IVideoDriver *); // 0x3cf432

    boost::intrusive_ptr<glitch::video::CVertexStreams> m_vertexStreams; // +0x0
    boost::intrusive_ptr<glitch::video::IBuffer> m_buffer; // +0x4
    int m_unk_8; // +0x8
    int m_unk_C; // +0xC
    int m_unk_10; // +0x10
    int m_unk_14; // +0x14
    unsigned short m_unk_18; // +0x18
    unsigned short m_unk_1A; // +0x1A
    int m_unk_1C; // +0x1C
};
}}
SIZE_IS(glitch::ps::PRenderData, 0x20); // estimated
AT(glitch::ps::PRenderData, m_vertexStreams, 0x0);
AT(glitch::ps::PRenderData, m_unk_10, 0x10);
AT(glitch::ps::PRenderData, m_unk_1C, 0x1C);

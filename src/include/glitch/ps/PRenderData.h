#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/video/CPrimitiveStream.h"

namespace glitch { namespace ps {
// size about 0x20 (never allocated alone)
struct PRenderData {
    PRenderData()
    {
        m_primitiveStream.m_unk_4 = 0;
        m_primitiveStream.m_unk_8 = 0;
        m_primitiveStream.m_unk_C = 0;
        m_primitiveStream.m_unk_10 = 0;
        m_primitiveStream.m_unk_14 = 255;
        m_primitiveStream.m_unk_16 = 6;
        m_unk_1C = 0;
    }
    HEADER_INLINE ~PRenderData(); // 0x3ce518
    HEADER_INLINE void setRenderDataInfo(glitch::scene::CMeshBuffer *, glitch::video::IVideoDriver *); // 0x3cf432

    boost::intrusive_ptr<glitch::video::CVertexStreams> m_vertexStreams; // +0x0
    glitch::video::CPrimitiveStream m_primitiveStream; // +0x4
    int m_unk_1C; // +0x1C
};
}}
SIZE_IS(glitch::ps::PRenderData, 0x20); // estimated
AT(glitch::ps::PRenderData, m_vertexStreams, 0x0);
AT(glitch::ps::PRenderData, m_primitiveStream, 0x4);
AT(glitch::ps::PRenderData, m_unk_1C, 0x1C);

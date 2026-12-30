#include "glitch/core/rect.h"
#include "glitch/scene/CMeshBuffer.h"
#include "glitch/video/CCommonGLDriverBase.h"
#include "glitch/video/CPrimitiveStream.h"
#include "glitch/video/CVertexStreams.h"
#include "glitch/video/IBuffer.h"
#include "glitch/video/SColor.h"

namespace glitch { namespace video {

void CCommonGLDriverBase::drawQuads(const glitch::core::recti &pos,
                                    const glitch::core::rectf &uv,
                                    const glitch::video::SColor *colors)
{
    m_unk_148 = static_cast<float>(pos.m_unk_8);
    m_unk_14C = static_cast<float>(pos.m_unk_C);
    m_unk_150 = 0;
    m_unk_13C = uv.m_unk_8;
    m_unk_140 = uv.m_unk_C;
    *reinterpret_cast<glitch::video::SColor *>(&m_unk_144) = colors[2];

    m_unk_160 = static_cast<float>(pos.m_unk_8);
    m_unk_164 = static_cast<float>(pos.m_unk_4);
    m_unk_168 = 0;
    m_unk_154 = uv.m_unk_8;
    m_unk_158 = uv.m_unk_4;
    *reinterpret_cast<glitch::video::SColor *>(&m_unk_15C) = colors[3];

    m_unk_190 = static_cast<float>(pos.m_unk_0);
    m_unk_194 = static_cast<float>(pos.m_unk_4);
    m_unk_198 = 0;
    m_unk_184 = uv.m_unk_0;
    m_unk_188 = uv.m_unk_4;
    *reinterpret_cast<glitch::video::SColor *>(&m_unk_18C) = colors[0];

    m_unk_178 = static_cast<float>(pos.m_unk_0);
    m_unk_17C = static_cast<float>(pos.m_unk_C);
    m_unk_180 = 0;
    m_unk_16C = uv.m_unk_0;
    m_unk_170 = uv.m_unk_C;
    *reinterpret_cast<glitch::video::SColor *>(&m_unk_174) = colors[1];

    m_unk_88->reset(0x60, &m_unk_13C, false);
    if (m_unk_88->m_unk_11 != 4 && m_unk_88->m_vertex != 0) {
        m_unk_88->m_unk_12 |= 2;
    }

    m_unk_84->m_data = 4;

    CPrimitiveStream prim;
    prim.m_buffer = 0;
    prim.m_unk_4 = 0;
    prim.m_unk_8 = 4;
    prim.m_unk_C = 0;
    prim.m_unk_10 = 4;
    prim.m_unk_14 = 0xff;
    prim.m_unk_16 = 4;

    boost::intrusive_ptr<const CVertexStreams> streams(m_unk_84);
    draw(streams, prim, 0, boost::intrusive_ptr<const glitch::scene::CMeshBuffer>(NULL));
}

}}

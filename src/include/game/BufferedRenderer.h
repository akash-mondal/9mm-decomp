#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/Vertex.h"
#include "gameswf/array.h"
#include "gameswf/blend_mode.h"
#include "gameswf/render_handler.h"
#include "game/MaterialData.h"
#include "glitch/video/CPrimitiveStream.h"

// size about 0x138 (never allocated alone)
struct BufferedRenderer {
    // size 0x24
    struct Batch {
        Batch() : m_unk_10(4), m_unk_14(0), m_unk_18(0), m_unk_1C(0), m_unk_20(0) {}

        gameswf::array<gameswf::character *> m_unk_0; // +0x0, type not known
        int m_unk_10; // +0x10 primitive type
        int m_unk_14; // +0x14 first vertex
        int m_unk_18; // +0x18 first index
        int m_unk_1C; // +0x1C number of vertices
        int m_unk_20; // +0x20 number of indices
    };
    HEADER_INLINE ~BufferedRenderer(); // 0x43cc14
    HEADER_INLINE BufferedRenderer(glitch::video::IVideoDriver *); // 0x43ce02
    HEADER_INLINE MaterialData *getWireMaterial(); // 0x439798
    HEADER_INLINE void applyMaskState(int); // 0x439860
    HEADER_INLINE void ensureBufferCapacity(int); // 0x439d6e
    HEADER_INLINE void reset(); // 0x439f80
    HEADER_INLINE void flush(); // 0x43acf4
    HEADER_INLINE void queueIndexedTriangles(const Vertex *, int, const unsigned short *, int); // 0x43b00e
    HEADER_INLINE void queueBuffer(const boost::intrusive_ptr<glitch::video::CVertexStreams> &, glitch::video::E_PRIMITIVE_TYPE); // 0x43b112
    HEADER_INLINE void createBlendModeMaterial(boost::intrusive_ptr<glitch::video::CMaterialRenderer>, int, const char *); // 0x43b6aa
    HEADER_INLINE void setTexture(boost::intrusive_ptr<glitch::video::ITexture> &); // 0x43b8d4
    HEADER_INLINE void clearTextures(); // 0x43c730

    // the first material is used for blend modes without one of their own
    FORCE_INLINE MaterialData *getMaterial() { return m_materials[m_unk_134].m_material ? &m_materials[m_unk_134] : m_materials; }
    FORCE_INLINE void setBlendMode(gameswf::blend_mode::id mode)
    {
        if (m_unk_134 != mode)
            flush();
        m_unk_134 = mode;
    }

    gameswf::render_handler::buffer_mode m_unk_0; // +0x0
    bool m_unk_4; // +0x4
    int m_unk_8; // +0x8
    int m_unk_C; // +0xC
    boost::intrusive_ptr<glitch::video::CVertexStreams> m_vertexStreams; // +0x10
    glitch::video::CPrimitiveStream m_primitiveStream; // +0x14
    gameswf::array<BufferedRenderer::Batch> m_unk_2C; // +0x2C
    gameswf::array<Vertex> m_unk_3C; // +0x3C
    gameswf::array<unsigned short> m_unk_4C; // +0x4C
    glitch::video::IVideoDriver *m_videoDriver; // +0x5C
    gameswf::player_context *m_player_context; // +0x60
    MaterialData m_materials[17]; // +0x64
    boost::intrusive_ptr<glitch::video::ITexture> m_unk_130; // +0x130
    gameswf::blend_mode::id m_unk_134; // +0x134
};
SIZE_IS(BufferedRenderer, 0x138); // estimated
AT(BufferedRenderer, m_unk_0, 0x0);
AT(BufferedRenderer, m_unk_3C, 0x3C);
AT(BufferedRenderer, m_unk_134, 0x134);

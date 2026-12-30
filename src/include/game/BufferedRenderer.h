#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/Vertex.h"
#include "gameswf/array.h"
#include "gameswf/blend_mode.h"
#include "gameswf/render_handler.h"
#include "glitch/video/CPrimitiveStream.h"

// size about 0x138 (never allocated alone)
struct BufferedRenderer {
    struct Batch;
    ~BufferedRenderer(); // 0x43cc14
    BufferedRenderer(glitch::video::IVideoDriver *); // 0x43ce02
    int getWireMaterial(); // 0x439798
    void applyMaskState(int); // 0x439860
    void ensureBufferCapacity(int); // 0x439d6e
    void reset(); // 0x439f80
    void flush(); // 0x43acf4
    void queueIndexedTriangles(const Vertex *, int, const unsigned short *, int); // 0x43b00e
    void queueBuffer(const boost::intrusive_ptr<glitch::video::CVertexStreams> &, glitch::video::E_PRIMITIVE_TYPE); // 0x43b112
    void createBlendModeMaterial(boost::intrusive_ptr<glitch::video::CMaterialRenderer>, int, const char *); // 0x43b6aa
    void setTexture(boost::intrusive_ptr<glitch::video::ITexture> &); // 0x43b8d4
    void clearTextures(); // 0x43c730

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
    char pad_64[4]; // +0x64
    boost::intrusive_ptr<glitch::video::CMaterial> m_unk_68; // +0x68
    char pad_6C[188]; // +0x6C
    boost::intrusive_ptr<glitch::video::CMaterial> m_unk_128; // +0x128
    char pad_12C[4]; // +0x12C
    boost::intrusive_ptr<glitch::video::ITexture> m_unk_130; // +0x130
    gameswf::blend_mode::id m_unk_134; // +0x134
};
SIZE_IS(BufferedRenderer, 0x138); // estimated
AT(BufferedRenderer, m_unk_0, 0x0);
AT(BufferedRenderer, m_unk_3C, 0x3C);
AT(BufferedRenderer, m_unk_134, 0x134);

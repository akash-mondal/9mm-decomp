#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/scene/CMeshBuffer.h"

namespace glitch { namespace scene {
// size 0x64
struct CAppendMeshBuffer : glitch::scene::CMeshBuffer {
    virtual ~CAppendMeshBuffer(); // slot +0x00 0x3af6da

    CAppendMeshBuffer(unsigned int, unsigned int, glitch::video::IVideoDriver *, glitch::video::E_BUFFER_USAGE, unsigned int); // 0x3af2c0
    UnknownRet getConfiguredPrimitiveStream(const boost::intrusive_ptr<glitch::video::IBuffer> &) const; // 0x352b54
    void copyIndexData(void *) const; // 0x35391c
    void copyVertexData(void *) const; // 0x353966
    glitch::core::stringw allocateConfiguredVertexStreams(const boost::intrusive_ptr<glitch::video::IBuffer> &) const; // 0x354d4c
    void setup(); // 0x39872c
    void endAppend(); // 0x39877c
    bool compareUsedStreams(const glitch::scene::CAppendMeshBuffer *) const; // 0x3987b8
    bool hasEnoughSpace(unsigned int, unsigned int) const; // 0x3987f8
    void beginAppend(); // 0x39890a
    void clear(); // 0x3af172
    void adjustStride(unsigned short); // 0x3af188
    void reset(); // 0x3af1be
    void configureStream(unsigned char, int, glitch::video::E_VERTEX_ATTRIBUTE_VALUE_TYPE, unsigned short); // 0x3af23a

    unsigned int m_unk_2C; // +0x2C
    unsigned long m_unk_30; // +0x30
    unsigned int m_unk_34; // +0x34
    unsigned long m_unk_38; // +0x38
    unsigned int m_unk_3C; // +0x3C
    unsigned int m_unk_40; // +0x40
    const Vertex *m_unk_44; // +0x44
    const Vertex *m_unk_48; // +0x48
    boost::intrusive_ptr<glitch::video::IBuffer> m_unk_4C; // +0x4C
    boost::intrusive_ptr<glitch::video::IBuffer> m_unk_50; // +0x50
    bool m_unk_54; // +0x54
    std::vector<unsigned char, glitch::core::SAllocator<unsigned char> > m_unk_58; // +0x58
};
}}
SIZE_IS(glitch::scene::CAppendMeshBuffer, 0x64);
AT(glitch::scene::CAppendMeshBuffer, m_unk_2C, 0x2C);
AT(glitch::scene::CAppendMeshBuffer, m_unk_44, 0x44);
AT(glitch::scene::CAppendMeshBuffer, m_unk_58, 0x58);

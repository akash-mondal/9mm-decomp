#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/detail/SSharedStringHeapEntry.h"
#include "glitch/video/SVertexStream.h"

namespace glitch { namespace video {
// size about 0x54 (never allocated alone)
struct CVertexStreams {
    glitch::video::SVertexStream *getStreams() { return const_cast<glitch::video::SVertexStream *>(static_cast<const CVertexStreams *>(this)->getStreams()); }
    const glitch::video::SVertexStream *getStreams() const { return &m_unk_14; } // position, texture coordinates, normal, colours
    CVertexStreams(unsigned int, unsigned int, unsigned char, unsigned char, const glitch::video::SVertexStream *, const glitch::core::vector3df *); // 0x38b03c
    ~CVertexStreams(); // 0x38b9ba
    HEADER_INLINE void setStream(glitch::video::SVertexStream *, const glitch::video::SVertexStreamData &, bool); // 0x2d70c
    HEADER_INLINE void setStreamBuffer(glitch::video::SVertexStream *, const boost::intrusive_ptr<glitch::video::IBuffer> &, bool); // 0x2ef9fa
    glitch::video::SVertexStream *getStream(glitch::video::E_VERTEX_ATTRIBUTE, const glitch::video::SVertexStream *, const glitch::video::SVertexStream *) const; // 0x38af94
    glitch::video::SVertexStream *getStream(glitch::video::E_VERTEX_ATTRIBUTE, glitch::video::SVertexStream *, glitch::video::SVertexStream *); // 0x38afc8
    void updateHomogeneityInternal(bool); // 0x38affc
    int getActiveAttributeMask() const; // 0x38b174
    void addOffset(int); // 0x38b1a6
    int copyStreams(const boost::intrusive_ptr<const glitch::video::CVertexStreams> &, unsigned int, unsigned int, int, unsigned int); // 0x38b1c4
    void computeBoundingBox(unsigned int, unsigned int, glitch::core::aabbox3df &) const; // 0x38b2d0
    int setupStreams(const boost::intrusive_ptr<glitch::video::IBuffer> &, unsigned int); // 0x38b3ea
    int setupStreams(const glitch::video::SVertexStreamData *, unsigned int, bool); // 0x38b4fa
    int setStreams(const boost::intrusive_ptr<glitch::video::CVertexStreams> &, unsigned int, int, bool); // 0x38b5f0
    void updateStates(bool); // 0x38b756
    static boost::intrusive_ptr<glitch::video::CVertexStreams> allocate(unsigned int, unsigned int, unsigned char, unsigned char, const glitch::video::SVertexStream *, const glitch::core::vector3df *); // 0x38b7a6
    boost::intrusive_ptr<glitch::video::CVertexStreams> clone() const; // 0x38b83c
    static boost::intrusive_ptr<glitch::video::CVertexStreams> allocate(unsigned int); // 0x38b896
    static boost::intrusive_ptr<glitch::video::CVertexStreams> allocate(unsigned char, unsigned int); // 0x38b928
    HEADER_INLINE void setStream(glitch::video::SVertexStream *, const glitch::video::SVertexStream &, int, bool); // 0x399676

    boost::intrusive_ptr<glitch::video::CVertexStreams> m_unk_0; // +0x0
    unsigned int m_unk_4; // +0x4
    unsigned int m_data; // +0x8
    unsigned char m_unk_C; // +0xC
    unsigned char m_unk_D; // +0xD
    unsigned short m_unk_E; // +0xE
    glitch::video::SVertexStream *m_unk_10; // +0x10
    glitch::video::SVertexStream m_unk_14; // +0x14
    glitch::video::SVertexStream m_unk_24; // +0x24
    glitch::video::SVertexStream m_unk_34; // +0x34
    glitch::video::SVertexStream m_unk_44; // +0x44
};
}}
SIZE_IS(glitch::video::CVertexStreams, 0x54); // estimated
AT(glitch::video::CVertexStreams, m_unk_0, 0x0);
AT(glitch::video::CVertexStreams, m_unk_D, 0xD);
AT(glitch::video::CVertexStreams, m_unk_34, 0x34);

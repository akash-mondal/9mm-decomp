#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/detail/SSharedStringHeapEntry.h"
#include "glitch/video/SVertexStream.h"
#include "glitch/core/vector3d.h"

namespace glitch { namespace video {
// size 0x14 and the streams behind it
struct CVertexStreams {
    // m_unk_D streams follow the object: position, texture coordinates, normal, colours; then the scale and offset of each
    glitch::video::SVertexStream *getStreams() { return reinterpret_cast<glitch::video::SVertexStream *>(this + 1); }
    const glitch::video::SVertexStream *getStreams() const { return reinterpret_cast<const glitch::video::SVertexStream *>(this + 1); }
    glitch::video::SVertexStream *getStreamsEnd() { return m_unk_10; }
    const glitch::video::SVertexStream *getStreamsEnd() const { return m_unk_10; }
    // the quantised values of a stream: offset and scale; only inlined in the original
    void setStreamOffset(unsigned int stream, const glitch::core::vector3df &offset) { m_transformations[2 * stream] = offset; }
    void setStreamScale(unsigned int stream, const glitch::core::vector3df &scale) { m_transformations[2 * stream + 1] = scale; }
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

    int m_unk_0; // +0x0, reference counter
    unsigned int m_unk_4; // +0x4
    void setVertexCount(unsigned int count) { m_data = count; } // only inlined in the original

    unsigned int m_data; // +0x8
    unsigned char m_unk_C; // +0xC
    unsigned char m_unk_D; // +0xD
    unsigned short m_unk_E; // +0xE
    union { // both begin behind the last stream
        glitch::video::SVertexStream *m_unk_10; // +0x10, the end of the streams
        glitch::core::vector3df *m_transformations; // +0x10, offset and scale of the positions and of each attribute
    };
};
}}
SIZE_IS(glitch::video::CVertexStreams, 0x14);
AT(glitch::video::CVertexStreams, m_unk_0, 0x0);
AT(glitch::video::CVertexStreams, m_unk_D, 0xD);

#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/video/IBuffer.h"

namespace glitch { namespace video {
// size about 0x24 (never allocated alone)
struct CDriverBinding {
    explicit CDriverBinding(glitch::video::IVideoDriver *driver) : m_unk_8(0), m_unk_C(0), m_unk_10(0), m_unk_14(0), m_unk_18(0), m_unk_1C(0), m_videoDriver(driver) {} // only inlined in the original
    virtual ~CDriverBinding(); // slot +0x00 0x3ad4dc
    HEADER_INLINE virtual void onDelete(); // slot +0x08 0x3ad650
    template<typename M0> glitch::video::E_DRIVER_ALLOCATION_RESULT getProcessBuffer(M0 *, unsigned int, unsigned int, unsigned int, const boost::intrusive_ptr<glitch::video::CVertexStreams> &, bool); // 0x3997d0

    boost::intrusive_ptr<glitch::video::IBuffer> m_buffer; // +0x4
    unsigned int m_unk_8; // +0x8, first and last vertex and the attributes that the buffer was made for
    unsigned int m_unk_C; // +0xC
    unsigned int m_unk_10; // +0x10
    unsigned short m_unk_14; // +0x14, the size of one vertex
    const glitch::scene::CBatchMesh *m_unk_18; // +0x18
    int m_unk_1C; // +0x1C, the segment of the batch mesh
    glitch::video::IVideoDriver *m_videoDriver; // +0x20
};
}}
SIZE_IS(glitch::video::CDriverBinding, 0x24); // estimated
AT(glitch::video::CDriverBinding, m_unk_8, 0x8);
AT(glitch::video::CDriverBinding, m_unk_14, 0x14);
AT(glitch::video::CDriverBinding, m_videoDriver, 0x20);

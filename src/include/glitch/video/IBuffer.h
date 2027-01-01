#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/IReferenceCounted.h"

namespace glitch { namespace video {
// size about 0x14 (never allocated alone)
struct IBuffer : glitch::IReferenceCounted {
    virtual ~IBuffer(); // slot +0x00 0x392bf0
    virtual void bindImpl(bool) = 0; // slot +0x0C
    virtual void unbindImpl() = 0; // slot +0x10
    virtual const Vertex *mapImpl(unsigned int) const = 0; // slot +0x14
    virtual void unmapImpl() const = 0; // slot +0x18
    virtual int getMappedPtr() const = 0; // slot +0x1C
    virtual boost::intrusive_ptr<glitch::video::IBuffer> cloneImpl() const = 0; // slot +0x20

    IBuffer(glitch::video::E_BUFFER_TYPE, glitch::video::E_BUFFER_USAGE, unsigned int, void *, unsigned char); // 0x392a98
    HEADER_INLINE void unmap() const; // 0x117244
    unsigned int getSize() const { return m_unk_C; } // only inlined in the original
    void markChanged() // only inlined in the original
    {
        if (m_unk_11 != 4 && m_vertex)
            m_unk_12 |= 2;
    }
    HEADER_INLINE void bind(bool); // 0x1294ee
    void reset(unsigned int, void *, bool); // 0x392ae4
    const Vertex *map(glitch::video::E_BUFFER_MAP_ACCESS); // 0x392c2c
    const Vertex *map(glitch::video::E_BUFFER_READ_MAP_ACCESS) const; // 0x392cb0
    HEADER_INLINE void setUsage(glitch::video::E_BUFFER_USAGE); // 0x39c39a

    const Vertex *m_vertex; // +0x8
    unsigned int m_unk_C; // +0xC
    unsigned char m_unk_10; // +0x10
    unsigned char m_unk_11; // +0x11
    mutable unsigned char m_unk_12; // +0x12
    mutable unsigned char m_unk_13; // +0x13
};
}}
SIZE_IS(glitch::video::IBuffer, 0x14); // estimated
AT(glitch::video::IBuffer, m_vertex, 0x8);
AT(glitch::video::IBuffer, m_unk_11, 0x11);
AT(glitch::video::IBuffer, m_unk_13, 0x13);

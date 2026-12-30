#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace vox {
// size about 0x18 (never allocated alone)
struct Handle {
    HEADER_INLINE virtual ~Handle() HEADER_EMPTY_BODY // slot +0x00 0x70092
    HEADER_INLINE virtual int GetId() const; // slot +0x08 0x6feac
    HEADER_INLINE virtual vox::Handlable *GetObjectPointer() const; // slot +0x0C 0x6feba
    HEADER_INLINE virtual void GetTimeStamp(unsigned int &, unsigned int &) const; // slot +0x10 0x6fec6
    HEADER_INLINE virtual void SetTimeStamp(unsigned int, unsigned int); // slot +0x14 0x6fede

    Handle() : m_id(-1), m_unk_8(-1), m_unk_C(0), m_unk_10(0), m_objectPointer(0) {}
    int m_id; // +0x4
    int m_unk_8; // +0x8
    unsigned int m_unk_C; // +0xC
    unsigned int m_unk_10; // +0x10
    vox::Handlable *m_objectPointer; // +0x14
};
}
SIZE_IS(vox::Handle, 0x18); // estimated
AT(vox::Handle, m_id, 0x4);
AT(vox::Handle, m_unk_C, 0xC);
AT(vox::Handle, m_objectPointer, 0x14);

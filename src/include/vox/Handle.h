#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace vox {
// size 0x20
struct Handle {
    HEADER_INLINE virtual ~Handle() HEADER_EMPTY_BODY // slot +0x00 0x70092
#ifdef __clang__
    virtual long long GetId() const; // slot +0x08 0x6feac
    virtual vox::Handlable *GetObjectPointer() const; // slot +0x0C 0x6feba
    virtual void GetTimeStamp(unsigned int &, unsigned int &) const; // slot +0x10 0x6fec6
    virtual void SetTimeStamp(unsigned int, unsigned int); // slot +0x14 0x6fede
#else
    virtual long long GetId() const { return (static_cast<long long>(m_unk_8) << 32) | static_cast<unsigned int>(m_id); } // slot +0x08 0x6feac
    virtual vox::Handlable *GetObjectPointer() const { return m_objectPointer; } // slot +0x0C 0x6feba
    virtual void GetTimeStamp(unsigned int &a, unsigned int &b) const { a = m_unk_C; b = m_unk_10; } // slot +0x10 0x6fec6
    virtual void SetTimeStamp(unsigned int a, unsigned int b) { m_unk_C = a; m_unk_10 = b; } // slot +0x14 0x6fede
#endif

    Handle() : m_id(-1), m_unk_8(-1), m_unk_C(0), m_unk_10(0), m_objectPointer(0), m_voxEngineInternal(0), m_handlable(0) {}
    Handle(long long id, vox::VoxEngineInternal **engine, vox::Handlable *obj, unsigned int t1, unsigned int t2)
        : m_id(static_cast<int>(id)), m_unk_8(static_cast<int>(id >> 32)), m_unk_C(t1), m_unk_10(t2),
          m_objectPointer(obj), m_voxEngineInternal(engine), m_handlable(obj) {}

    int m_id; // +0x4
    int m_unk_8; // +0x8
    unsigned int m_unk_C; // +0xC
    unsigned int m_unk_10; // +0x10
    vox::Handlable *m_objectPointer; // +0x14
    vox::VoxEngineInternal **m_voxEngineInternal; // +0x18
    vox::Handlable *m_handlable; // +0x1C
};
}
SIZE_IS(vox::Handle, 0x20);
AT(vox::Handle, m_id, 0x4);
AT(vox::Handle, m_unk_C, 0xC);
AT(vox::Handle, m_objectPointer, 0x14);
AT(vox::Handle, m_voxEngineInternal, 0x18);
AT(vox::Handle, m_handlable, 0x1C);

#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace gameswf { namespace zlib_adapter {
// size 0x104C
struct inflater_impl {
    HEADER_INLINE inflater_impl(gameswf::tu_file *); // 0x4366ca
    HEADER_INLINE void rewind_unused_bytes(); // 0x436698
    HEADER_INLINE int inflate_from_stream(void *, int); // 0x43675a
    HEADER_INLINE void reset(); // 0x4367ee

    gameswf::tu_file *m_tu_file; // +0x0
    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
    char pad_C[4]; // +0xC
    void *m_unk_10; // +0x10
    int m_unk_14; // +0x14
    char pad_18[12]; // +0x18
    int m_unk_24; // +0x24
    int m_unk_28; // +0x28
    int m_unk_2C; // +0x2C
    char pad_30[12]; // +0x30
    int m_unk_3C; // +0x3C
    int m_unk_40; // +0x40
    bool m_unk_44; // +0x44
    char pad_45[4099]; // +0x45
    int m_unk_1048; // +0x1048
};
}}
SIZE_IS(gameswf::zlib_adapter::inflater_impl, 0x104C);
AT(gameswf::zlib_adapter::inflater_impl, m_tu_file, 0x0);
AT(gameswf::zlib_adapter::inflater_impl, m_unk_28, 0x28);
AT(gameswf::zlib_adapter::inflater_impl, m_unk_1048, 0x1048);

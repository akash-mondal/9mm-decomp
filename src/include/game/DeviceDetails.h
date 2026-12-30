#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x24
struct DeviceDetails {
    HEADER_INLINE DeviceDetails() throw(); // 0x3dbb2

    struct SAddress {
        unsigned char m_bytes[7];
    };

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
    int m_unk_C; // +0xC
    int m_unk_10; // +0x10
    union {
        SAddress m_unk_14; // +0x14
        char m_unk_14_text[8];
    };
    void *m_unk_1C; // +0x1C
    int m_unk_20; // +0x20
};
SIZE_IS(DeviceDetails, 0x24);
AT(DeviceDetails, m_unk_0, 0x0);
AT(DeviceDetails, m_unk_10, 0x10);
AT(DeviceDetails, m_unk_20, 0x20);

#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x4
struct paramData {
    paramData() {}
    paramData(const paramData &other) : m_unk_0(other.m_unk_0) {}
    paramData &operator=(const paramData &other) { m_unk_0 = other.m_unk_0; return *this; }

    union {
        int m_unk_0; // +0x0
        float m_float;
        bool m_bool;
        const char *m_string;
    };
};
SIZE_IS(paramData, 0x4);
AT(paramData, m_unk_0, 0x0);

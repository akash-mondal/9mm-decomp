#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace vox {
// size about 0x2C (never allocated alone)
struct EventXMLDef {
    EventXMLDef()
        : m_unk_0(0), m_unk_4(0), m_unk_1C(-1), m_unk_1E(0), m_unk_20(100), m_unk_22(-1), m_unk_24(0), m_unk_28(0) {}
    HEADER_IMPLICIT(HEADER_INLINE EventXMLDef(const vox::EventXMLDef &);) // 0x1db83c
    HEADER_INLINE ~EventXMLDef(); // 0x1dbb3c
    HEADER_IMPLICIT(HEADER_INLINE vox::EventXMLDef &operator=(const vox::EventXMLDef &);) // 0x1dba4a

    int m_unk_0; // +0x0
    char *m_unk_4; // +0x4
    std::list<int, vox::SAllocator<int> > m_unk_8; // +0x8
    std::vector<int, vox::SAllocator<int> > m_unk_10; // +0x10
    short m_unk_1C; // +0x1C
    short m_unk_1E; // +0x1E
    short m_unk_20; // +0x20
    short m_unk_22; // +0x22
    int m_unk_24; // +0x24
    char **m_unk_28; // +0x28
};
}
SIZE_IS(vox::EventXMLDef, 0x2C); // estimated
AT(vox::EventXMLDef, m_unk_0, 0x0);
AT(vox::EventXMLDef, m_unk_1E, 0x1E);
AT(vox::EventXMLDef, m_unk_28, 0x28);

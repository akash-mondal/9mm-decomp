#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/SSharedString.h"

namespace glitch { namespace res {
// size about 0x40 (never allocated alone)
struct File {
    HEADER_INLINE File(void *data, unsigned int *offsetTable, void **externalData, bool isSplit, void *offsets, void *strings) HEADER_BODY(
        : m_unk_0(data), m_unk_4(false), m_unk_8(offsets), m_unk_C(strings), m_unk_30(offsetTable), m_unk_34(externalData), m_unk_38(isSplit)
    {
        if (data)
            m_unk_4 = Init() == 0;
    }) // 0x2e8e72
    HEADER_INLINE glitch::res::File &operator=(const glitch::res::File &); // 0x2e9170
    HEADER_INLINE int Init(void *); // 0x2e91e8
    int Init(); // 0x39ab54
    int Init(glitch::res::FileReader *); // 0x39b01a

    static int SizeOfHeader; // 0x51ce5c
    static unsigned int ExternalFilePtr[2]; // 0x51ce60
    static bool ExtractStringTable; // 0x51ce78
    static unsigned int ExternalFileOffsetTableSize[2]; // 0x51ce68
    static unsigned int ExternalFileStringTableSize[2]; // 0x51ce70

    // the first bytes of every file
    struct SHeader {
        char m_magic[4]; // +0x0, "BRES"
        unsigned short m_unk_4; // +0x4
        unsigned short m_flags; // +0x6, the highest bit is set when the pointers are ready
        int m_headerSize; // +0x8
        unsigned int m_fileSize; // +0xC
        int m_offsetCount; // +0x10
        unsigned int m_base; // +0x14, the highest bit is set in a file with external data
        char **m_offsets; // +0x18, the places of all pointers
        char *m_strings; // +0x1C
        void *m_root; // +0x20
        int m_externalNameOffset; // +0x24
        int m_unk_28; // +0x28
        int m_sharedSize; // +0x2C
        int m_sharedCount; // +0x30
        int m_isShared; // +0x34
        int m_tailSize; // +0x38
    };
    const SHeader *getHeader() const { return static_cast<const SHeader *>(m_unk_0); }

    void *m_unk_0; // +0x0
    bool m_unk_4; // +0x4
    void *m_unk_8; // +0x8
    void *m_unk_C; // +0xC
    int m_unk_10; // +0x10
    std::vector<glitch::core::SSharedString> m_unk_14; // +0x14
    int m_unk_20; // +0x20
    int m_unk_24; // +0x24
    unsigned long m_unk_28; // +0x28
    int m_unk_2C; // +0x2C
    unsigned int *m_unk_30; // +0x30
    void **m_unk_34; // +0x34
    bool m_unk_38; // +0x38
    int m_unk_3C; // +0x3C
};
}}
SIZE_IS(glitch::res::File, 0x40); // estimated
AT(glitch::res::File, m_unk_0, 0x0);
AT(glitch::res::File, m_unk_24, 0x24);
AT(glitch::res::File, m_unk_3C, 0x3C);

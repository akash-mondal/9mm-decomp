#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/res/onDemandReader.h"

namespace glitch { namespace collada {
// size about 0x8 (never allocated alone)
struct COnDemandReader : glitch::res::onDemandReader {
    explicit COnDemandReader(glitch::io::IReadFile *file) : m_unk_4(file) {}
    virtual int read(int, int, void *); // slot +0x08 0x3c5002
    virtual int read(int, int, void *, void (*)(int, int, void *, void *), void *); // slot +0x0C 0x3c5052

    glitch::io::IReadFile *m_unk_4; // +0x4
};
}}
SIZE_IS(glitch::collada::COnDemandReader, 0x8); // estimated
AT(glitch::collada::COnDemandReader, m_unk_4, 0x4);

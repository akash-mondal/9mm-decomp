#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/IReferenceCounted.h"
#include "glitch/res/File.h"

namespace glitch { namespace collada {
// size 0x50
struct CResFile : glitch::IReferenceCounted {
    virtual ~CResFile(); // slot +0x00 0x2e7be4

    CResFile(const char *, glitch::io::IReadFile *, bool); // 0x2e7964
    void releaseBuffer(boost::intrusive_ptr<glitch::video::IBuffer> &); // 0x2e75e6
    void releaseObjects(); // 0x2e765a

    glitch::io::IReadFile *m_readFile; // +0x8
    glitch::core::stringc m_unk_C; // +0xC
    glitch::res::File m_file; // +0x10
};
}}
SIZE_IS(glitch::collada::CResFile, 0x50);
AT(glitch::collada::CResFile, m_readFile, 0x8);
AT(glitch::collada::CResFile, m_file, 0x10);

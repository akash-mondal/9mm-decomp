#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/IReferenceCounted.h"
#include "glitch/collada/CResFactory.h"

namespace glitch { namespace collada {
// size 0x2C
struct CResFileManager : glitch::IReferenceCounted {
    virtual ~CResFileManager(); // slot +0x00 0x2e7b82

    CResFileManager(glitch::IDevice *); // 0x2e7a6e
    glitch::io::IReadFile *getReadFile(glitch::io::IReadFile *); // 0x2e7536
    int unload(std::_Rb_tree_iterator<std::pair<const glitch::core::stringc, glitch::collada::CResFile *> >, bool); // 0x2e7ac4
    int unload(const char *, bool); // 0x2e7f26
    void updateExternalResources(glitch::collada::CResFile *, glitch::io::IReadFile *); // 0x2e7fd4
    int postLoadProcess(glitch::collada::CResFile *, glitch::io::IReadFile *); // 0x2e812a
    glitch::collada::CResFile *get(glitch::io::IReadFile *, bool, bool); // 0x2e87b0
    glitch::collada::CResFile *load(glitch::io::IReadFile *, bool, void (*)(const char *, const glitch::collada::SCollada *), bool); // 0x2e89c2
    glitch::collada::CResFile *get(const char *, bool); // 0x2e89e6
    glitch::collada::CResFile *load(const char *, bool, void (*)(const char *, const glitch::collada::SCollada *)); // 0x2e8cc6
    glitch::collada::CResFile *get(glitch::collada::CResFile *, const char *, bool); // 0x2e8ce0

    static glitch::collada::CResFactory DefaultResFactory; // 0x598738
    static glitch::collada::CResFileManager *Inst; // 0x51ab00

    std::map<glitch::core::stringc, glitch::collada::CResFile *, std::less<glitch::core::stringc>, glitch::core::SAllocator<std::pair<const glitch::core::stringc, glitch::collada::CResFile *> > > m_unk_8; // +0x8
    glitch::IDevice *m_device; // +0x20
    glitch::collada::CResFactory *m_unk_24; // +0x24
    bool m_unk_28; // +0x28
    bool m_unk_29; // +0x29
    bool m_unk_2A; // +0x2A
    bool m_unk_2B; // +0x2B
};
}}
SIZE_IS(glitch::collada::CResFileManager, 0x2C);
AT(glitch::collada::CResFileManager, m_unk_8, 0x8);
AT(glitch::collada::CResFileManager, m_unk_28, 0x28);
AT(glitch::collada::CResFileManager, m_unk_2B, 0x2B);

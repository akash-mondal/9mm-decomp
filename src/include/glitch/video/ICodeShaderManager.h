#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/detail/SIDedCollection.h"
#include "glitch/core/detail/sidedcollection/SEmptyProperties.h"
#include "glitch/core/detail/sidedcollection/SValueTraits.h"
#include "glitch/video/IShaderManager.h"

namespace glitch { namespace video {
// size about 0x70 (never allocated alone)
struct ICodeShaderManager : glitch::video::IShaderManager {
    virtual ~ICodeShaderManager(); // slot +0x00 0x3d2204
    virtual int removeUnusedShaders(); // slot +0x0C 0x3d21ca

    ICodeShaderManager(); // 0x3d1f42
    glitch::collada::SMesh *makeShaderCodeName(const char *, unsigned int, const char *, unsigned int, const char *, unsigned int, unsigned int *); // 0x3d1cd2
    glitch::collada::SMesh *makeShaderCodeName(const char *, const char *, const char *, unsigned int *); // 0x3d1d84
    void initAdditionalConfig(const char *); // 0x3d1e04
    boost::intrusive_ptr<glitch::IReferenceCounted> getShaderCode(const char *) const; // 0x3d2008

    glitch::core::detail::SIDedCollection<boost::intrusive_ptr<glitch::video::IShaderCode>, unsigned short, false, glitch::core::detail::sidedcollection::SEmptyProperties, glitch::core::detail::sidedcollection::SValueTraits> m_unk_40; // +0x40
    glitch::core::stringw *m_unk_68; // +0x68
    unsigned int m_unk_6C; // +0x6C
};
}}
SIZE_IS(glitch::video::ICodeShaderManager, 0x70); // estimated
AT(glitch::video::ICodeShaderManager, m_unk_40, 0x40);
AT(glitch::video::ICodeShaderManager, m_unk_6C, 0x6C);

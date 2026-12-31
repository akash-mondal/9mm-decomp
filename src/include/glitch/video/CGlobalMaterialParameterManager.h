#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/detail/SIDedCollection.h"
#include "glitch/video/SShaderParameterDef.h"
#include "glitch/video/detail/globalmaterialparametermanager.h"

namespace glitch { namespace video {
// size 0x3C
struct CGlobalMaterialParameterManager : glitch::core::detail::SIDedCollection<glitch::video::SShaderParameterDef, unsigned short, false, glitch::video::detail::globalmaterialparametermanager::SPropeties, glitch::video::detail::globalmaterialparametermanager::SValueTraits> {
    CGlobalMaterialParameterManager(glitch::video::IVideoDriver *); // 0x3a7038
    ~CGlobalMaterialParameterManager(); // 0x3a7100
    void dropInternal(unsigned short); // 0x3a6fca
    void grabInternal(unsigned short); // 0x3a6fe4
    unsigned int addParameter(const char *, glitch::video::E_SHADER_PARAMETER_TYPE, glitch::video::E_SHADER_PARAMETER_VALUE_TYPE, unsigned int, unsigned char); // 0x3a72c4
    void clearParameters(); // 0x3a7660

    // used by IMaterialParameters
    const glitch::video::SShaderParameterDef *getParameterDef(unsigned short id) const
    {
        const glitch::video::SShaderParameterDef &def = get(id);
        return def.m_data ? &def : 0;
    }
    char *getParameterBlock() const { return m_unk_2C; }
    enum { TracksParameterChanges = false };
    void setParametersDirty() {}

    glitch::video::IVideoDriver *m_videoDriver; // +0x28
    char *m_unk_2C; // +0x2C, the values, their end and the end of the memory
    char *m_unk_30; // +0x30
    char *m_unk_34; // +0x34
    bool m_unk_38; // +0x38
    bool m_unk_39; // +0x39
    bool m_unk_3A; // +0x3A
};
}}
SIZE_IS(glitch::video::CGlobalMaterialParameterManager, 0x3C);
AT(glitch::video::CGlobalMaterialParameterManager, m_videoDriver, 0x28);
AT(glitch::video::CGlobalMaterialParameterManager, m_unk_34, 0x34);
AT(glitch::video::CGlobalMaterialParameterManager, m_unk_3A, 0x3A);

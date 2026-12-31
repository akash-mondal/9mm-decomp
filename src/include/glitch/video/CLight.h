#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/vector3d.h"
#include "glitch/video/SColorf.h"
#include "glitch/video/STransformationSource.h"

namespace glitch { namespace video {
// size 0x5C
struct CLight {
    CLight(const glitch::video::CLight &, glitch::video::STransformationSource **); // 0x36be7a
    CLight(glitch::video::STransformationSource **); // 0x36bf32
    void serializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *) const; // 0x36bb88
    void deserializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *); // 0x36bd24
    static boost::intrusive_ptr<glitch::video::CLight> allocate(glitch::video::STransformationSource **); // 0x36bfbc
    boost::intrusive_ptr<glitch::video::CLight> clone(glitch::video::STransformationSource **) const; // 0x36bffc

    // only inlined in the original
    void setAmbientColor(const glitch::video::SColorf &color)
    {
        m_ambientColor_10 = color.m_unk_C;
        m_ambientColor_C = color.m_unk_8;
        m_ambientColor_8 = color.m_unk_4;
        m_ambientColor = color.m_unk_0;
    }
    void setDiffuseColor(const glitch::video::SColorf &color) { m_diffuseColor = color; }
    void setSpecularColor(const glitch::video::SColorf &color)
    {
        m_specularColor_30 = color.m_unk_C;
        m_specularColor_2C = color.m_unk_8;
        m_specularColor_28 = color.m_unk_4;
        m_specularColor = color.m_unk_0;
    }
    void setAttenuation(const glitch::core::vector3df &attenuation) { m_unk_34 = attenuation; }
    void setRadius(float radius) { m_radius = radius; }
    void setConeAngles(float inner, float outer)
    {
        m_innerConeAngle = inner;
        m_outerConeAngle = outer;
    }
    void setFalloff(float falloff) { m_falloff = falloff; }
    void setType(unsigned short type) { m_type = type; }
    void setCastShadows(bool cast) { m_castShadows = cast; }

    unsigned int m_unk_0; // +0x0
    float m_ambientColor; // +0x4
    float m_ambientColor_8; // +0x8
    float m_ambientColor_C; // +0xC
    float m_ambientColor_10; // +0x10
    glitch::video::SColorf m_diffuseColor; // +0x14
    float m_specularColor; // +0x24
    float m_specularColor_28; // +0x28
    float m_specularColor_2C; // +0x2C
    float m_specularColor_30; // +0x30
    glitch::core::vector3df m_unk_34; // +0x34
    float m_radius; // +0x40
    float m_innerConeAngle; // +0x44
    float m_outerConeAngle; // +0x48
    float m_falloff; // +0x4C
    glitch::video::STransformationSource m_transformationSource; // +0x50
    unsigned short m_type; // +0x58
    bool m_castShadows; // +0x5A
};
FORCE_INLINE void intrusive_ptr_release(const CLight *light)
{
    if (--const_cast<CLight *>(light)->m_unk_0 == 0)
        delete light;
}
}}
SIZE_IS(glitch::video::CLight, 0x5C);
AT(glitch::video::CLight, m_unk_0, 0x0);
AT(glitch::video::CLight, m_specularColor_30, 0x30);
AT(glitch::video::CLight, m_castShadows, 0x5A);

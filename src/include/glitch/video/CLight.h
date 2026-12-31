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
    void setAmbientColor(const glitch::video::SColorf &color) { m_ambientColor = color; }
    void setDiffuseColor(const glitch::video::SColorf &color) { m_diffuseColor = color; }
    void setSpecularColor(const glitch::video::SColorf &color) { m_specularColor = color; }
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
    glitch::video::SColorf m_ambientColor; // +0x4
    glitch::video::SColorf m_diffuseColor; // +0x14
    glitch::video::SColorf m_specularColor; // +0x24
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
AT(glitch::video::CLight, m_castShadows, 0x5A);

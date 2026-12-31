#include "glitch/ps/PSConstants.h"
#include "glitch/video/CLight.h"
#include "glitch/io/IAttributes.h"
#include "glitch/ps/PSHalf.h"
#include "functions.h"
#include "globals.h"
#include <cfloat>

namespace glitch {
namespace io {
template<typename M0>
typename boost::disable_if<boost::is_integral<M0>, void>::type

IAttributes::addEnum(const char *attributeName, M0 enumValue, bool readOnly)
{
    const char *const *names = video::getStringsInternal(static_cast<M0 *>(0));
    addEnum(attributeName, static_cast<int>(enumValue), names, readOnly);
}
}
}
namespace glitch {
namespace io {
template<typename M0>
M0 IAttributes::getEnum(const char *attributeName)
{
    return static_cast<M0>(getEnum(attributeName, video::getStringsInternal(static_cast<M0 *>(0))));
}
}
}

namespace glitch {
namespace video {
boost::intrusive_ptr<CLight> CLight::clone(STransformationSource **source) const
{
    return new CLight(*this, source);
}
}
}

namespace glitch {
namespace video {
boost::intrusive_ptr<CLight> CLight::allocate(STransformationSource **source)
{
    return new CLight(source);
}
}
}

namespace glitch {
namespace video {
void CLight::deserializeAttributes(io::IAttributes *attributes, io::SAttributeReadWriteOptions *options)
{
    m_type = attributes->getEnum<E_LIGHT_TYPE>("Type");
    m_ambientColor = attributes->getColorf("AmbientColor");
    m_diffuseColor = attributes->getColorf("DiffuseColor");
    m_specularColor = attributes->getColorf("SpecularColor");
    m_unk_34 = attributes->getVector3d("Attenuation");
    m_radius = attributes->getFloat("Radius");
    m_innerConeAngle = attributes->getFloat("InnerConeAngle");
    m_outerConeAngle = attributes->getFloat("OuterConeAngle");
    m_falloff = attributes->getFloat("Falloff");
    m_castShadows = attributes->getBool("CastShadows");
}
}
}

namespace glitch {
namespace video {
void CLight::serializeAttributes(io::IAttributes *attributes, io::SAttributeReadWriteOptions *options) const
{
    attributes->addEnum("Type", static_cast<E_LIGHT_TYPE>(m_type), false);
    attributes->addColorf("AmbientColor", m_ambientColor);
    attributes->addColorf("DiffuseColor", m_diffuseColor);
    attributes->addColorf("SpecularColor", m_specularColor);
    attributes->addVector3d("Attenuation", m_unk_34);
    attributes->addFloat("Radius", m_radius);
    attributes->addFloat("InnerConeAngle", m_innerConeAngle);
    attributes->addFloat("OuterConeAngle", m_outerConeAngle);
    attributes->addFloat("Falloff", m_falloff);
    attributes->addBool("CastShadows", m_castShadows);
}
}
}

// place unknown
namespace glitch {
namespace video {
CLight::CLight(STransformationSource **source)
    : m_unk_0(0), m_ambientColor(0.0f, 0.0f, 0.0f), m_diffuseColor(1.0f, 1.0f, 1.0f), m_specularColor(1.0f, 1.0f, 1.0f), m_unk_34(1.0f, 0.0f, 0.0f), m_radius(FLT_MAX),
      m_innerConeAngle(0.0f), m_outerConeAngle(45.0f), m_falloff(2.0f), m_type(ELT_POINT), m_castShadows(true)
{
    if (!source)
        m_transformationSource.detach();
    else
        *source = &m_transformationSource;
}
}
}

namespace glitch {
namespace video {
CLight::CLight(const CLight &other, STransformationSource **source)
    : m_unk_0(0), m_ambientColor(other.m_ambientColor), m_diffuseColor(other.m_diffuseColor), m_specularColor(other.m_specularColor), m_unk_34(other.m_unk_34),
      m_radius(other.m_radius), m_innerConeAngle(other.m_innerConeAngle), m_outerConeAngle(other.m_outerConeAngle), m_falloff(other.m_falloff), m_type(other.m_type),
      m_castShadows(other.m_castShadows)
{
    if (!source)
        m_transformationSource.detach();
    else
        *source = &m_transformationSource;
}
}
}

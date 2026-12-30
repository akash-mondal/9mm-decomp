#include "game/CTemplatePortal.h"
#include "game/CComponentBase.h"
#include "functions.h"
#include "globals.h"
#include "game/CZonePortal.h"
#include "game/CMemoryStream.h"
#include "glitch/scene/SViewFrustum.h"
#include "glitch/IDevice.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/core/plane3d.h"
#include "glitch/core/triangle3d.h"
#include "glitch/core/vector4d.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/CMaterialRenderer.h"
#include "glitch/video/CMaterialRendererManager.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/video/SColor.h"

extern "C" void fn_0044465c(void *, void *);
namespace std {
template <>
_Rb_tree<const CZonePortal *, const CZonePortal *, _Identity<const CZonePortal *>, less<const CZonePortal *>, allocator<const CZonePortal *> >::~_Rb_tree()
{
    fn_0044465c(this, _M_begin());
}
}
extern glitch::IDevice *g_device;
static const float kPlaneEpsilon = 0.000001f;
namespace glitch {
namespace video {
namespace detail {
template<typename T>
struct SIsValidSetMaterialParamaterOverload;
}
}
}
namespace glitch {
namespace video {
namespace detail {
template<>
struct SIsValidSetMaterialParamaterOverload<glitch::core::vector4d<float> > {
    static const bool value = true;
};
}
}
}

static inline int ClassifyPointRelation(const glitch::core::plane3df &plane, const glitch::core::vector3df &point)
{
    float dist = plane.Normal.X * point.X + plane.Normal.Y * point.Y + plane.Normal.Z * point.Z + plane.D;
    if (dist < -kPlaneEpsilon) {
        return 1; // back
    }
    if (dist > kPlaneEpsilon) {
        return 0; // front
    }
    return 2; // planar
}

void CTemplatePortal::Load(CMemoryStream *stream)
{
    CComponentBase::Load(stream);
    CComponentZonesLink::Load(stream);
    CComponentBuiltinPlane::Load(stream);
}

CTemplatePortal::CTemplatePortal()
{
}

CZonePortal::~CZonePortal()
{
    delete m_templatePortal;
    m_templatePortal = NULL;
}

void CZonePortal::Draw()
{
    glitch::video::IVideoDriver *driver = reinterpret_cast<glitch::video::IVideoDriver *>(g_device->m_nullDriver);

    glitch::core::matrix4 identity(glitch::core::matrix4::E_CONSTRUCTOR_1);
    driver->setTransform(static_cast<glitch::video::E_TRANSFORMATION_STATE>(1), identity);
    driver->getDepthTestEnable();

    boost::intrusive_ptr<glitch::video::CMaterial> material =
        driver->m_unk_B4->getMaterialInstance(static_cast<glitch::video::E_MATERIAL_TYPE>(2), true);

    glitch::core::vector4d<float> color;
    color.X = 0.0f;
    color.Y = 1.0f;
    color.Z = 0.0f;
    color.W = 1.0f;

    unsigned short paramId = material->m_unk_4->getParameterID(static_cast<glitch::video::E_SHADER_PARAMETER_TYPE>(6), 0);
    reinterpret_cast<glitch::video::detail::IMaterialParameters<glitch::video::CMaterial, glitch::ISharedMemoryBlockHeader<glitch::video::CMaterial> > *>(material.get())->setParameterCvt(paramId, 0, color);

    driver->setMaterial(material, static_cast<const boost::intrusive_ptr<glitch::video::CVertexAttributeMap> *>(0));

    glitch::core::triangle3df tri1;
    tri1.pointA = m_unk_10;
    tri1.pointB = m_unk_1C;
    tri1.pointC = m_unk_28;

    glitch::core::triangle3df tri2;
    tri2.pointA = m_unk_10;
    tri2.pointB = m_unk_28;
    tri2.pointC = m_unk_34;

    glitch::video::SColor white;
    white.Red = 0xff;
    white.Green = 0xff;
    white.Blue = 0xff;
    white.Alpha = 0xff;
    driver->draw3DTriangle(tri1, white);
    driver->draw3DTriangle(tri2, white);
}

bool CZonePortal::PassedTroughPortal(
    const glitch::core::vector3df &from,
    const glitch::core::vector3df &to,
    glitch::core::vector3df *outIntersection)
{
    if (!m_unk_C) {
        return false;
    }

    int relFrom = ClassifyPointRelation(m_unk_5C, from);
    int relTo = ClassifyPointRelation(m_unk_5C, to);

    if ((relFrom == 0 && relTo == 1) || (relFrom == 1 && relTo == 0)) {
        glitch::core::vector3df intersection(0.0f, 0.0f, 0.0f);
        glitch::core::vector3df lineVect(to.X - from.X, to.Y - from.Y, to.Z - from.Z);
        if (!m_unk_5C.getIntersectionWithLine(from, lineVect, intersection)) {
            return false;
        }
        if (outIntersection) {
            outIntersection->X = intersection.X;
            outIntersection->Y = intersection.Y;
            outIntersection->Z = intersection.Z;
        }
        if (isOnSameSide(intersection, m_unk_28, m_unk_1C, m_unk_10) &&
            isOnSameSide(intersection, m_unk_34, m_unk_28, m_unk_1C) &&
            isOnSameSide(intersection, m_unk_10, m_unk_34, m_unk_28)) {
            return isOnSameSide(intersection, m_unk_1C, m_unk_10, m_unk_34);
        }
    }
    return false;
}

bool CZonePortal::IntersectsWithFrustum(const glitch::scene::SViewFrustum &frustum) const
{
    if (!m_unk_C) {
        return false;
    }

    const glitch::core::plane3df *planes = &frustum.m_unk_C;
    for (int i = 5; i >= 0; --i) {
        if (i == 1) {
            continue;
        }
        if (ClassifyPointRelation(planes[i], m_unk_10) == 0 &&
            ClassifyPointRelation(planes[i], m_unk_1C) == 0 &&
            ClassifyPointRelation(planes[i], m_unk_28) == 0 &&
            ClassifyPointRelation(planes[i], m_unk_34) == 0) {
            return false;
        }
    }
    return true;
}

void CZonePortal::Create(CMemoryStream *stream)
{
    m_templatePortal = new CTemplatePortal();
    m_templatePortal->Load(stream);
}

void CZonePortal::SaveSave(CMemoryStream *stream)
{
    stream->Write(m_unk_C);
}

void CZonePortal::SaveLoad(CMemoryStream *stream)
{
    stream->Read(m_unk_C);
}

int CZonePortal::GetAmbianceCrossfadeDistance()
{
    return m_templatePortal->m_unk_10;
}

CZonePortal::CZonePortal()
{
    m_unk_C = true;
    glitch::core::vector3df *point = &m_unk_10;
    for (int i = 0; i < 4; ++i, ++point)
    {
        point->X = 0.0f;
        point->Y = 0.0f;
        point->Z = 0.0f;
    }
    m_unk_40 = 0.0f;
    m_unk_44 = 0.0f;
    m_unk_48 = 0.0f;
    m_unk_4C = NULL;
    m_unk_50 = NULL;
    m_unk_5C.Normal = glitch::core::vector3df(0.0f, 1.0f, 0.0f);
    m_unk_5C.D = -0.0f;
}

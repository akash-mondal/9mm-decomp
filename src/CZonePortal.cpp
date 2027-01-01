// Gameplay/Core/Zones/ZonePortal.cpp
#define ZONES_MANAGER_FILE "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Zones/ZonesManager.h"
#include "glitch/ps/PSConstants.h"
#include "functions.h"
#include "globals.h"
#include "game/CZonePortal.h"
#include "game/CComponentBase.h"
#include "game/CMemoryStream.h"
#include "game/CTemplatePortal.h"
#include "game/CZone.h"
#include "game/CZonesManager.h"
#include "glitch/IDevice.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/core/plane3d.h"
#include "glitch/core/triangle3d.h"
#include "glitch/core/vector4d.h"
#include "glitch/scene/SViewFrustum.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/CMaterialRenderer.h"
#include "glitch/video/CMaterialRendererManager.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/video/SColor.h"
#include <cstdio>

enum { VERTEX_COUNT = 4 };

extern glitch::IDevice *g_device;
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


// SViewFrustum with its six planes as the array that the loops need
struct FrustumView {
    glitch::core::vector3df cameraPosition;
    glitch::core::plane3df planes[6];
    glitch::core::aabbox3df boundingBox;
};

static inline const FrustumView &GetView(const glitch::scene::SViewFrustum &frustum)
{
    return reinterpret_cast<const FrustumView &>(frustum);
}

namespace glitch { namespace core {

template <typename T>
bool plane3d<T>::getIntersectionWithPlane(const plane3d<T> &other, vector3d<T> &outLinePoint, vector3d<T> &outLineVect) const
{
    const T fn00 = Normal.getLength();
    const T fn01 = Normal.dotProduct(other.Normal);
    const T fn11 = other.Normal.getLength();
    const double det = fn00 * fn11 - fn01 * fn01;
    if (__builtin_fabs(det) < ROUNDING_ERROR_64)
        return false;

    const double invdet = 1.0 / det;
    const double fc0 = (fn11 * -D + fn01 * other.D) * invdet;
    const double fc1 = (fn00 * -other.D + fn01 * D) * invdet;
    outLineVect = other.Normal.crossProduct(Normal);
    outLinePoint = Normal * (T)fc0 + other.Normal * (T)fc1;
    return true;
}

template <typename T>
bool plane3d<T>::getIntersectionWithPlanes(const plane3d<T> &o1, const plane3d<T> &o2, vector3d<T> &outPoint) const
{
    vector3d<T> linePoint, lineVect;
    if (getIntersectionWithPlane(o1, linePoint, lineVect))
        return o2.getIntersectionWithLine(linePoint, lineVect, outPoint);
    return false;
}

} }

bool CZonePortal::isOnSameSide(const glitch::core::vector3df &p1, const glitch::core::vector3df &p2, const glitch::core::vector3df &a, const glitch::core::vector3df &b)
{
    const glitch::core::vector3df bminusa = b - a;
    const glitch::core::vector3df n = -bminusa;
    const glitch::core::vector3df ap1 = p1 - a;
    const glitch::core::vector3df ap2 = p2 - a;
    const glitch::core::vector3df cp1(n.Y * ap1.Z - n.Z * ap1.Y, n.Z * ap1.X - n.X * ap1.Z, n.X * ap1.Y - n.Y * ap1.X);
    const glitch::core::vector3df cp2(n.Y * ap2.Z - n.Z * ap2.Y, n.Z * ap2.X - n.X * ap2.Z, n.X * ap2.Y - n.Y * ap2.X);
    return cp1.dotProduct(cp2) >= 0.0f;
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

CZonePortal::CZonePortal()
    : m_unk_C(true)
    , m_center(0.0f, 0.0f, 0.0f)
    , m_unk_4C(NULL)
    , m_unk_50(NULL)
{
}

CZonePortal::~CZonePortal()
{
    if (m_templatePortal) {
        delete m_templatePortal;
        m_templatePortal = NULL;
    }
}

void CZonePortal::Init()
{
    m_unk_8 = m_templatePortal->CComponentBase::m_unk_4;

    glitch::core::matrix4 transformation;
    transformation.setRotationRadians(m_templatePortal->m_unk_14 * glitch::core::DEGTORAD);
    transformation.postScale(m_templatePortal->m_unk_20);
    const glitch::core::vector3df &position = m_templatePortal->CComponentBase::m_unk_8;
    transformation.setDefinitelyIdentityMatrix(false);
    transformation.M[12] = position.X;
    transformation.M[13] = position.Y;
    transformation.M[14] = position.Z;

    const glitch::core::vector2df &size = m_templatePortal->CComponentBuiltinPlane::m_unk_4;
    m_vertices[0] = glitch::core::vector3df(size.X * 0.5f, size.Y * 0.5f, 0.0f);
    m_vertices[1] = glitch::core::vector3df(size.X * -0.5f, size.Y * 0.5f, 0.0f);
    m_vertices[2] = glitch::core::vector3df(size.X * -0.5f, size.Y * -0.5f, 0.0f);
    m_vertices[3] = glitch::core::vector3df(size.X * 0.5f, size.Y * -0.5f, 0.0f);
    transformation.transformVect(m_vertices[0]);
    transformation.transformVect(m_vertices[1]);
    transformation.transformVect(m_vertices[2]);
    transformation.transformVect(m_vertices[3]);
    m_center = (m_vertices[0] + m_vertices[1] + m_vertices[2] + m_vertices[3]) * 0.25f;
    m_unk_5C = glitch::core::plane3df(m_vertices[0], m_vertices[1], m_vertices[2]);

    m_unk_50 = NULL;
    m_unk_4C = NULL;
    m_unk_54 = m_templatePortal->CComponentZonesLink::m_unk_4;
    m_unk_58 = m_templatePortal->CComponentZonesLink::m_unk_8;
    m_unk_C = m_templatePortal->m_unk_2C;
    m_unk_D = m_templatePortal->CComponentZonesLink::m_unk_C;
    m_unk_4C = CZonesManager::GetInstance()->FindZone(m_unk_54);
    m_unk_50 = CZonesManager::GetInstance()->FindZone(m_unk_58);
    if (!(m_unk_4C && m_unk_50))
        printf("assert %s failed(%d) %s\n", "m_zone1 && m_zone2", 0x65, "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Zones/ZonePortal.cpp");
    m_unk_4C->AddPortal(this);
    m_unk_50->AddPortal(this);
    m_unk_6C.clear();
}

static inline void RecalculateBoundingBox(glitch::scene::SViewFrustum &frustum)
{
    glitch::core::vector3df point(0.0f, 0.0f, 0.0f);
    glitch::core::aabbox3df &box = reinterpret_cast<FrustumView &>(frustum).boundingBox;
    box.reset(frustum.m_unk_0);
    if (frustum.m_planes[glitch::scene::SViewFrustum::PLANE_FAR].getIntersectionWithPlanes(frustum.m_planes[glitch::scene::SViewFrustum::PLANE_TOP], frustum.m_planes[glitch::scene::SViewFrustum::PLANE_LEFT], point))
        box.addInternalPoint(point);
    if (frustum.m_planes[glitch::scene::SViewFrustum::PLANE_FAR].getIntersectionWithPlanes(frustum.m_planes[glitch::scene::SViewFrustum::PLANE_TOP], frustum.m_planes[glitch::scene::SViewFrustum::PLANE_RIGHT], point))
        box.addInternalPoint(point);
    if (frustum.m_planes[glitch::scene::SViewFrustum::PLANE_FAR].getIntersectionWithPlanes(frustum.m_planes[glitch::scene::SViewFrustum::PLANE_BOTTOM], frustum.m_planes[glitch::scene::SViewFrustum::PLANE_LEFT], point))
        box.addInternalPoint(point);
    if (frustum.m_planes[glitch::scene::SViewFrustum::PLANE_FAR].getIntersectionWithPlanes(frustum.m_planes[glitch::scene::SViewFrustum::PLANE_BOTTOM], frustum.m_planes[glitch::scene::SViewFrustum::PLANE_RIGHT], point))
        box.addInternalPoint(point);
}

bool CZonePortal::IntersectsFrustum(glitch::scene::SViewFrustum &frustum) const
{
    if (!m_unk_C)
        return false;

    int crossedPlanes[VERTEX_COUNT];
    int crossedCount = 0;
    for (int i = 5; i >= 0; --i) {
        if (i == 1)
            continue;
        const glitch::core::plane3df &plane = GetView(frustum).planes[i];
        const int relation0 = plane.classifyPointRelation(m_vertices[0]);
        const int relation1 = plane.classifyPointRelation(m_vertices[1]);
        const int relation2 = plane.classifyPointRelation(m_vertices[2]);
        const int relation3 = plane.classifyPointRelation(m_vertices[3]);
        if (relation0 != glitch::core::ISREL3D_BACK && relation1 != glitch::core::ISREL3D_BACK && relation2 != glitch::core::ISREL3D_BACK && relation3 != glitch::core::ISREL3D_BACK)
            return false;
        if (i >= 2 && i <= 5 && relation0 == glitch::core::ISREL3D_BACK && relation1 == glitch::core::ISREL3D_BACK && relation2 == glitch::core::ISREL3D_BACK && relation3 == glitch::core::ISREL3D_BACK)
            crossedPlanes[crossedCount++] = i;
    }
    if (crossedCount == 0)
        return true;

    glitch::core::plane3df portalPlanes[VERTEX_COUNT];
    bool isUsed[VERTEX_COUNT];
    for (int i = 0; i < VERTEX_COUNT; ++i) {
        const int next = i == 3 ? 0 : i + 1;
        const glitch::core::vector3df toNext = m_vertices[next] - frustum.m_unk_0;
        const glitch::core::vector3df toVertex = m_vertices[i] - frustum.m_unk_0;
        glitch::core::vector3df normal = toNext.crossProduct(toVertex).normalize();
        portalPlanes[i].Normal = normal;
        portalPlanes[i].setPlane(frustum.m_unk_0, normal);
        if (portalPlanes[i].classifyPointRelation(m_center) == glitch::core::ISREL3D_FRONT)
            portalPlanes[i].setPlane(frustum.m_unk_0, -portalPlanes[i].Normal);
        isUsed[i] = false;
    }

    for (int i = 0; i < crossedCount; ++i) {
        const int crossed = crossedPlanes[i];
        int best = -1;
        float bestCosine = -1.0f;
        for (int k = 0; k < VERTEX_COUNT; ++k) {
            if (!isUsed[k]) {
                const float cosine = GetView(frustum).planes[crossed].Normal.dotProduct(portalPlanes[k].Normal);
                if (cosine > bestCosine) {
                    best = k;
                    bestCosine = cosine;
                }
            }
        }
        if (best >= 0) {
            reinterpret_cast<FrustumView &>(frustum).planes[crossed] = portalPlanes[best];
            isUsed[best] = true;
        }
    }
    glitch::core::aabbox3df &box = frustum.m_unk_6C;
    box.reset(frustum.m_unk_0);
    box.addInternalPoint(frustum.getFarLeftUp());
    return true;
}

void CZonePortal::Draw()
{
    glitch::video::IVideoDriver *driver = reinterpret_cast<glitch::video::IVideoDriver *>(g_device->m_nullDriver);
    glitch::core::matrix4 identity;
    driver->setTransform(static_cast<glitch::video::E_TRANSFORMATION_STATE>(1), identity);
    driver->getDepthTestEnable();

    boost::intrusive_ptr<glitch::video::CMaterial> material = driver->m_unk_B4->getMaterialInstance(static_cast<glitch::video::E_MATERIAL_TYPE>(2), true);
    const glitch::core::vector4d<float> color(0.0f, 1.0f, 0.0f, 1.0f);
    reinterpret_cast<glitch::video::detail::IMaterialParameters<glitch::video::CMaterial, glitch::ISharedMemoryBlockHeader<glitch::video::CMaterial> > *>(material.get())->setParameterCvt(
        material->m_unk_4->getParameterID(static_cast<glitch::video::E_SHADER_PARAMETER_TYPE>(6), 0), 0, color);
    driver->setMaterial(material, static_cast<const boost::intrusive_ptr<glitch::video::CVertexAttributeMap> *>(0));

    const glitch::core::triangle3df upper(m_vertices[0], m_vertices[1], m_vertices[2]);
    const glitch::core::triangle3df lower(m_vertices[0], m_vertices[2], m_vertices[3]);
    driver->draw3DTriangle(upper, glitch::video::SColor(0xff, 0xff, 0xff, 0xff));
    driver->draw3DTriangle(lower, glitch::video::SColor(0xff, 0xff, 0xff, 0xff));
}

bool CZonePortal::PassedTroughPortal(const glitch::core::vector3df &from, const glitch::core::vector3df &to, glitch::core::vector3df *outIntersection)
{
    if (!m_unk_C)
        return false;

    const int fromRelation = m_unk_5C.classifyPointRelation(from);
    const int toRelation = m_unk_5C.classifyPointRelation(to);
    if ((fromRelation == glitch::core::ISREL3D_FRONT && toRelation == glitch::core::ISREL3D_BACK)
        || (fromRelation == glitch::core::ISREL3D_BACK && toRelation == glitch::core::ISREL3D_FRONT)) {
        glitch::core::vector3df intersection(0.0f, 0.0f, 0.0f);
        if (m_unk_5C.getIntersectionWithLine(from, to - from, intersection)) {
            if (outIntersection)
                *outIntersection = intersection;
            return isOnSameSide(intersection, m_vertices[2], m_vertices[1], m_vertices[0])
                && isOnSameSide(intersection, m_vertices[3], m_vertices[2], m_vertices[1])
                && isOnSameSide(intersection, m_vertices[0], m_vertices[3], m_vertices[2])
                && isOnSameSide(intersection, m_vertices[1], m_vertices[0], m_vertices[3]);
        }
    }
    return false;
}

bool CZonePortal::IntersectsWithFrustum(const glitch::scene::SViewFrustum &frustum) const
{
    if (!m_unk_C)
        return false;

    for (int i = 5; i >= 0; --i) {
        if (i == 1)
            continue;
        const glitch::core::plane3df &plane = GetView(frustum).planes[i];
        if (plane.classifyPointRelation(m_vertices[0]) == glitch::core::ISREL3D_FRONT
            && plane.classifyPointRelation(m_vertices[1]) == glitch::core::ISREL3D_FRONT
            && plane.classifyPointRelation(m_vertices[2]) == glitch::core::ISREL3D_FRONT
            && plane.classifyPointRelation(m_vertices[3]) == glitch::core::ISREL3D_FRONT)
            return false;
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

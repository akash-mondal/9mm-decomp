#define COPIES_OF_HEADER_BODIES // the functions named here stand in the header; this file carries their copies: CMaterial::operator<
#include "game/C9mmSceneManager.h"
#include "glitch/collada/CCameraSceneNode.h"
#include "functions.h"
#include "globals.h"
#include "game/CLevel.h"
#include "glitch/scene/ISceneNode.h"
#include "glitch/IReferenceCounted.h"
#include "glitch/scene/SViewFrustum.h"
#include "glitch/video/CMaterial.h"
#include <cstring>

namespace {

bool boxOverlaps(const glitch::core::aabbox3df &a, const glitch::core::aabbox3df &b)
{
    return a.MinEdge.X <= b.MaxEdge.X && a.MinEdge.Y <= b.MaxEdge.Y && a.MinEdge.Z <= b.MaxEdge.Z &&
           b.MinEdge.X <= a.MaxEdge.X && b.MinEdge.Y <= a.MaxEdge.Y && b.MinEdge.Z <= a.MaxEdge.Z;
}

// The corner that is farthest behind the plane decides
bool planeRejectsBox(const glitch::scene::SViewFrustum &frustum, int i, const glitch::core::aabbox3df &box)
{
    const glitch::core::vector3df corner(frustum.m_planes[i].Normal.X >= 0.0f ? box.MinEdge.X : box.MaxEdge.X,
                                         frustum.m_planes[i].Normal.Y >= 0.0f ? box.MinEdge.Y : box.MaxEdge.Y,
                                         frustum.m_planes[i].Normal.Z >= 0.0f ? box.MinEdge.Z : box.MaxEdge.Z);
    return frustum.m_planes[i].Normal.dotProduct(corner) + frustum.m_planes[i].D > 0.0f;
}

}

glitch::scene::CSceneManager::SDefaultNodeEntry::SDefaultNodeEntry(
    glitch::scene::ISceneNode *n,
    boost::intrusive_ptr<glitch::video::CMaterial> m,
    void *data,
    int order)
    : m_unk_0(n)
    , m_unk_4(data)
    , m_material(m)
{
    if (order != 0x7fffffff)
        m_unk_C = order;
    else
        m_unk_C = m_unk_0->getRenderingLayer();
}

bool glitch::scene::CSceneManager::SDefaultNodeEntry::operator<(
    const glitch::scene::CSceneManager::SDefaultNodeEntry &other) const
{
    const boost::intrusive_ptr<const glitch::video::CMaterial> otherMaterial(other.m_material.get(), true);
    if (m_unk_C > other.m_unk_C)
        return true;
    if (m_unk_C != other.m_unk_C)
        return false;
    const glitch::video::CMaterial *a = m_material.get();
    const glitch::video::CMaterial *b = otherMaterial.get();
    if (a != NULL) {
        if (b != NULL) {
            if (*m_material.get() == *otherMaterial.get()) {
                const int mine = static_cast<int>(m_unk_0->getRenderVertexCount(m_unk_4));
                const int theirs = static_cast<int>(other.m_unk_0->getRenderVertexCount(other.m_unk_4));
                return mine < theirs;
            }
            return *m_material.get() < *otherMaterial.get();
        }
    } else if (b == NULL) {
        return m_unk_0 < other.m_unk_0;
    }
    return a < b;
}

bool glitch::video::CMaterial::equals(unsigned char technique, const glitch::video::CMaterial &other, unsigned char otherTechnique) const
{
    if (((m_stateWithoutRenderState.m_unk_2 >> technique) & 1) != 0)
        updateHashCode(technique);
    unsigned int hash = m_unk_C[technique];
    if (((other.m_stateWithoutRenderState.m_unk_2 >> otherTechnique) & 1) != 0)
        other.updateHashCode(otherTechnique);
    if (hash == other.m_unk_C[otherTechnique]) {
        unsigned char passCount = m_unk_4->getTechnique(technique).m_unk_4;
        if (passCount == other.m_unk_4->getTechnique(otherTechnique).m_unk_4) {
            for (unsigned int i = 0; i != passCount; ++i) {
                const glitch::video::SRenderPass &pa = m_unk_4->getRenderPass(technique, i);
                const glitch::video::SRenderPass &pb = other.m_unk_4->getRenderPass(otherTechnique, i);
                if (pa.m_shader.get() != pb.m_shader.get() || std::memcmp(&pa, &pb, 0x20) != 0)
                    return false;
            }
            return areParametersEqual(technique, passCount, other, otherTechnique);
        }
    }
    return false;
}

bool glitch::scene::SViewFrustum::intersects3(const glitch::core::aabbox3df &aabbox3df2) const
{
    if (boxOverlaps(m_unk_6C, aabbox3df2)) {
        return intersectsWithoutBoxTest3(aabbox3df2);
    }
    return false;
}

static inline bool isInFrontOfPlanes(const glitch::scene::SViewFrustum &frustum, const glitch::core::aabbox3df &box)
{
    for (int i = 0; i != glitch::scene::SViewFrustum::PLANE_COUNT; ++i) {
        if (planeRejectsBox(frustum, i, box)) {
            return false;
        }
    }
    return true;
}

bool glitch::scene::SViewFrustum::intersects(const glitch::core::aabbox3df &other) const
{
    if (boxOverlaps(m_unk_6C, other)) {
        return isInFrontOfPlanes(*this, other);
    }
    return false;
}

static inline bool rejectsPlaneM(const glitch::scene::SViewFrustum &frustum, int i, const glitch::core::aabbox3df &box)
{
    const float minZ = box.MinEdge.Z;
    const float maxZ = box.MaxEdge.Z;
    const glitch::core::plane3df &p = frustum.m_planes[i];
    const float z = p.Normal.Z >= 0.0f ? minZ : maxZ;
    const float y = p.Normal.Y >= 0.0f ? box.MinEdge.Y : box.MaxEdge.Y;
    const float x = p.Normal.X >= 0.0f ? box.MinEdge.X : box.MaxEdge.X;
    return p.Normal.X * x + p.Normal.Y * y + p.Normal.Z * z + p.D > 0.0f;
}

bool glitch::scene::SViewFrustum::intersectsWithoutBoxTest3(const glitch::core::aabbox3df &other) const
{
    if (rejectsPlaneM(*this, PLANE_LEFT, other)) {
        return false;
    }
    if (rejectsPlaneM(*this, PLANE_RIGHT, other)) {
        return false;
    }
    return !rejectsPlaneM(*this, PLANE_FAR, other);
}

C9mmSceneManager::~C9mmSceneManager()
{
    reinterpret_cast<glitch::IReferenceCounted *>(reinterpret_cast<int>(m_globalRootSceneNode) + *reinterpret_cast<int *>(*reinterpret_cast<int *>(m_globalRootSceneNode) + -0xc))->drop();
}

void C9mmSceneManager::switchToNormalCamera()
{
    CLevel::GetLevel()->m_gameCamera->ActivateFromCurrentCamera();
    glitch::scene::ISceneNode *sceneNode = CLevel::GetLevel()->m_gameCamera->GetSceneNode();
    sceneNode->setVisible(1);
    m_unk_1AB = 0;
}

void C9mmSceneManager::switchToCinematicCamera(glitch::collada::CCameraSceneNode *cameraSceneNode)
{
    setActiveCamera(cameraSceneNode);
    m_unk_1AB = 1;
}

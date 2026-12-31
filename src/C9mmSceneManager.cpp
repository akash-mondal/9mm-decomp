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

bool planeRejectsBox(const glitch::core::plane3df &plane, const glitch::core::aabbox3df &box)
{
    const float x = plane.Normal.X >= 0.0f ? box.MinEdge.X : box.MaxEdge.X;
    const float y = plane.Normal.Y >= 0.0f ? box.MinEdge.Y : box.MaxEdge.Y;
    const float z = plane.Normal.Z >= 0.0f ? box.MinEdge.Z : box.MaxEdge.Z;
    return x * plane.Normal.X + y * plane.Normal.Y + z * plane.Normal.Z + plane.D > 0.0f;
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
    , m_unk_C(order == 0x7fffffff ? n->getRenderingLayer() : order)
{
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
    if (a == NULL || b == NULL) {
        if (a == NULL && b == NULL)
            return m_unk_0 < other.m_unk_0;
        return a < b;
    }
    if (a->getHashCode() == b->getHashCode()) {
        const int mine = static_cast<int>(m_unk_0->getRenderVertexCount(m_unk_4));
        const int theirs = static_cast<int>(other.m_unk_0->getRenderVertexCount(other.m_unk_4));
        return mine < theirs;
    }
    return *a < *b;
}

bool glitch::video::CMaterial::operator<(const glitch::video::CMaterial &other) const
{
    const unsigned char technique = getTechnique();
    const unsigned char otherTechnique = other.getTechnique();

    if (((m_stateWithoutRenderState.m_unk_2 >> technique) & 1) != 0) {
        updateHashCode(technique);
    }
    const unsigned int hash = m_unk_C[technique];

    if (((other.m_stateWithoutRenderState.m_unk_2 >> otherTechnique) & 1) != 0) {
        other.updateHashCode(otherTechnique);
    }
    const unsigned int otherHash = other.m_unk_C[otherTechnique];

    if (hash == otherHash) {
        const unsigned char count = m_unk_4->m_unk_18[technique].m_unk_4;
        const unsigned char otherCount = other.m_unk_4->m_unk_18[otherTechnique].m_unk_4;
        if (count == otherCount) {
            return compare(technique, count, other, otherTechnique);
        }
        return count < otherCount;
    }
    return hash < otherHash;
}

bool glitch::video::CMaterial::equals(unsigned char technique, const glitch::video::CMaterial &other, unsigned char otherTechnique) const
{
    if (((m_stateWithoutRenderState.m_unk_2 >> technique) & 1) != 0) {
        updateHashCode(technique);
    }
    const unsigned int hash = m_unk_C[technique];
    if (((other.m_stateWithoutRenderState.m_unk_2 >> otherTechnique) & 1) != 0) {
        other.updateHashCode(otherTechnique);
    }
    if (hash != other.m_unk_C[otherTechnique]) {
        return false;
    }

    const glitch::video::STechnique &a = m_unk_4->m_unk_18[technique];
    const glitch::video::STechnique &b = other.m_unk_4->m_unk_18[otherTechnique];
    const unsigned char passCount = a.m_unk_4;
    if (b.m_unk_4 != passCount) {
        return false;
    }
    if (passCount == 0) {
        return areParametersEqual(technique, passCount, other, otherTechnique);
    }
    if (a.m_renderPass[0].m_shader.get() != b.m_renderPass[0].m_shader.get()) {
        return false;
    }
    for (unsigned int i = 0;; ++i) {
        if (std::memcmp(&a.m_renderPass[i].getRenderState(), &b.m_renderPass[i].getRenderState(), 0x20) != 0) {
            return false;
        }
        if (i + 1 == passCount) {
            return areParametersEqual(technique, passCount, other, otherTechnique);
        }
        if (a.m_renderPass[i + 1].m_shader.get() != b.m_renderPass[i + 1].m_shader.get()) {
            return false;
        }
    }
}

bool glitch::scene::SViewFrustum::intersects3(const glitch::core::aabbox3df &aabbox3df2) const
{
    if (boxOverlaps(m_unk_6C, aabbox3df2)) {
        return intersectsWithoutBoxTest3(aabbox3df2);
    }
    return false;
}

bool glitch::scene::SViewFrustum::intersects(const glitch::core::aabbox3df &other) const
{
    if (!boxOverlaps(m_unk_6C, other)) {
        return false;
    }
    const glitch::scene::SViewFrustum::Planes &planes = getPlanes();
    for (int i = 0; i < 6; ++i) {
        if (planeRejectsBox(planes[i], other)) {
            return false;
        }
    }
    return true;
}

bool glitch::scene::SViewFrustum::intersectsWithoutBoxTest3(const glitch::core::aabbox3df &other) const
{
    const glitch::scene::SViewFrustum::Planes &planes = getPlanes();
    if (planeRejectsBox(planes[2], other)) {
        return false;
    }
    if (planeRejectsBox(planes[3], other)) {
        return false;
    }
    return !planeRejectsBox(planes[0], other);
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

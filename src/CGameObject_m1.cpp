#include "game/CGameObject.h"
#include "game/CComponentBuiltinCover.h"
#include "game/CContainerCoverPoint.h"
#include "game/CCoverPoint.h"
#include "glitch/IDevice.h"
#include "glitch/collada/CColladaDatabase.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/core/quaternion.h"
#include "glitch/scene/CMeshBuffer.h"
#include "glitch/scene/CMeshSceneNode.h"
#include "glitch/scene/IMesh.h"
#include "glitch/scene/ISceneNode.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/CMaterialVertexAttributeMap.h"

extern glitch::IDevice *g_device;

static const float kDegToRad = 0.017453292519943295f;

static __attribute__((always_inline)) inline void InitIdentity(glitch::core::matrix4 &mat)
{
    mat.M[0] = 1.0f;  mat.M[1] = 0.0f;  mat.M[2] = 0.0f;  mat.M[3] = 0.0f;
    mat.M[4] = 0.0f;  mat.M[5] = 1.0f;  mat.M[6] = 0.0f;  mat.M[7] = 0.0f;
    mat.M[8] = 0.0f;  mat.M[9] = 0.0f;  mat.M[10] = 1.0f; mat.M[11] = 0.0f;
    mat.M[12] = 0.0f; mat.M[13] = 0.0f; mat.M[14] = 0.0f; mat.M[15] = 1.0f;
    mat.definitelyIdentityMatrix = true;
}

void CGameObject::SetOrientation(
    const glitch::core::vector3df &up,
    const glitch::core::vector3df &forward)
{
    m_unk_A8 = up;
    m_unk_A8.normalize();

    float rightX = m_unk_A8.Y * forward.Z - forward.Y * m_unk_A8.Z;
    float rightY = forward.X * m_unk_A8.Z - forward.Z * m_unk_A8.X;
    float rightZ = m_unk_A8.X * forward.Y - m_unk_A8.Y * forward.X;
    m_unk_9C = rightX;
    m_unk_A0 = rightY;
    m_unk_A4 = rightZ;

    float fwdX = rightY * m_unk_A8.Z - m_unk_A8.Y * rightZ;
    float fwdY = m_unk_A8.X * rightZ - m_unk_A8.Z * rightX;
    float fwdZ = m_unk_A8.Y * rightX - m_unk_A8.X * rightY;
    m_unk_B4 = fwdX;
    m_unk_B8 = fwdY;
    m_unk_BC = fwdZ;

    glitch::core::matrix4 mat(glitch::core::matrix4::E_CONSTRUCTOR_2);
    InitIdentity(mat);
    mat.M[0] = rightX;
    mat.M[1] = rightY;
    mat.M[2] = rightZ;
    mat.M[3] = 0.0f;
    mat.M[4] = m_unk_A8.X;
    mat.M[5] = m_unk_A8.Y;
    mat.M[6] = m_unk_A8.Z;
    mat.M[7] = 0.0f;
    mat.M[8] = fwdX;
    mat.M[9] = fwdY;
    mat.M[10] = fwdZ;
    mat.M[11] = 0.0f;
    mat.M[12] = 0.0f;
    mat.M[13] = 0.0f;
    mat.M[14] = 0.0f;
    mat.M[15] = 1.0f;
    mat.definitelyIdentityMatrix = false;

    m_unk_64 = mat.getRotationDegrees();
    if (m_sceneNode) {
        glitch::core::quaternion quat;
        quat = mat;
        m_sceneNode->setRotation(quat);
    }
}

void CGameObject::CollectNodesWithMaterial_(glitch::scene::ISceneNode *node)
{
    if (node->getType() == 0x6d656164 ||
        node->getType() == 0x73656164 ||
        node->getType() == 0x4d656164) {
        boost::intrusive_ptr<glitch::scene::IMesh> mesh =
            static_cast<glitch::scene::CMeshSceneNode *>(node)->getMesh();

        TMaterialNode matNode;
        matNode.m_unk_0 = reinterpret_cast<int>(node);
        matNode.m_unk_4 = reinterpret_cast<int>(mesh.get());
        matNode.m_unk_8 = node->getRenderingLayer();

        int meshBufCount = static_cast<int>(mesh->getMeshBufferCount());
        for (int i = 0; i < meshBufCount; ++i) {
            TMaterialPack pack;
            pack.m_unk_0 = mesh->getMaterial(static_cast<unsigned int>(i));
            pack.m_unk_4 = mesh->getMaterialVertexAttributeMap(static_cast<unsigned int>(i));

            std::vector<TMaterialPack> packs;
            matNode.m_unk_C.push_back(packs);
            matNode.m_unk_C[i].push_back(pack);
        }

        m_unk_1F4.push_back(matNode);
    }

    for (auto it = node->m_children.begin();
         it != node->m_children.end();
         ++it) {
        CollectNodesWithMaterial_(&(*it));
    }
}

int CGameObject::AddMaterialToAllNodes(const char *colladaFile, const char *materialName)
{
    if (!colladaFile || !materialName || !colladaFile[0] || !materialName[0]) {
        return -1;
    }

    glitch::collada::CColladaDatabase db(
        colladaFile,
        reinterpret_cast<glitch::collada::CColladaFactory *>(
            glitch::collada::CColladaDatabase::DefaultFactory));

    if (!db.m_resFile) {
        return -1;
    }

    boost::intrusive_ptr<glitch::video::CMaterial> material =
        db.constructMaterial(reinterpret_cast<glitch::video::IVideoDriver *>(g_device->m_nullDriver), materialName, NULL);
    if (!material.get()) {
        return -1;
    }

    if (!m_unk_200) {
        CollectNodesWithMaterial_(m_sceneNode);
        m_unk_200 = true;
        m_unk_204 = 1;
    }

    ++m_unk_204;

    for (unsigned int i = 0; i < m_unk_1F4.size(); ++i) {
        TMaterialNode &matNode = m_unk_1F4[i];
        glitch::scene::IMesh *mesh = reinterpret_cast<glitch::scene::IMesh *>(matNode.m_unk_4);
        for (unsigned int j = 0; j < matNode.m_unk_C.size(); ++j) {
            TMaterialPack pack;
            pack.m_unk_0 = material;
            boost::intrusive_ptr<glitch::scene::CMeshBuffer> meshBuf =
                static_cast<glitch::scene::CMeshBuffer *>(mesh->getMeshBuffer(j).get());
            boost::intrusive_ptr<const glitch::video::CVertexStreams> streams(meshBuf->m_unk_8);
            pack.m_unk_4 = glitch::video::CMaterialVertexAttributeMap::allocate(
                material->m_unk_4, streams);
            matNode.m_unk_C[j].push_back(pack);
        }
    }

    return m_unk_204 - 1;
}

void CGameObject::SetRotationQauternion(const glitch::core::quaternion &quat)
{
    glitch::core::matrix4 mat = quat.getMatrix();
    m_unk_64 = mat.getRotationDegrees();
    if (m_unk_64.X > 180.0f) {
        m_unk_64.X -= 360.0f;
    }
    if (m_unk_64.Y > 180.0f) {
        m_unk_64.Y -= 360.0f;
    }
    if (m_unk_64.Z > 180.0f) {
        m_unk_64.Z -= 360.0f;
    }

    m_unk_A8.X = mat.M[0] * 0.0f + mat.M[4] + mat.M[8] * 0.0f;
    m_unk_A8.Y = mat.M[1] * 0.0f + mat.M[5] + mat.M[9] * 0.0f;
    m_unk_A8.Z = mat.M[2] * 0.0f + mat.M[6] + mat.M[10] * 0.0f;

    m_unk_9C = mat.M[0] + mat.M[4] * 0.0f + mat.M[8] * 0.0f;
    m_unk_A0 = mat.M[1] + mat.M[5] * 0.0f + mat.M[9] * 0.0f;
    m_unk_A4 = mat.M[2] + mat.M[6] * 0.0f + mat.M[10] * 0.0f;

    m_unk_B4 = mat.M[0] * 0.0f + mat.M[4] * 0.0f + mat.M[8];
    m_unk_B8 = mat.M[1] * 0.0f + mat.M[5] * 0.0f + mat.M[9];
    m_unk_BC = mat.M[2] * 0.0f + mat.M[6] * 0.0f + mat.M[10];

    if (m_sceneNode) {
        m_sceneNode->setRotation(quat);
    }
}

void CGameObject::InitComponentCover(CComponentBuiltinCover *cover)
{
    if (!cover) {
        return;
    }

    int count = static_cast<int>(cover->m_unk_4.size());
    if (count <= 0) {
        return;
    }

    m_unk_178.reserve(static_cast<unsigned long>(count));
    for (int i = 0; i < count; ++i) {
        CCoverPoint *point = new CCoverPoint(this);

        glitch::core::matrix4 transform(glitch::core::matrix4::E_CONSTRUCTOR_2);
        InitIdentity(transform);
        glitch::core::matrix4 rotMat(glitch::core::matrix4::E_CONSTRUCTOR_2);
        InitIdentity(rotMat);

        glitch::core::vector3df rad;
        rad.X = m_unk_64.X * kDegToRad;
        rad.Y = m_unk_64.Y * kDegToRad;
        rad.Z = m_unk_64.Z * kDegToRad;
        rotMat.setRotationRadians(rad);

        std::memcpy(&transform, &rotMat, 0x41);
        transform.postScale(m_scale);
        transform.M[12] = m_unk_58.X;
        transform.M[13] = m_unk_58.Y;
        transform.M[14] = m_unk_58.Z;
        transform.definitelyIdentityMatrix = false;

        point->InitFrom(&cover->m_unk_4[i], transform, rotMat);
        m_unk_178.push_back(point);
    }
}

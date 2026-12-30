#include "game/CGameObject.h"
#include "game/CComponentMesh.h"
#include "game/CMemoryStream.h"
#include "game/CZonesManager.h"
#include "game/IComponent.h"
#include "game/TMaterial.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/core/quaternion.h"
#include "glitch/scene/ISceneNode.h"

extern glitch::scene::ISceneNode *ConstructColladaScene(const char *);

static const float kDegToRad = 0.017453292519943295f;

static __attribute__((always_inline)) inline void InitIdentity(glitch::core::matrix4 &mat)
{
    mat.M[0] = 1.0f;  mat.M[1] = 0.0f;  mat.M[2] = 0.0f;  mat.M[3] = 0.0f;
    mat.M[4] = 0.0f;  mat.M[5] = 1.0f;  mat.M[6] = 0.0f;  mat.M[7] = 0.0f;
    mat.M[8] = 0.0f;  mat.M[9] = 0.0f;  mat.M[10] = 1.0f; mat.M[11] = 0.0f;
    mat.M[12] = 0.0f; mat.M[13] = 0.0f; mat.M[14] = 0.0f; mat.M[15] = 1.0f;
    mat.definitelyIdentityMatrix = true;
}

static void RotateBasisVector(
    const glitch::core::matrix4 &mat,
    float &x,
    float &y,
    float &z)
{
    float inX = x;
    float inY = y;
    float inZ = z;
    x = inX * mat.M[0] + inY * mat.M[4] + inZ * mat.M[8];
    y = inX * mat.M[1] + inY * mat.M[5] + inZ * mat.M[9];
    z = inX * mat.M[2] + inY * mat.M[6] + inZ * mat.M[10];
}

void CGameObject::SetRotationInternal(const glitch::core::vector3df &rotation)
{
    m_unk_64 = rotation;

    m_unk_9C = 1.0f;
    m_unk_A0 = 0.0f;
    m_unk_A4 = 0.0f;
    m_unk_A8.X = 0.0f;
    m_unk_A8.Y = 1.0f;
    m_unk_A8.Z = 0.0f;
    m_unk_B4 = 0.0f;
    m_unk_B8 = 0.0f;
    m_unk_BC = 1.0f;

    glitch::core::matrix4 mat(glitch::core::matrix4::E_CONSTRUCTOR_2);
    InitIdentity(mat);

    glitch::core::vector3df rad;
    rad.X = rotation.X * kDegToRad;
    rad.Y = rotation.Y * kDegToRad;
    rad.Z = rotation.Z * kDegToRad;
    mat.setRotationRadians(rad);

    RotateBasisVector(mat, m_unk_A8.X, m_unk_A8.Y, m_unk_A8.Z);
    RotateBasisVector(mat, m_unk_9C, m_unk_A0, m_unk_A4);
    RotateBasisVector(mat, m_unk_B4, m_unk_B8, m_unk_BC);
}

void CGameObject::SetRotation(const glitch::core::vector3df &rotation)
{
    m_unk_64 = rotation;

    m_unk_9C = 1.0f;
    m_unk_A0 = 0.0f;
    m_unk_A4 = 0.0f;
    m_unk_A8.X = 0.0f;
    m_unk_A8.Y = 1.0f;
    m_unk_A8.Z = 0.0f;
    m_unk_B4 = 0.0f;
    m_unk_B8 = 0.0f;
    m_unk_BC = 1.0f;

    glitch::core::matrix4 mat(glitch::core::matrix4::E_CONSTRUCTOR_2);
    InitIdentity(mat);

    glitch::core::vector3df rad;
    rad.X = rotation.X * kDegToRad;
    rad.Y = rotation.Y * kDegToRad;
    rad.Z = rotation.Z * kDegToRad;
    mat.setRotationRadians(rad);

    RotateBasisVector(mat, m_unk_A8.X, m_unk_A8.Y, m_unk_A8.Z);
    RotateBasisVector(mat, m_unk_9C, m_unk_A0, m_unk_A4);
    RotateBasisVector(mat, m_unk_B4, m_unk_B8, m_unk_BC);

    if (m_sceneNode) {
        glitch::core::quaternion quat;
        quat = mat;
        m_sceneNode->setRotation(quat);
    }
}

void CGameObject::SaveLoad(CMemoryStream *stream)
{
    Enable(stream->ReadBool());

    glitch::core::vector3df vec = {0.0f, 0.0f, 0.0f};
    stream->Read(vec);
    SetPosition(vec);

    stream->Read(vec);
    SetRotation(vec);

    stream->Read(vec);
    m_scale = vec;
    if (m_sceneNode) {
        m_sceneNode->setScale(vec);
    }

    int zoneId = 0;
    stream->Read(zoneId);
    if (!CZonesManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 86,
               "../../src/Gameplay/Core/Zones/ZonesManager.h");
    }
    CZone *zone = CZonesManager::Singleton->FindZone(zoneId);
    if (zone && m_unk_7C != 0x4e21) {
        SetZone(zone);
    }

    short count = 0;
    stream->Read(count);
    int hint = 0;
    for (short i = count - 1; i >= 0; --i) {
        int type = 0;
        stream->Read(type);
        if (m_unk_D4[hint]->GetType() == type) {
            stream->ReadBlockStart();
            m_unk_D4[hint]->SaveLoad(stream);
            stream->ReadBlockEnd();
            ++hint;
            continue;
        }

        bool found = false;
        for (hint = static_cast<int>(m_unk_D4.size()) - 1; hint >= 0; --hint) {
            if (m_unk_D4[hint]->GetType() == type) {
                stream->ReadBlockStart();
                m_unk_D4[hint]->SaveLoad(stream);
                stream->ReadBlockEnd();
                ++hint;
                found = true;
                break;
            }
        }
        if (!found) {
            stream->SkipBlock();
        }
    }
}

void CGameObject::UpdateRotation()
{
    glitch::core::matrix4 mat(glitch::core::matrix4::E_CONSTRUCTOR_2);
    InitIdentity(mat);

    glitch::core::vector3df rad;
    rad.X = m_unk_64.X * kDegToRad;
    rad.Y = m_unk_64.Y * kDegToRad;
    rad.Z = m_unk_64.Z * kDegToRad;
    mat.setRotationRadians(rad);

    glitch::core::quaternion quat;
    quat = mat;

    glitch::core::vector3df rightAxis = {1.0f, 0.0f, 0.0f};
    glitch::core::vector3df right = quat * rightAxis;
    m_unk_9C = right.X;
    m_unk_A0 = right.Y;
    m_unk_A4 = right.Z;

    glitch::core::vector3df upAxis = {0.0f, 1.0f, 0.0f};
    m_unk_A8 = quat * upAxis;

    glitch::core::vector3df forwardAxis = {0.0f, 0.0f, 1.0f};
    glitch::core::vector3df forward = quat * forwardAxis;
    m_unk_B4 = forward.X;
    m_unk_B8 = forward.Y;
    m_unk_BC = forward.Z;

    if (m_sceneNode) {
        m_sceneNode->setRotation(quat);
    }
}

void CGameObject::InitComponentMesh(CComponentMesh *mesh)
{
    m_unk_88 = mesh->m_unk_4;

    if (!mesh->m_unk_10.empty()) {
        m_unk_1E8.clear();
        size_t pos = 0;
        for (;;) {
            size_t found = mesh->m_unk_10.find(", ", pos);
            if (found == glitch::core::stringc::npos) {
                break;
            }
            glitch::core::stringc token = mesh->m_unk_10.substr(pos, found - pos);
            int id = std::atoi(token.c_str());
            m_unk_1E8.push_back(reinterpret_cast<void *>(id));
            pos = found + 2;
        }

        m_unk_1E4 = !m_unk_1E8.empty();
        if (m_sceneNode) {
            printf("assert %s failed(%d) %s\n", "m_node == NULL", 599,
                   "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/GameObject.cpp");
        }
        m_sceneNode = NULL;
        return;
    }

    if (mesh->m_unk_4.empty()) {
        return;
    }

    m_sceneNode = ConstructColladaScene(mesh->m_unk_4.c_str());
    if (!m_sceneNode) {
        return;
    }

    m_sceneNode->removeAnimators();
    m_sceneNode->setID(m_unk_54);
    m_sceneNode->setPosition(m_unk_58);
    m_sceneNode->setScale(m_scale);

    glitch::core::matrix4 mat(glitch::core::matrix4::E_CONSTRUCTOR_2);
    InitIdentity(mat);

    glitch::core::vector3df rad;
    rad.X = m_unk_64.X * kDegToRad;
    rad.Y = m_unk_64.Y * kDegToRad;
    rad.Z = m_unk_64.Z * kDegToRad;
    mat.setRotationRadians(rad);

    glitch::core::quaternion quat;
    quat = mat;
    m_sceneNode->setRotation(quat);

    m_unk_12C.clear();
    m_unk_98 = 0;
    if (mesh->m_unk_9) {
        m_unk_98 = 1;
    }
    if (mesh->m_unk_A) {
        m_unk_98 |= 2;
    } else if (mesh->m_unk_B) {
        m_unk_98 |= 4;
    } else if (mesh->m_unk_C) {
        m_unk_98 |= 0x10;
    }

    if (m_unk_98) {
        InitMaterials(m_sceneNode);
    }

    if (mesh->m_unk_8) {
        m_unk_98 |= 8;
        BindParamsFromRTT(m_sceneNode);
    }

    char lodName[32];
    for (int i = 0;; ++i) {
        std::snprintf(lodName, sizeof(lodName), "lod_%02d-node", i);
        glitch::scene::ISceneNode *lodNode = m_sceneNode->getSceneNodeFromUID(lodName);
        if (!lodNode) {
            break;
        }
        m_unk_8C.push_back(lodNode);
    }
}

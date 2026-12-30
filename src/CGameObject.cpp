#include "game/CComponentMesh.h"
#include "game/CGameObject.h"
#include "game/CHighwayComponent.h"
#include "game/TMaterial.h"
#include "game/CComponentBase.h"
#include "game/CZone.h"
#include "game/IComponent.h"
#include "glitch/scene/ISceneNode.h"
#include "game/CMemoryStream.h"
#include "game/CZonesManager.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/core/quaternion.h"
#include "game/CComponentBuiltinCover.h"
#include "game/CContainerCoverPoint.h"
#include "game/CCoverPoint.h"
#include "glitch/IDevice.h"
#include "glitch/collada/CColladaDatabase.h"
#include "glitch/scene/CMeshBuffer.h"
#include "glitch/scene/CMeshSceneNode.h"
#include "glitch/scene/IMesh.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/CMaterialVertexAttributeMap.h"
#include "game/CLevel.h"
#include "game/CZoneSceneNode.h"
#include "game/IComponentEventListener.h"
#include "game/GlobalEventManager.h"
#include "glitch/core/triangle3d.h"
#include "glitch/core/vector3d.h"
#include <stdio.h>
#include "game/CAnimationComponent.h"
#include "game/PlayerAnimationComponent.h"
#include "game/NPCAnimationComponent.h"
#include "game/CSoldierAIComponent.h"
#include "game/CEnemySpawnPointComponent.h"
#include "game/CMotionComponent.h"
#include "game/CTargetableComponent.h"
#include "game/CHealthComponent.h"
#include "game/CActorsCollisionComponent.h"
#include "game/CAwarenessComponent.h"
#include "game/CInteractiveComponent.h"
#include "game/CDebugDrawComponent.h"
#include "game/CDestroyableComponent.h"
#include "game/CAffectableComponent.h"
#include "game/Capsule.h"
#include "game/TTarget.h"
#include "game/CDamage.h"
#include "game/PostEffects.h"
#include "glitch/core/vector2d.h"
#include "glitch/video/CMaterialRenderer.h"
#include "glitch/video/ITexture.h"
#include "glitch/video/detail/IMaterialParameters.h"
#include "game/CPool.h"
#include "functions.h"
#include "globals.h"
#include "game/CGroupComponent.h"

extern glitch::scene::ISceneNode *ConstructColladaScene(const char *);
static const float kDegToRad = 0.017453292519943295f;
static inline void InitIdentity(glitch::core::matrix4 &mat)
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
extern glitch::IDevice *g_device;
extern GlobalEventManager** g_005146e0;
extern GlobalEventManager **g_005146e0;
typedef glitch::video::detail::IMaterialParameters<
    glitch::video::CMaterial,
    glitch::ISharedMemoryBlockHeader<glitch::video::CMaterial> > CMaterialParameters;

CGameObject::TMaterialPack &CGameObject::TMaterialPack::operator=(const CGameObject::TMaterialPack &other)
{
    m_unk_0 = other.m_unk_0;
    m_unk_4 = other.m_unk_4;
    return *this;
}

TMaterial::~TMaterial()
{
    m_unk_0 = 0;
    m_unk_8 = 0;
}

HEADER_IMPLICIT(CGameObject::TMaterialPack::~TMaterialPack()
{
})

bool CGameObject::IsVisible()
{
    return m_isVisible;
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

CGameObject::CGameObject(short type)
    : m_unk_1A0(glitch::core::matrix4::E_CONSTRUCTOR_2)
{
    m_pool = 0;
    m_unk_54 = -1;
    m_unk_58 = glitch::core::vector3df(0.0f, 0.0f, 0.0f);
    m_unk_64 = glitch::core::vector3df(0.0f, 0.0f, 0.0f);
    m_scale = glitch::core::vector3df(1.0f, 1.0f, 1.0f);
    m_unk_9C = 0.0f;
    m_unk_A0 = 0.0f;
    m_unk_A4 = 0.0f;
    m_unk_A8 = glitch::core::vector3df(0.0f, 0.0f, 0.0f);
    m_unk_B4 = 0.0f;
    m_unk_B8 = 0.0f;
    m_unk_BC = 0.0f;
    m_unk_C0 = glitch::core::vector3df(0.0f, 0.0f, 0.0f);
    m_unk_7C = type;
    m_isVisible = true;
    m_team = -1;
    m_sceneNode = 0;
    m_unk_CC = 0;
    m_unk_D0 = 0;
    m_animationComponent = 0;
    m_playerAnimationComponent = 0;
    m_unk_EC = 0;
    m_unk_F0 = 0;
    m_enemySpawnPointComponent = 0;
    m_motionComponent = 0;
    m_targetableComponent = 0;
    m_healthComponent = 0;
    m_actorsCollisionComponent = 0;
    m_awarenessComponent = 0;
    m_unk_10C = 0;
    m_interactiveComponent = 0;
    m_debugDrawComponent = 0;
    m_unk_118 = 0;
    m_destroyableComponent = 0;
    m_affectableComponent = 0;
    m_componentBase = 0;
    m_unk_128 = false;
    m_unk_13C = true;
    m_unk_174 = false;
    m_unk_175 = false;
    m_gameObject = 0;
    m_unk_19C = 0;
    m_unk_1E4 = false;
    m_unk_200 = false;
    m_unk_204 = 0;
    m_unk_208 = 0;
    ResetObject();
}

void CGameObject::RotateYaw(float delta)
{
    float angle = m_unk_64.Z + delta;
    while (angle >= 180.0f)
        angle -= 360.0f;
    while (angle < -180.0f)
        angle += 360.0f;
    m_unk_64.Z = angle;
    UpdateRotation();
}

void CGameObject::RotatePitch(float delta)
{
    float angle = m_unk_64.X + delta;
    while (angle >= 180.0f)
        angle -= 360.0f;
    while (angle < -180.0f)
        angle += 360.0f;
    m_unk_64.X = angle;
    UpdateRotation();
}

void CGameObject::RotateRoll(float delta)
{
    float angle = m_unk_64.Y + delta;
    while (angle >= 180.0f)
        angle -= 360.0f;
    while (angle < -180.0f)
        angle += 360.0f;
    m_unk_64.Y = angle;
    UpdateRotation();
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

void CGameObject::Init(CZone* zone)
{
    m_unk_174 = false;
    SetZone(zone);

    if (m_componentBase != 0) {
        InitComponentBase(m_componentBase, m_unk_128);
        if (m_motionComponent != 0 && m_unk_CC != m_unk_D0)
            SetZone(m_unk_D0);
        Enable(m_isVisible);
    }

    if (m_unk_CC != 0)
        m_unk_CC->AddCoverPoints(m_unk_178);

    for (std::vector<IComponent*>::iterator it = m_unk_D4.begin(); it != m_unk_D4.end(); ++it)
        (*it)->Init();

    DetachFromObject();
    m_unk_C0 = m_unk_58;

    if (m_sceneNode != 0)
        m_sceneNode->onAnimate(0);
}

void CGameObject::InitComponentBase(CComponentBase* component, bool flag)
{
    m_componentBase = component;
    m_unk_128 = flag;
    m_unk_54 = component->m_unk_4;
    m_scale = component->m_unk_20;
    m_isVisible = component->m_unk_2C;
    SetPosition(component->m_unk_8);
    SetRotation(component->m_unk_14);
    m_scale = component->m_unk_20;

    if (m_sceneNode != 0)
        m_sceneNode->setScale(component->m_unk_20);

    SetVisible(m_isVisible);
    SwitchMaterials(0);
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

void CGameObject::ReInit(CZone*)
{
    for (std::vector<IComponent*>::iterator it = m_unk_D4.begin(); it != m_unk_D4.end(); ++it)
        (*it)->ReInit();

    DetachFromObject();
    m_unk_C0 = m_unk_58;
}

void CGameObject::DetachFromObject()
{
    if (m_gameObject == 0)
        return;

    glitch::core::vector3df position = m_sceneNode->getAbsolutePosition();
    glitch::core::vector3df rotation = m_sceneNode->getAbsoluteTransformation().getRotationDegrees();
    SetPosition(position);
    SetRotation(rotation);
    m_unk_19C = 0;
    m_gameObject = 0;
}

void CGameObject::UpdateAttachToObject()
{
    if (m_gameObject == 0)
        return;

    m_gameObject->m_sceneNode->updateAbsolutePosition(true);
    glitch::core::matrix4 transform = m_unk_19C->getAbsoluteTransformation() * m_unk_1A0;
    SetPosition(glitch::core::vector3df(transform.M[12], transform.M[13], transform.M[14]));
    SetRotation(transform.getRotationDegrees());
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

void CGameObject::AttachToObject(CGameObject* object, const char* name)
{
    if (m_sceneNode == 0 || object->m_sceneNode == 0)
        return;

    glitch::scene::ISceneNode* targetNode = object->m_sceneNode;
    if (name != 0)
        targetNode = targetNode->getSceneNodeFromName(name);

    targetNode->updateAbsolutePosition(false);
    m_sceneNode->updateAbsolutePosition(false);

    glitch::core::matrix4 targetMatrix(targetNode->getAbsoluteTransformation(), glitch::core::matrix4::E_CONSTRUCTOR_1);
    glitch::core::matrix4 thisMatrix(m_sceneNode->getAbsoluteTransformation(), glitch::core::matrix4::E_CONSTRUCTOR_1);
    targetMatrix.makeInverse();

    m_gameObject = object;
    m_unk_19C = targetNode;
    m_unk_1A0 = targetMatrix * thisMatrix;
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

void CGameObject::SetNode(glitch::scene::ISceneNode* node)
{
    if (node != 0) {
        node->setPosition(m_unk_58);

        glitch::core::quaternion rotation = { 0.0f, 0.0f, 0.0f, 1.0f };
        GetQuaternionRotation(rotation);
        node->setRotation(rotation);
        node->setScale(m_scale);
        node->setID(m_unk_54);
    }

    m_sceneNode = node;
}

void CGameObject::GetQuaternionRotation(glitch::core::quaternion& rotation) const
{
    if (m_sceneNode != 0) {
        rotation = m_sceneNode->getRotation();
        return;
    }

    glitch::core::matrix4 matrix(glitch::core::matrix4::E_CONSTRUCTOR_0);
    for (int i = 0; i < 16; ++i)
        matrix.M[i] = 0.0f;
    matrix.M[0] = 1.0f;
    matrix.M[5] = 1.0f;
    matrix.M[10] = 1.0f;
    matrix.M[15] = 1.0f;
    matrix.definitelyIdentityMatrix = true;

    const float degreesToRadians = 0.017453292f;
    glitch::core::vector3df radians(m_unk_64.X * degreesToRadians,
                                   m_unk_64.Y * degreesToRadians,
                                   m_unk_64.Z * degreesToRadians);
    matrix.setRotationRadians(radians);
    rotation = matrix;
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

    typedef boost::intrusive::list_impl<boost::intrusive::listopt<boost::intrusive::detail::base_hook_traits<glitch::scene::ISceneNode, boost::intrusive::list_node_traits<void *>, (boost::intrusive::link_mode_type)1, glitch::scene::ISceneNode, 1>, unsigned long, true> > ChildList;
    for (ChildList::iterator it = node->m_children.begin();
         it != node->m_children.end();
         ++it) {
        CollectNodesWithMaterial_(&(*it));
    }
}

void CGameObject::BindParamsFromRTT(glitch::scene::ISceneNode* node)
{
    if (node->getType() == 0x6d656164 ||
        node->getType() == 0x73656164 ||
        node->getType() == 0x4d656164) {
        glitch::scene::IMesh* mesh =
            static_cast<glitch::scene::CMeshSceneNode*>(node)->getMesh().get();
        bool paramsFound = false;
        int materialCount = mesh->getMeshBufferCount();
        for (int i = 0; i < materialCount; ++i) {
            boost::intrusive_ptr<glitch::video::CMaterial> material = mesh->getMaterial(i);
            if (SetMaterialParamsFromRTT(material))
                paramsFound = true;
        }
        if (paramsFound)
            node->setRenderingLayer(0x2710);
    }

    for (glitch::scene::ISceneNode::ChildList::iterator child = node->m_children.begin(); child != node->m_children.end(); ++child)
        BindParamsFromRTT(&*child);
}

void CGameObject::Enable(bool enabled)
{
    if (m_unk_13C == enabled)
        return;

    SetVisible(enabled);
    m_unk_13C = enabled;

    if (m_unk_CC != 0 && m_unk_CC->m_unk_8C > 0) {
        if (enabled) {
            for (int i = 0; i < m_componentListenerArray.m_unk_30; ++i)
                m_componentListenerArray.pad_0[i]->OnEvent(0x11, 0);
        } else {
            for (int i = 0; i < m_componentListenerArray.m_unk_30; ++i)
                m_componentListenerArray.pad_0[i]->OnEvent(0x12, 0);
        }
    }

    if (m_unk_13C) {
        char eventData = 1;
        for (int i = 0; i < m_componentListenerArray.m_unk_30; ++i)
            m_componentListenerArray.pad_0[i]->OnEvent(0x15, &eventData);
        return;
    }

    char eventData = 0;
    for (int i = 0; i < m_componentListenerArray.m_unk_30; ++i)
        m_componentListenerArray.pad_0[i]->OnEvent(0x15, &eventData);
}

void CGameObject::OnEvent(int event, const void* data)
{
    for (int i = 0; i < m_componentListenerArray.m_unk_30; ++i)
        m_componentListenerArray.pad_0[i]->OnEvent(event, data);
}

void CGameObject::SnapToCollision()
{
    glitch::core::vector3df position = m_unk_58;
    glitch::core::vector3df hitPosition(0.0f, 0.0f, 0.0f);
    glitch::core::triangle3df hitTriangle = {};
    glitch::core::vector3df end(position.X, position.Y, position.Z - 10000.0f);
    ECollisionTypes collisionType;

    CLevel::GetLevel()->CollisionCheck(position, m_unk_CC, end, hitPosition,
                                       hitTriangle, collisionType, true);
    position.Z = hitPosition.Z;
    SetPosition(position);
}

void CGameObject::SetPosition(const glitch::core::vector3df& position)
{
    SetPositionInternal(position);
    if (m_sceneNode != 0)
        m_sceneNode->setPosition(position);
}

void CGameObject::SetPositionInternal(const glitch::core::vector3df& position)
{
    m_unk_C0 = m_unk_58;
    m_unk_58 = position;

    if (m_unk_CC == 0)
        return;

    glitch::core::vector3df start(m_unk_C0.X + 0.0f, m_unk_C0.Y + 0.0f,
                                 m_unk_C0.Z + 10.0f);
    glitch::core::vector3df end(position.X + 0.0f, position.Y + 0.0f,
                               position.Z + 10.0f);

    CZone* newZone = m_unk_CC->CheckChangedZone(start, end, 0);
    if (newZone == m_unk_CC)
        return;

    if (GetComponent(0x21) == 0)
        GetComponent(0x22);
    ChangeZone(newZone);
}

void CGameObject::ChangeZone(CZone* zone)
{
    CZone* oldZone = m_unk_CC;
    if (oldZone == zone)
        return;

    CZone* zones[2] = { oldZone, zone };
    for (int i = 0; i < m_componentListenerArray.m_unk_30; ++i)
        m_componentListenerArray.pad_0[i]->OnEvent(0x10, zones);

    if (m_unk_174) {
        if (m_unk_CC->m_unk_8C > 0)
            m_unk_CC->UnregisterActive();
        zone->RegisterActive();
    }

    SetZone(zone);
}

void CGameObject::Invalidate()
{
    m_unk_50 = false;
    SetZone(0);
    SetVisible(false);
}

void CGameObject::SetZone(CZone* zone)
{
    if (m_unk_CC == zone)
        return;

    if (m_unk_CC != 0) {
        if (!m_unk_175)
            m_unk_CC->RemoveObject(this);
        DetachAllEventsFromZone(m_unk_CC);
    } else {
        DetachEventsFromGlobalEventManager();
    }

    m_unk_CC = zone;
    if (zone == 0)
        return;

    if (!m_unk_175)
        zone->AddObject(this);

    if (m_sceneNode != 0 && m_unk_48 == 0)
        m_unk_CC->m_zoneSceneNode->addChild(m_sceneNode);

    AttachAllEventsFromZone(m_unk_CC);
}

void CGameObject::AttachAllEventsFromZone(CZone* zone)
{
    if (m_unk_175)
        return;

    for (std::map<unsigned int, std::set<IEventRecv*> >::iterator it = m_unk_4.begin();
         it != m_unk_4.end(); ++it) {
        zone->attach(it->first, static_cast<IEventRecv*>(this));
    }
}

void CGameObject::DetachPlayerEventsFromGlobalEventManager()
{
    if (!m_unk_175)
        return;

    for (std::map<unsigned int, std::set<IEventRecv*> >::iterator it = m_unk_4.begin();
         it != m_unk_4.end(); ++it) {
        if (!*g_005146e0) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b,
                   "../../src/Gameplay/Core/EventsManager/EventManager.h");
        }
        (*g_005146e0)->detach(it->first, static_cast<IEventRecv*>(this));
    }
}

void CGameObject::DetachEventsFromGlobalEventManager()
{
    if (m_unk_175)
        return;

    for (std::map<unsigned int, std::set<IEventRecv *> >::iterator it = m_unk_4.begin();
         it != m_unk_4.end();
         ++it) {
        if (!*g_005146e0) {
            printf("assert %s failed(%d) %s\n",
                   "0 != Singleton",
                   0x6b,
                   "../../src/Gameplay/Core/EventsManager/EventManager.h");
        }
        (*g_005146e0)->detach(it->first, static_cast<IEventRecv *>(this));
    }
}

void CGameObject::OnReceiverDetached(unsigned int eventId, bool detached)
{
    if (!detached)
        return;

    EventManager *manager = m_unk_CC;
    if (!manager || m_unk_175) {
        if (!*g_005146e0) {
            printf("assert %s failed(%d) %s\n",
                   "0 != Singleton",
                   0x6b,
                   "../../src/Gameplay/Core/EventsManager/EventManager.h");
        }
        manager = *g_005146e0;
    }
    manager->detach(eventId, static_cast<IEventRecv *>(this));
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

bool CGameObject::SetMaterialParamsFromRTT(boost::intrusive_ptr<glitch::video::CMaterial> &material)
{
    unsigned short screenTextureId = material.get()->m_unk_4.get()->getParameterID("ScreenTexture", 0);
    if (!CLevel::GetLevel()->m_postEffects)
        return false;
    if (screenTextureId == 0xffff)
        return false;

    boost::intrusive_ptr<glitch::video::ITexture> screenTexture =
        CLevel::GetLevel()->m_postEffects->m_unk_50;
    reinterpret_cast<CMaterialParameters *>(material.get())->setParameter(screenTextureId, 0, screenTexture);

    unsigned short sizeId = material.get()->m_unk_4.get()->getParameterID("size", 0);
    if (sizeId != 0xffff) {
        PostEffects *postEffects = CLevel::GetLevel()->m_postEffects;
        glitch::core::vector2df size(
            postEffects->m_unk_88.X * 2.0f,
            postEffects->m_unk_88.Y * 2.0f);
        reinterpret_cast<CMaterialParameters *>(material.get())->setParameter(sizeId, 0, size);
    }
    return true;
}

void CGameObject::SetMaterialsParamf(int materialIndex, const char *name, float value)
{
    if (!name)
        return;

    for (std::vector<TMaterialNode>::iterator node = m_unk_1F4.begin();
         node != m_unk_1F4.end();
         ++node) {
        for (std::vector<std::vector<TMaterialPack> >::iterator materialList = node->m_unk_C.begin();
             materialList != node->m_unk_C.end();
             ++materialList) {
            TMaterialPack &pack = (*materialList)[materialIndex];
            unsigned short parameterId = pack.m_unk_0->m_unk_4->getParameterID(name, 0);
            if (parameterId != 0xffff) {
                reinterpret_cast<CMaterialParameters *>(pack.m_unk_0.get())->setParameterCvt(parameterId, 0, value);
            }
        }
    }
}

bool CGameObject::CheckCollisionWithRay(const Capsule &capsule, TTarget &target, bool flag) const
{
    if (m_targetableComponent && m_targetableComponent->m_unk_24)
        return m_targetableComponent->CheckCollisionWithRay(capsule, target, flag, false);
    return false;
}

void CGameObject::SaveSave(CMemoryStream *stream)
{
    stream->Write(m_unk_13C);
    stream->Write(m_unk_58);
    stream->Write(m_unk_64);
    stream->Write(m_scale);
    stream->Write(m_unk_CC->m_unk_44);
    stream->Write(static_cast<short>(m_unk_D4.size()));

    for (std::vector<IComponent *>::iterator it = m_unk_D4.begin();
         it != m_unk_D4.end();
         ++it) {
        IComponent *component = *it;
        stream->Write(component->GetType());
        stream->WriteBlockStart();
        component->SaveSave(stream);
        stream->WriteBlockEnd();
    }
}

void CGameObject::Draw()
{
    if (!m_unk_13C)
        return;

    for (std::vector<IComponent *>::iterator it = m_unk_D4.begin();
         it != m_unk_D4.end();
         ++it) {
        IComponent *component = *it;
        if (component->m_unk_D)
            component->RenderDebug();
    }
    if (m_debugDrawComponent)
        m_debugDrawComponent->Draw();
}

void CGameObject::SetVisible(bool visible)
{
    if (m_unk_1E4) {
        m_unk_CC->SetBatchVisibility(m_unk_1E8, visible);
    } else if (m_sceneNode) {
        m_sceneNode->setVisible(visible);
    }

    for (std::vector<IComponent *>::iterator it = m_unk_D4.begin();
         it != m_unk_D4.end();
         ++it) {
        (*it)->SetVisible(visible);
    }
    m_isVisible = visible;
}

void CGameObject::OnReceiverAttached(unsigned int eventId, bool attached)
{
    if (!attached)
        return;

    EventManager *manager = m_unk_CC;
    if (!manager || m_unk_175) {
        if (!*g_005146e0) {
            printf("assert %s failed(%d) %s\n",
                   "0 != Singleton",
                   0x6b,
                   "../../src/Gameplay/Core/EventsManager/EventManager.h");
        }
        manager = *g_005146e0;
    }
    manager->attach(eventId, static_cast<IEventRecv *>(this));
}

void CGameObject::AddComponent(IComponent *component)
{
    if (!component) {
        printf("assert %s failed(%d) %s\n",
               "pComponent",
               0xa0,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/GameObject.cpp");
    }

    m_unk_D4.push_back(component);
    switch (component->GetType()) {
    case 0x0c:
        m_animationComponent = static_cast<CAnimationComponent *>(component);
        break;
    case 0x0d:
        m_npcAnimationComponent = static_cast<NPCAnimationComponent *>(component);
        break;
    case 0x10:
        m_actorsCollisionComponent = static_cast<CActorsCollisionComponent *>(component);
        break;
    case 0x11:
        m_healthComponent = static_cast<CHealthComponent *>(component);
        break;
    case 0x12:
        m_targetableComponent = static_cast<CTargetableComponent *>(component);
        break;
    case 0x13:
        m_motionComponent = static_cast<CMotionComponent *>(component);
        break;
    case 0x15:
        m_awarenessComponent = static_cast<CAwarenessComponent *>(component);
        break;
    case 0x18:
        m_unk_10C = component;
        break;
    case 0x20:
        m_playerAnimationComponent = static_cast<PlayerAnimationComponent *>(component);
        break;
    case 0x21:
        m_unk_175 = true;
        break;
    case 0x24:
        m_debugDrawComponent = static_cast<CDebugDrawComponent *>(component);
        break;
    case 0x2a:
        m_interactiveComponent = static_cast<CInteractiveComponent *>(component);
        break;
    case 0x2c:
        m_unk_EC = static_cast<CSoldierAIComponent *>(component);
        break;
    case 0x2d:
        m_unk_F0 = static_cast<CSoldierAIComponent *>(component);
        m_unk_EC = static_cast<CSoldierAIComponent *>(component);
        break;
    case 0x2f:
        m_destroyableComponent = static_cast<CDestroyableComponent *>(component);
        break;
    case 0x34:
        m_unk_118 = component;
        break;
    case 0x35:
        m_affectableComponent = static_cast<CAffectableComponent *>(component);
        break;
    case 0x3b:
        m_enemySpawnPointComponent = static_cast<CEnemySpawnPointComponent *>(component);
        break;
    }
}

void CGameObject::ReceiveDamage(CDamage &damage)
{
    if (m_healthComponent)
        m_healthComponent->ReceiveDamage(damage);
    else if (m_destroyableComponent)
        m_destroyableComponent->ReceiveDamage(damage);
    if (m_affectableComponent)
        m_affectableComponent->GetHit();
}

void CGameObject::ReceiveFlash(int flash)
{
    if (GetComponent(0x21))
        CLevel::GetLevel()->StartFlash(flash);
}

float CGameObject::GetMaxHealth() const
{
    if (m_healthComponent)
        return m_healthComponent->GetMaxHealth();
    return 0.0f;
}

bool CGameObject::IsDead() const
{
    if (m_destroyableComponent)
        return m_destroyableComponent->IsDestroyed();
    if (!m_healthComponent)
        return true;
    return m_healthComponent->m_unk_14 <= 0.0f;
}

float CGameObject::GetRadius() const
{
    if (m_actorsCollisionComponent != 0)
        return m_actorsCollisionComponent->GetRadius();
    return 0.0f;
}

float CGameObject::GetHeight() const
{
    if (m_actorsCollisionComponent != 0)
        return m_actorsCollisionComponent->GetHeight();
    return 0.0f;
}

void CGameObject::PlayAnimation(const char* name, int priority)
{
    if (m_animationComponent != 0) {
        int id = m_animationComponent->GetAnimnationIdFromName(name);
        m_animationComponent->PlayAnimation(id, priority);
        return;
    }

    if (m_npcAnimationComponent != 0) {
        int id = m_npcAnimationComponent->GetAnimnationIdFromName(name);
        m_npcAnimationComponent->PlayAnimation(id, priority, false, 1.0f);
    }
}

void CGameObject::PlayAnimation(const char* name, bool loop, bool reverse, int priority)
{
    if (m_animationComponent == 0 && m_npcAnimationComponent == 0)
        return;

    PlayAnimation(name, priority);

    if (m_animationComponent == 0) {
        m_npcAnimationComponent->SetCurrentAnimationLoop(loop);
        m_npcAnimationComponent->SetCurrentAnimationSpeed(reverse ? -1.0f : 1.0f);
        return;
    }

    if (m_animationComponent->m_unk_14 != 0)
        m_animationComponent->m_unk_34 = loop;

    float newSpeed = reverse ? -1.0f : 1.0f;
    if (m_animationComponent->m_unk_14 != 0) {
        float oldSpeed = m_animationComponent->m_unk_30;
        m_animationComponent->m_unk_30 = newSpeed;
        if ((0.0f > oldSpeed) != (0.0f > newSpeed)) {
            unsigned int length = static_cast<unsigned int>(m_animationComponent->m_unk_24);
            unsigned int currentFrame = static_cast<unsigned int>(m_animationComponent->m_unk_3C);
            m_animationComponent->m_unk_3C = static_cast<int>(length - 1u - currentFrame);
        }
    }
}

int CGameObject::GetCurrentAnimationLength()
{
    if (m_animationComponent) {
        return reinterpret_cast<int *>(m_animationComponent)[9];
    }
    NPCAnimationComponent *npcAnimationComponent = m_npcAnimationComponent;
    if (npcAnimationComponent) {
        return npcAnimationComponent->GetCurrentAnimationLength();
    }
    return 0;
}

void CGameObject::DetachAllEventsFromZone(CZone* zone)
{
    if (m_unk_175)
        return;

    for (std::map<unsigned int, std::set<IEventRecv*> >::iterator it = m_unk_4.begin(); it != m_unk_4.end(); ++it)
        zone->detach(it->first, static_cast<IEventRecv*>(this));
}

void CGameObject::RemoveComponent(IComponent* component)
{
    if (component == 0)
        printf("assert %s failed(%d) %s\n", "pComponent", 0x119,
            "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/GameObject.cpp");

    switch (component->GetType()) {
    case 0x0c:
        m_animationComponent = 0;
        break;
    case 0x10:
        m_actorsCollisionComponent = 0;
        break;
    case 0x11:
        m_healthComponent = 0;
        break;
    case 0x12:
        m_targetableComponent = 0;
        break;
    case 0x13:
        m_motionComponent = 0;
        break;
    case 0x15:
        m_awarenessComponent = 0;
        break;
    case 0x18:
        m_unk_10C = 0;
        break;
    case 0x24:
        m_debugDrawComponent = 0;
        break;
    case 0x2a:
        m_interactiveComponent = 0;
        break;
    case 0x2d:
        m_unk_EC = 0;
        m_unk_F0 = 0;
        break;
    case 0x2f:
        m_destroyableComponent = 0;
        break;
    case 0x34:
        m_unk_118 = 0;
        break;
    case 0x35:
        m_affectableComponent = 0;
        break;
    case 0x3b:
        m_enemySpawnPointComponent = 0;
        break;
    }
}

void CGameObject::ReqInvalidate()
{
    if (m_pool != 0 && m_unk_50)
        m_pool->FreeElement(this);
}

bool CGameObject::IsEnemy(CGameObject* object)
{
    CSoldierAIComponent* soldier = static_cast<CSoldierAIComponent*>(GetComponent(0x2d));
    if (soldier == 0)
        return true;
    return soldier->IsEnemy(object->GetTeam());
}

int CGameObject::GetTeam()
{
    CSoldierAIComponent* soldier = static_cast<CSoldierAIComponent*>(GetComponent(0x2d));
    if (soldier != 0)
        return soldier->GetTeam();
    return m_team;
}

void CGameObject::ResetOldPosition()
{
    m_unk_C0 = m_unk_58;
}

void CGameObject::SetTeam(char team)
{
    m_team = team;
}

void CGameObject::Validate()
{
    m_unk_50 = true;
    SetVisible(true);
}

CAIGroup *CGameObject::GetGroup()
{
    CGroupComponent *component =
        static_cast<CGroupComponent *>(GetComponent(0x1b));
    if (component)
        return component->m_caiGroup;
    return NULL;
}

void CGameObject::SwitchMaterials(int materialIndex)
{
    if (m_unk_208 == materialIndex)
        return;

    int i = 0;
    while (i < m_unk_1F4.size()) {
        TMaterialNode &materialNode = m_unk_1F4[i];
        for (int j = 0; j < materialNode.m_unk_C.size(); ++j) {
            TMaterialPack &pack = materialNode.m_unk_C[j][materialIndex];
                reinterpret_cast<glitch::scene::IMesh *&>(m_unk_1F4[i].m_unk_4)->setMaterial(j,
                    pack.m_unk_0,
                    pack.m_unk_4);
            reinterpret_cast<glitch::scene::ISceneNode *&>(m_unk_1F4[i].m_unk_0)->notifyMaterialChanged();
        }
        ++i;
    }

    m_unk_208 = materialIndex;
}

void CGameObject::GiveUp()
{
}

bool CGameObject::HasActorsCollision() const
{
    return m_actorsCollisionComponent != NULL;
}

void CGameObject::SetHealth(float health)
{
    if (m_healthComponent)
        m_healthComponent->m_unk_14 = health;
}

float CGameObject::GetHealth() const
{
    if (!m_healthComponent)
        return 0.0f;
    return m_healthComponent->m_unk_14;
}

bool CGameObject::IsTargetVisible() const
{
    return m_targetableComponent && m_targetableComponent->m_unk_25;
}

bool CGameObject::IsTargetable() const
{
    return m_targetableComponent && m_targetableComponent->m_unk_24;
}

glitch::scene::ISceneNode *CGameObject::GetSceneNode()
{
    return m_sceneNode;
}

void CGameObject::SetSceneNode(glitch::scene::ISceneNode *sceneNode)
{
    m_sceneNode = sceneNode;
}

void CGameObject::SetScale(const glitch::core::vector3df &scale)
{
    m_scale = scale;
    if (m_sceneNode)
        m_sceneNode->setScale(scale);
}

bool CGameObject::ForceUpdate()
{
    if (m_enemySpawnPointComponent)
        return true;
    if (m_unk_F0) {
        if (m_unk_F0->m_unk_7C > 0)
            return true;
    }
    return false;
}

void CGameObject::ResetObject()
{
    m_unk_9C = 1.0f;
    m_unk_A0 = 0.0f;
    m_unk_A4 = 0.0f;
    m_unk_A8.X = 0.0f;
    m_unk_A8.Y = 1.0f;
    m_unk_A8.Z = 0.0f;
    m_unk_B4 = 0.0f;
    m_unk_B8 = 0.0f;
    m_unk_BC = 1.0f;

    for (std::vector<IComponent *>::iterator it = m_unk_D4.begin();
         it != m_unk_D4.end();
         ++it) {
        (*it)->ResetComponent();
    }

    SetVisible(m_isVisible);
    m_unk_138 = 0;
    m_unk_C0 = m_unk_58;
    m_unk_48 = 0;
    m_gameObject = NULL;

    for (unsigned int i = 0; i < m_unk_18C.size(); ++i) {
        IComponent *component = GetComponent(m_unk_18C[i]);
        component->Enable(true);
    }

    m_unk_174 = false;
}

IComponent *CGameObject::GetComponent(int type)
{
    for (std::vector<IComponent *>::iterator it = m_unk_D4.begin();
         it != m_unk_D4.end();
         ++it) {
        if ((*it)->GetType() == type)
            return *it;
    }
    return NULL;
}


// Memberwise copies. The original compiler wrote them itself, for the vectors of these types.
CHighwayComponent::SegmentInfo &CHighwayComponent::SegmentInfo::operator=(const SegmentInfo &other)
{
    m_unk_0 = other.m_unk_0;
    m_unk_4 = other.m_unk_4;
    m_unk_10 = other.m_unk_10;
    m_unk_1C = other.m_unk_1C;
    m_unk_28 = other.m_unk_28;
    return *this;
}

TMaterial &TMaterial::operator=(const TMaterial &other)
{
    m_unk_0 = other.m_unk_0;
    m_unk_4 = other.m_unk_4;
    m_unk_8 = other.m_unk_8;
    m_unk_C = other.m_unk_C;
    return *this;
}



CGameObject::~CGameObject()
{
}

void CGameObject::onEvent(const IEvent* event, const EventManager*)
{
    if (m_unk_13C && event != 0)
        raiseAsync(*event);
}
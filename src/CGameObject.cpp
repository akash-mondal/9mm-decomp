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
#include "game/SLightData.h"
#include "game/CLightComponent.h"
#include "glitch/core/plane3d.h"
#include "glitch/scene/CSceneManager.h"
#include "game/GlobalEventManager.h"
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
extern C9mmSceneManager *g_sceneManager;
typedef glitch::video::detail::IMaterialParameters<
    glitch::video::CMaterial,
    glitch::ISharedMemoryBlockHeader<glitch::video::CMaterial> > CMaterialParameters;

static const unsigned short INVALID_PARAMETER = 0xffff;

static inline CMaterialParameters *GetParameters(const boost::intrusive_ptr<glitch::video::CMaterial> &material)
{
    return reinterpret_cast<CMaterialParameters *>(material.get());
}

static inline glitch::scene::ISceneNode *GetMaterialNode(const TMaterial &material)
{
    return reinterpret_cast<glitch::scene::ISceneNode *>(material.m_unk_4);
}

static inline int FindMaterial(const std::vector<TMaterial> &materials, const glitch::video::CMaterial *material)
{
    const int count = materials.size();
    for (int i = 0; i != count; ++i) {
        if (material == materials[i].m_unk_0.get())
            return i;
    }
    return -1;
}

static inline void SendToListeners(CComponentListenerArray &listeners, int event, const void *data)
{
    for (int i = 0; i < listeners.m_unk_30; ++i)
        listeners.pad_0[i]->OnEvent(event, data);
}

static inline float GetAttenuation(float distance, float nearDistance, float farDistance)
{
    const float range = farDistance - nearDistance;
    return range != 0.0f ? 1.0f - (distance - nearDistance) / range : 0.5f;
}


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

template<typename T> inline bool hIsNullRef(const T &a) { return !a; }

void CGameObject::InitComponentMesh(CComponentMesh *mesh)
{
    m_unk_88 = mesh->m_unk_4;

    if (hIsNullRef(mesh->m_unk_10.empty())) {
        m_unk_1E8.clear();
        int start = 0;
        int end;
        while ((end = mesh->m_unk_10.find(", ", start)) >= 0) {
            const glitch::core::stringc token = mesh->m_unk_10.substr(start, end);
            m_unk_1E8.push_back(reinterpret_cast<void *>(atoi(token.c_str())));
            start = end + 2;
        }
        m_unk_1E4 = m_unk_1E8.size() != 0;
        if (m_sceneNode) {
            printf("assert %s failed(%d) %s\n", "m_node == NULL", 599,
                   "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/GameObject.cpp");
        }
        m_sceneNode = NULL;
        return;
    }

    if (mesh->m_unk_4.empty())
        return;

    m_sceneNode = ConstructColladaScene(mesh->m_unk_4.c_str());
    if (hIsNullRef(m_sceneNode)) {
        return;
    }

    m_sceneNode->removeAnimators();
    m_sceneNode->setID(m_unk_54);
    m_sceneNode->setPosition(m_unk_58);
    m_sceneNode->setScale(m_scale);

    {
        glitch::core::matrix4 matrix;
        matrix.setRotationDegrees(m_unk_64);
        m_sceneNode->setRotation(matrix);
    }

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

static inline const boost::intrusive_ptr<glitch::video::CVertexStreams> & GetVertexStreams(const boost::intrusive_ptr<glitch::scene::CMeshBuffer> &buffer)
{
    return buffer->m_unk_8;
}

void CGameObject::InitMaterials(glitch::scene::ISceneNode *node)
{
    if (node->getType() == 0x6d656164 || node->getType() == 0x73656164 || node->getType() == 0x4d656164) {
        glitch::scene::IMesh *mesh = static_cast<glitch::scene::CMeshSceneNode *>(node)->getMesh().get();
        const int count = mesh->getMeshBufferCount();
        for (int i = 0; i < count; ++i) {
            boost::intrusive_ptr<glitch::video::CMaterial> material = mesh->getMaterial(i);
            if (m_unk_98 & 6) {
              if (material->m_unk_4->getParameterID("FadeFactor", 0) != INVALID_PARAMETER) {
                int original = -1;
                for (unsigned int j = 0; j != m_unk_12C.size(); ++j) {
                    if (m_unk_12C[j].m_unk_0 == material) {
                        original = j;
                        break;
                    }
                }
                if (original >= 0) {
                    TMaterial entry;
                    entry.m_unk_0 = material->clone(NULL);
                    entry.m_unk_4 = reinterpret_cast<int>(node);
                    entry.m_unk_C = original;
                    entry.m_unk_8 = glitch::video::CMaterialVertexAttributeMap::allocate(entry.m_unk_0->m_unk_4, GetVertexStreams(mesh->getMeshBuffer(i)));
                    m_unk_12C.push_back(entry);
                    mesh->setMaterial(i, entry.m_unk_0, entry.m_unk_8);
                    node->notifyMaterialChanged();
                } else {
                    TMaterial entry;
                    entry.m_unk_0 = material;
                    entry.m_unk_4 = reinterpret_cast<int>(node);
                    entry.m_unk_C = -1;
                    entry.m_unk_8 = NULL;
                    m_unk_12C.push_back(entry);
                }
                continue;
              }
            }
            if (m_unk_98 & 1) {
              if (material->m_unk_4->getParameterID("TexFactorX", 0) != INVALID_PARAMETER || material->m_unk_4->getParameterID("TexFactorY", 0) != INVALID_PARAMETER) {
                TMaterial entry;
                entry.m_unk_0 = material;
                entry.m_unk_4 = reinterpret_cast<int>(node);
                entry.m_unk_C = -1;
                m_unk_12C.push_back(entry);
                continue;
              }
            }
            if (m_unk_98 & 0x10) {
              if (material->m_unk_4->getParameterID("inPLightPos", 0) != INVALID_PARAMETER) {
                TMaterial entry;
                entry.m_unk_0 = material;
                entry.m_unk_4 = reinterpret_cast<int>(node);
                entry.m_unk_C = -1;
                m_unk_12C.push_back(entry);
              } else if (material->m_unk_4->getParameterID("inPLightColor", 0) != INVALID_PARAMETER) {
                TMaterial entry;
                entry.m_unk_0 = material;
                entry.m_unk_4 = reinterpret_cast<int>(node);
                entry.m_unk_C = -1;
                m_unk_12C.push_back(entry);
              }
            }
        }
    }

    for (glitch::scene::ISceneNode::ChildList::iterator child = node->m_children.begin(); child != node->m_children.end(); ++child)
        InitMaterials(&*child);
}

void CGameObject::Update(int elapsed)
{
    if (!m_unk_13C)
        return;

    if (m_unk_48 && m_sceneNode) {
        SetPositionInternal(m_sceneNode->getAbsolutePosition());
        SetRotationInternal(m_sceneNode->getAbsoluteTransformation().getRotationDegrees());
    }
    UpdateAttachToObject();
    UpdateEvents(elapsed);
    m_unk_138 += elapsed;

    for (std::vector<IComponent *>::iterator it = m_unk_D4.begin(); it != m_unk_D4.end(); ++it) {
        if ((*it)->m_unk_D)
            (*it)->Update(elapsed);
    }

    const float scroll = m_unk_138 * 2.0000001e-05f;
    float textureOffset = scroll - floorf(scroll);
    glitch::core::vector3df lightPosition(0.0f, 0.0f, 0.0f);

    if (!m_unk_8C.empty()) {
        float distances[3] = { 500.0f, 1000.0f, 1000000000.0f };
        int level = -1;
        glitch::scene::CCameraSceneNode *camera = g_device->m_unk_1C->m_cameraSceneNode;
        if (camera) {
            const float distance = camera->getAbsolutePosition().getDistanceFrom(m_unk_58);
            level = 0;
            while (m_unk_8C.size() > level + 1 && distance > distances[level])
                ++level;
        }
        for (unsigned int i = 0; i < m_unk_8C.size(); ++i)
            m_unk_8C[i]->setVisible(level == i);
    }

    bool isLit = false;
    const int materialCount = m_unk_12C.size();
    for (int i = 0; i != materialCount; ++i) {
        if (m_unk_98 & 0x10)
            isLit = true;
    }

    if (isLit) {
        std::vector<SLightData> lights;
        glitch::core::vector3df position = m_unk_58;
        float height = 0.0f;
        if (m_actorsCollisionComponent)
            height = m_actorsCollisionComponent->GetHeight();
        position.Z += height * 0.7f;
        for (int i = 0; i < CLevel::GetLevel()->getLightsCount(); ++i) {
            CLightComponent *light = CLevel::GetLevel()->getLight(i);
            SLightData data;
            data.m_position = *light->GetPos();
            data.m_color = *light->GetColor();
            const float distance = position.getDistanceFrom(*light->GetPos());
            if (light->GetFar() > distance) {
                if (distance > light->GetNear())
                    data.m_intensity = GetAttenuation(distance, light->GetNear(), light->GetFar());
                else
                    data.m_intensity = 1.0f;
                lights.push_back(data);
            }
        }

        {
        SLightData sun;
        sun.m_position = m_unk_58 + CLevel::GetLevel()->GenDirectionToSun() * 1000.0f;
        sun.m_color = glitch::core::vector3df(1.0f, 1.0f, 1.0f);
        sun.m_intensity = 0.02f;
        lights.push_back(sun);
        }

        if (lights.size()) {
            float totalIntensity = 0.0f;
            glitch::core::vector3df sum(0.0f, 0.0f, 0.0f);
            for (unsigned int i = 0; i < lights.size(); ++i) {
                sum += lights[i].m_position * lights[i].m_intensity;
                totalIntensity += lights[i].m_intensity;
            }
            lightPosition = sum / totalIntensity;
        }
    }

    for (int i = 0; m_unk_12C.size() > i; ++i) {
        if (m_unk_98 & 0x10) {
            unsigned short id = m_unk_12C[i].m_unk_0->m_unk_4->getParameterID("inPLightPos", 0);
            if (id != INVALID_PARAMETER)
                GetParameters(m_unk_12C[i].m_unk_0)->setParameter(id, 0, lightPosition);
            id = m_unk_12C[i].m_unk_0->m_unk_4->getParameterID("inPLightColor", 0);
            if (id != INVALID_PARAMETER) {
                GetParameters(m_unk_12C[i].m_unk_0)->setParameter(id, 0, glitch::core::vector3df(1.0f, 1.0f, 1.0f));
            }
        }
        if (m_unk_98 & 1) {
            const unsigned short id = m_unk_12C[i].m_unk_0->m_unk_4->getParameterID("TexFactorY", 0);
            if (id != INVALID_PARAMETER)
                GetParameters(m_unk_12C[i].m_unk_0)->setParameter(id, 0, textureOffset);
        }
        if (m_unk_98 & 6) {
            const unsigned short fadeId = m_unk_12C[i].m_unk_0->m_unk_4->getParameterID("FadeFactor", 0);
            if (fadeId != INVALID_PARAMETER) {
                const float fadeNear = CLevel::GetLevel()->GetFadeNear();
                const float fadeFar = CLevel::GetLevel()->GetFadeFar();
                glitch::core::vector3df normal(0.0f, 0.0f, 0.0f);
                GetMaterialNode(m_unk_12C[i])->getAbsoluteTransformation().rotateVect(normal, glitch::core::vector3df(0.0f, 1.0f, 0.0f));
                const glitch::core::plane3df plane(GetMaterialNode(m_unk_12C[i])->getAbsolutePosition(), normal);
                float distance = plane.getDistanceTo(g_sceneManager->m_cameraSceneNode->getAbsolutePosition());
                if (distance < 0.0f)
                    distance = -distance;
                float fade = 1.0f;
                if (m_unk_98 & 2) {
                    if (fadeNear >= distance)
                        fade = 0.0f;
                    else if (fadeFar > distance)
                        fade = (distance - fadeNear) / (fadeFar - fadeNear);
                } else {
                    if (distance > fadeFar)
                        fade = 0.0f;
                    else if (distance > fadeNear)
                        fade = (fadeFar - distance) / (fadeFar - fadeNear);
                }
                GetParameters(m_unk_12C[i].m_unk_0)->setParameter(fadeId, 0, fade);
                if (m_unk_12C[i].m_unk_C >= 0) {
                    float value;
                    {
                        unsigned short id = m_unk_12C[m_unk_12C[i].m_unk_C].m_unk_0->m_unk_4->getParameterID("TexFactorX", 0);
                        if (id != INVALID_PARAMETER) {
                            GetParameters(m_unk_12C[m_unk_12C[i].m_unk_C].m_unk_0)->getParameter(id, 0, value);
                            id = m_unk_12C[i].m_unk_0->m_unk_4->getParameterID("TexFactorX", 0);
                            if (id != INVALID_PARAMETER)
                                GetParameters(m_unk_12C[i].m_unk_0)->setParameter(id, 0, value);
                        }
                    }
                    {
                        unsigned short id = m_unk_12C[m_unk_12C[i].m_unk_C].m_unk_0->m_unk_4->getParameterID("TexFactorY", 0);
                        if (id != INVALID_PARAMETER) {
                            GetParameters(m_unk_12C[m_unk_12C[i].m_unk_C].m_unk_0)->getParameter(id, 0, value);
                            id = m_unk_12C[i].m_unk_0->m_unk_4->getParameterID("TexFactorY", 0);
                            if (id != INVALID_PARAMETER)
                                GetParameters(m_unk_12C[i].m_unk_0)->setParameter(id, 0, value);
                        }
                    }
                }
            }
        }
    }
}

CGameObject::CGameObject(short type)
    : m_pool(NULL), m_unk_7C(type), m_team(-1), m_sceneNode(NULL), m_unk_CC(NULL), m_unk_D0(NULL), m_animationComponent(NULL),
      m_playerAnimationComponent(NULL), m_unk_EC(NULL), m_unk_F0(NULL), m_enemySpawnPointComponent(NULL), m_motionComponent(NULL),
      m_targetableComponent(NULL), m_healthComponent(NULL), m_actorsCollisionComponent(NULL), m_awarenessComponent(NULL),
      m_unk_10C(NULL), m_interactiveComponent(NULL), m_debugDrawComponent(NULL), m_unk_118(NULL), m_destroyableComponent(NULL),
      m_affectableComponent(NULL), m_componentBase(NULL), m_unk_128(false), m_unk_13C(true), m_unk_174(false), m_unk_175(false),
      m_gameObject(NULL), m_unk_19C(NULL), m_unk_1E4(false), m_unk_200(false), m_unk_204(0), m_unk_208(0)
{
    m_unk_54 = -1;
    m_unk_58.set(0.0f, 0.0f, 0.0f);
    m_unk_64.set(0.0f, 0.0f, 0.0f);
    m_scale.set(1.0f, 1.0f, 1.0f);
    m_unk_C0.set(0.0f, 0.0f, 0.0f);
    m_isVisible = true;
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
    glitch::core::matrix4 mat;
    mat.setRotationDegrees(m_unk_64);
    glitch::core::quaternion quat(mat);

    m_unk_9C = quat * glitch::core::vector3df(1.0f, 0.0f, 0.0f);
    m_unk_A8 = quat * glitch::core::vector3df(0.0f, 1.0f, 0.0f);
    m_unk_B4 = quat * glitch::core::vector3df(0.0f, 0.0f, 1.0f);

    if (m_sceneNode)
        m_sceneNode->setRotation(quat);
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

    glitch::core::vector3df value(0.0f, 0.0f, 0.0f);
    stream->Read(value);
    SetPosition(value);
    stream->Read(value);
    SetRotation(value);
    stream->Read(value);
    m_scale = value;
    if (m_sceneNode)
        m_sceneNode->setScale(value);

    int zoneId;
    stream->Read(zoneId);
    CZone *zone = CZonesManager::GetInstance()->FindZone(zoneId);
    if (zone && m_unk_7C != 0x4e21)
        SetZone(zone);

    short count;
    stream->Read(count);
    int index = 0;
    while (--count >= 0) {
        int type;
        stream->Read(type);
        if (m_unk_D4[index]->GetType() == type) {
            stream->ReadBlockStart();
            m_unk_D4[index]->SaveLoad(stream);
            stream->ReadBlockEnd();
            ++index;
            continue;
        }
        for (index = static_cast<int>(m_unk_D4.size()) - 1; index >= 0; --index) {
            if (m_unk_D4[index]->GetType() == type) {
                stream->ReadBlockStart();
                m_unk_D4[index]->SaveLoad(stream);
                stream->ReadBlockEnd();
                ++index;
                break;
            }
        }
        if (index < 0)
            stream->SkipBlock();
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
    m_unk_9C.set(1.0f, 0.0f, 0.0f);
    m_unk_A8.set(0.0f, 1.0f, 0.0f);
    m_unk_B4.set(0.0f, 0.0f, 1.0f);

    glitch::core::matrix4 matrix;
    matrix.setRotationDegrees(m_unk_64);
    matrix.rotateVect(m_unk_A8);
    matrix.rotateVect(m_unk_9C);
    matrix.rotateVect(m_unk_B4);

    if (m_sceneNode)
        m_sceneNode->setRotation(matrix);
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

static inline void rotateVectLocal(const glitch::core::matrix4 &m, glitch::core::vector3df &v)
{
    const float x = v.X;
    const float y = v.Y;
    const float z = v.Z;
    v.X = x * m[0] + y * m[4] + z * m[8];
    v.Y = x * m[1] + y * m[5] + z * m[9];
    v.Z = x * m[2] + y * m[6] + z * m[10];
}

void CGameObject::SetRotationInternal(const glitch::core::vector3df &rotation)
{
    m_unk_64 = rotation;
    m_unk_9C.set(1.0f, 0.0f, 0.0f);
    m_unk_A8.set(0.0f, 1.0f, 0.0f);
    m_unk_B4.set(0.0f, 0.0f, 1.0f);

    glitch::core::matrix4 mat;
    mat.setRotationDegrees(m_unk_64);
    rotateVectLocal(mat, m_unk_A8);
    rotateVectLocal(mat, m_unk_9C);
    rotateVectLocal(mat, m_unk_B4);
}

void CGameObject::InitComponentCover(CComponentBuiltinCover *cover)
{
    if (!cover)
        return;
    const int count = cover->m_unk_4.size();
    if (count <= 0)
        return;

    m_unk_178.reserve(count);
    for (int i = 0; i != count; ++i) {
        CCoverPoint *point = new CCoverPoint(this);
        glitch::core::matrix4 transform;
        glitch::core::matrix4 rotation;
        rotation.setRotationDegrees(m_unk_64);
        transform = rotation;
        transform.postScale(m_scale);
        transform.setTranslation(m_unk_58);
        point->InitFrom(&cover->m_unk_4[i], transform, rotation);
        m_unk_178.push_back(point);
    }
}

void CGameObject::SetRotationQauternion(const glitch::core::quaternion &quat)
{
    glitch::core::matrix4 matrix = quat.getMatrix();
    m_unk_64 = matrix.getRotationDegrees();
    if (m_unk_64.X > 180.0f)
        m_unk_64.X -= 360.0f;
    if (m_unk_64.Y > 180.0f)
        m_unk_64.Y -= 360.0f;
    if (m_unk_64.Z > 180.0f)
        m_unk_64.Z -= 360.0f;

    m_unk_A8 = glitch::core::vector3df(0.0f, 1.0f, 0.0f);
    matrix.rotateVect(m_unk_A8);
    m_unk_9C = glitch::core::vector3df(1.0f, 0.0f, 0.0f);
    matrix.rotateVect(m_unk_9C);
    m_unk_B4 = glitch::core::vector3df(0.0f, 0.0f, 1.0f);
    matrix.rotateVect(m_unk_B4);

    if (m_sceneNode)
        m_sceneNode->setRotation(quat);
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

void CGameObject::GetQuaternionRotation(glitch::core::quaternion &rotation) const
{
    if (m_sceneNode) {
        rotation = m_sceneNode->getRotation();
    } else {
        glitch::core::matrix4 mat;
        mat.setRotationDegrees(m_unk_64);
        rotation = glitch::core::quaternion(mat);
    }
}

int CGameObject::AddMaterialToAllNodes(const char *colladaFile, const char *materialName)
{
    if (!colladaFile || !materialName || !colladaFile[0] || !materialName[0])
        return -1;

    glitch::collada::CColladaDatabase database(colladaFile, &glitch::collada::CColladaDatabase::DefaultFactory);
    int index = -1;
    if (!database.m_resFile)
        return index;
    boost::intrusive_ptr<glitch::video::CMaterial> material = database.constructMaterial(reinterpret_cast<glitch::video::IVideoDriver *>(g_device->m_nullDriver), materialName, NULL);
    if (material) {
        if (!m_unk_200) {
            CollectNodesWithMaterial_(m_sceneNode);
            m_unk_200 = true;
            m_unk_204 = 1;
        }
        ++m_unk_204;

        for (int i = 0; m_unk_1F4.size() > i; ++i) {
            TMaterialNode &node = m_unk_1F4[i];
            for (int j = 0; node.m_unk_C.size() > j; ++j) {
                std::vector<TMaterialPack> &packs = node.m_unk_C[j];
                TMaterialPack pack;
                pack.m_unk_0 = material;
                pack.m_unk_4 = glitch::video::CMaterialVertexAttributeMap::allocate(material->m_unk_4, reinterpret_cast<glitch::scene::IMesh *>(m_unk_1F4[i].m_unk_4)->getMeshBuffer(j)->m_unk_8);
                packs.push_back(pack);
            }
        }
        index = m_unk_204 - 1;
    }
    return index;
}

void CGameObject::CollectNodesWithMaterial_(glitch::scene::ISceneNode *node)
{
    if (node->getType() == 0x6d656164 || node->getType() == 0x73656164 || node->getType() == 0x4d656164) {
        glitch::scene::IMesh *mesh = static_cast<glitch::scene::CMeshSceneNode *>(node)->getMesh().get();
        TMaterialNode materialNode;
        materialNode.m_unk_0 = reinterpret_cast<int>(node);
        materialNode.m_unk_4 = reinterpret_cast<int>(mesh);
        materialNode.m_unk_8 = node->getRenderingLayer();

        const int count = mesh->getMeshBufferCount();
        for (int i = 0; i < count; ++i) {
            TMaterialPack pack;
            pack.m_unk_0 = mesh->getMaterial(i);
            pack.m_unk_4 = mesh->getMaterialVertexAttributeMap(i);
            materialNode.m_unk_C.push_back(std::vector<TMaterialPack>());
            materialNode.m_unk_C[i].push_back(pack);
        }
        m_unk_1F4.push_back(materialNode);
    }

    for (glitch::scene::ISceneNode::ChildList::iterator child = node->m_children.begin(); child != node->m_children.end(); ++child)
        CollectNodesWithMaterial_(&*child);
}

void CGameObject::BindParamsFromRTT(glitch::scene::ISceneNode* node)
{
    if (node->getType() == 0x6d656164 ||
        node->getType() == 0x73656164 ||
        node->getType() == 0x4d656164) {
        glitch::scene::IMesh* mesh =
            static_cast<glitch::scene::CMeshSceneNode*>(node)->getMesh().get();
        int materialCount = mesh->getMeshBufferCount();
        bool paramsFound = false;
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
    if (m_unk_13C == enabled) {
        return;
    }

    SetVisible(enabled);
    m_unk_13C = enabled;

    __typeof__(m_unk_CC->m_unk_8C) tmp_195 = read_again(m_unk_CC->m_unk_8C);
    if (m_unk_CC && tmp_195 > 0) {
        if (enabled) {
            SendToListeners(m_componentListenerArray, 0x11, NULL);
        } else {
            SendToListeners(m_componentListenerArray, 0x12, NULL);
        }
    }

    if (m_unk_13C) {
        bool isEnabled = true;
        SendToListeners(m_componentListenerArray, 0x15, &isEnabled);
        return;
    }
    bool isEnabled = false;
    SendToListeners(m_componentListenerArray, 0x15, &isEnabled);
}


void CGameObject::OnEvent(int event, const void* data)
{
    for (int i = 0; i < m_componentListenerArray.m_unk_30; ++i)
        m_componentListenerArray.pad_0[i]->OnEvent(event, data);
}

void CGameObject::SnapToCollision()
{
    glitch::core::vector3df position = m_unk_58;
    glitch::core::vector3df hitPosition;
    glitch::core::triangle3df hitTriangle;
    ECollisionTypes collisionType;
    glitch::core::vector3df end = position + glitch::core::vector3df(0.0f, 0.0f, -10000.0f);
    CLevel::GetLevel()->CollisionCheck(position, m_unk_CC, end, hitPosition, hitTriangle, collisionType, true);
    position.Z = hitPosition.Z;
    SetPosition(position);
}

void CGameObject::SetPosition(const glitch::core::vector3df& position)
{
    SetPositionInternal(position);
    if (m_sceneNode != 0)
        m_sceneNode->setPosition(position);
}

void CGameObject::SetPositionInternal(const glitch::core::vector3df &position)
{
    m_unk_C0 = m_unk_58;
    m_unk_58 = position;
    if (!m_unk_CC)
        return;

    CZone *zone = m_unk_CC->CheckChangedZone(m_unk_C0 + glitch::core::vector3df(0.0f, 0.0f, 10.0f),
                                             m_unk_58 + glitch::core::vector3df(0.0f, 0.0f, 10.0f), 0);
    if (zone != m_unk_CC) {
        if (!GetComponent(0x21))
            GetComponent(0x22);
        ChangeZone(zone);
    }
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

    for (std::map<unsigned int, std::set<IEventRecv *> >::iterator it = m_unk_4.begin(); it != m_unk_4.end(); ++it)
        GlobalEventManager::GetInstance()->detach(it->first, this);
}

void CGameObject::DetachEventsFromGlobalEventManager()
{
    if (m_unk_175)
        return;

    for (std::map<unsigned int, std::set<IEventRecv *> >::iterator it = m_unk_4.begin(); it != m_unk_4.end(); ++it)
        GlobalEventManager::GetInstance()->detach(it->first, this);
}

void CGameObject::OnReceiverDetached(unsigned int eventId, bool detached)
{
    if (!detached)
        return;

    const bool isInZone = m_unk_CC && !m_unk_175;
    if (isInZone)
        m_unk_CC->detach(eventId, this);
    else
        GlobalEventManager::GetInstance()->detach(eventId, this);
}

void CGameObject::SetOrientation(const glitch::core::vector3df &up, const glitch::core::vector3df &forward)
{
    m_unk_A8 = up;
    m_unk_A8.normalize();
    m_unk_9C = m_unk_A8.crossProduct(forward);
    m_unk_B4 = m_unk_9C.crossProduct(m_unk_A8);

    float axes[16];
    axes[0] = m_unk_9C.X;
    axes[1] = m_unk_9C.Y;
    axes[2] = m_unk_9C.Z;
    axes[3] = 0.0f;
    axes[4] = m_unk_A8.X;
    axes[5] = m_unk_A8.Y;
    axes[6] = m_unk_A8.Z;
    axes[7] = 0.0f;
    axes[8] = m_unk_B4.X;
    axes[9] = m_unk_B4.Y;
    axes[10] = m_unk_B4.Z;
    axes[11] = 0.0f;
    axes[12] = 0.0f;
    axes[13] = 0.0f;
    axes[14] = 0.0f;
    axes[15] = 1.0f;
    glitch::core::matrix4 matrix;
    matrix.setM(axes);
    m_unk_64 = matrix.getRotationDegrees();
    if (m_sceneNode)
        m_sceneNode->setRotation(glitch::core::quaternion(matrix));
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

    for (int i = 0; m_unk_1F4.size() > i; ++i) {
        TMaterialNode &node = m_unk_1F4[i];
        for (int j = 0; node.m_unk_C.size() > j; ++j) {
            TMaterialPack &pack = node.m_unk_C[j][materialIndex];
            const unsigned short id = pack.m_unk_0->m_unk_4->getParameterID(name, 0);
            if (id != INVALID_PARAMETER)
                GetParameters(pack.m_unk_0)->setParameterCvt(id, 0, value);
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

    const bool isInZone = m_unk_CC && !m_unk_175;
    if (isInZone)
        m_unk_CC->attach(eventId, this);
    else
        GlobalEventManager::GetInstance()->attach(eventId, this);
}

void CGameObject::AddComponent(IComponent *component)
{
    if (!component)
        printf("assert %s failed(%d) %s\n", "pComponent", 0xa0, "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/GameObject.cpp");

    m_unk_D4.push_back(component);
    switch (component->GetType()) {
    case 0x0c:
        m_animationComponent = static_cast<CAnimationComponent *>(component);
        break;
    case 0x0d:
        m_npcAnimationComponent = static_cast<NPCAnimationComponent *>(component);
        break;
    case 0x20:
        m_playerAnimationComponent = static_cast<PlayerAnimationComponent *>(component);
        break;
    case 0x2d:
        m_unk_F0 = static_cast<CSoldierAIComponent *>(component);
        m_unk_EC = static_cast<CSoldierAIComponent *>(component);
        break;
    case 0x3b:
        m_enemySpawnPointComponent = static_cast<CEnemySpawnPointComponent *>(component);
        break;
    case 0x2c:
        m_unk_EC = static_cast<CSoldierAIComponent *>(component);
        break;
    case 0x13:
        m_motionComponent = static_cast<CMotionComponent *>(component);
        break;
    case 0x12:
        m_targetableComponent = static_cast<CTargetableComponent *>(component);
        break;
    case 0x11:
        m_healthComponent = static_cast<CHealthComponent *>(component);
        break;
    case 0x10:
        m_actorsCollisionComponent = static_cast<CActorsCollisionComponent *>(component);
        break;
    case 0x15:
        m_awarenessComponent = static_cast<CAwarenessComponent *>(component);
        break;
    case 0x18:
        m_unk_10C = component;
        break;
    case 0x2a:
        m_interactiveComponent = static_cast<CInteractiveComponent *>(component);
        break;
    case 0x24:
        m_debugDrawComponent = static_cast<CDebugDrawComponent *>(component);
        break;
    case 0x34:
        m_unk_118 = component;
        break;
    case 0x2f:
        m_destroyableComponent = static_cast<CDestroyableComponent *>(component);
        break;
    case 0x35:
        m_affectableComponent = static_cast<CAffectableComponent *>(component);
        break;
    case 0x21:
        m_unk_175 = true;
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
    if (!m_animationComponent && !m_npcAnimationComponent)
        return;

    if (m_animationComponent)
        m_animationComponent->PlayAnimation(m_animationComponent->GetAnimnationIdFromName(name), priority);
    else
        m_npcAnimationComponent->PlayAnimation(m_npcAnimationComponent->GetAnimnationIdFromName(name), priority, false, 1.0f);
}

void CGameObject::PlayAnimation(const char* name, bool loop, bool reverse, int priority)
{
    if (!m_animationComponent && !m_npcAnimationComponent)
        return;

    PlayAnimation(name, priority);
    if (m_animationComponent) {
        m_animationComponent->SetLoop(loop);
        m_animationComponent->SetSpeed(reverse ? -1.0f : 1.0f);
    } else {
        m_npcAnimationComponent->SetCurrentAnimationLoop(loop);
        m_npcAnimationComponent->SetCurrentAnimationSpeed(reverse ? -1.0f : 1.0f);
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
    if (!component)
        printf("assert %s failed(%d) %s\n", "pComponent", 0x119, "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/GameObject.cpp");

    switch (component->GetType()) {
    case 0x0c:
        m_animationComponent = NULL;
        break;
    case 0x2d:
        m_unk_EC = NULL;
        m_unk_F0 = NULL;
        break;
    case 0x3b:
        m_enemySpawnPointComponent = NULL;
        break;
    case 0x13:
        m_motionComponent = NULL;
        break;
    case 0x12:
        m_targetableComponent = NULL;
        break;
    case 0x11:
        m_healthComponent = NULL;
        break;
    case 0x10:
        m_actorsCollisionComponent = NULL;
        break;
    case 0x15:
        m_awarenessComponent = NULL;
        break;
    case 0x18:
        m_unk_10C = NULL;
        break;
    case 0x2a:
        m_interactiveComponent = NULL;
        break;
    case 0x24:
        m_debugDrawComponent = NULL;
        break;
    case 0x34:
        m_unk_118 = NULL;
        break;
    case 0x2f:
        m_destroyableComponent = NULL;
        break;
    case 0x35:
        m_affectableComponent = NULL;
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
    m_unk_9C.X = 1.0f;
    m_unk_9C.Y = 0.0f;
    m_unk_9C.Z = 0.0f;
    m_unk_A8.X = 0.0f;
    m_unk_A8.Y = 1.0f;
    m_unk_A8.Z = 0.0f;
    m_unk_B4.X = 0.0f;
    m_unk_B4.Y = 0.0f;
    m_unk_B4.Z = 1.0f;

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
    for (std::vector<IComponent *>::iterator it = m_unk_D4.begin(); it != m_unk_D4.end(); ++it)
        delete *it;
    if (m_unk_128)
        delete m_componentBase;

    int coverPoints = m_unk_178.size();
    for (int i = 0; i < coverPoints; ++i) {
        if (m_unk_178[i]) {
            delete m_unk_178[i];
            m_unk_178[i] = NULL;
        }
    }
    m_unk_178.clear();

    if (m_sceneNode) {
        m_sceneNode->remove();
        m_sceneNode->drop();
    }

    m_animationComponent = NULL;
    m_npcAnimationComponent = NULL;
    m_unk_EC = NULL;
    m_unk_F0 = NULL;
    m_enemySpawnPointComponent = NULL;
    m_targetableComponent = NULL;
    m_actorsCollisionComponent = NULL;
    m_awarenessComponent = NULL;
    m_healthComponent = NULL;
    m_motionComponent = NULL;
    m_unk_10C = NULL;
    m_interactiveComponent = NULL;
    m_debugDrawComponent = NULL;
    m_destroyableComponent = NULL;
    m_affectableComponent = NULL;
    DetachPlayerEventsFromGlobalEventManager();
}

void CGameObject::onEvent(const IEvent* event, const EventManager*)
{
    if (m_unk_13C && event != 0)
        raiseAsync(*event);
}
#include "game/CGameObject.h"
#include "game/CComponentBase.h"
#include "game/CZone.h"
#include "game/IComponent.h"
#include "game/TMaterial.h"
#include "glitch/scene/ISceneNode.h"

struct CSoundInfo {
    glitch::core::stringc m_unk_0;
};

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

void CGameObject::UpdateAttachToObject()
{
    if (m_gameObject == 0)
        return;

    m_gameObject->m_sceneNode->updateAbsolutePosition(true);
    glitch::core::matrix4 transform = m_unk_19C->getAbsoluteTransformation() * m_unk_1A0;
    SetPosition(glitch::core::vector3df(transform.M[12], transform.M[13], transform.M[14]));
    SetRotation(transform.getRotationDegrees());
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

void CGameObject::ReInit(CZone*)
{
    for (std::vector<IComponent*>::iterator it = m_unk_D4.begin(); it != m_unk_D4.end(); ++it)
        (*it)->ReInit();

    DetachFromObject();
    m_unk_C0 = m_unk_58;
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

bool CGameObject::IsVisible()
{
    return m_isVisible;
}

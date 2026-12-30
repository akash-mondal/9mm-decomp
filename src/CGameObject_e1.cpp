// CGameObject_e1.cpp
#include "game/CGameObject.h"
#include "game/CActorsCollisionComponent.h"
#include "game/CGroupComponent.h"
#include "game/CHealthComponent.h"
#include "game/CSoldierAIComponent.h"
#include "game/CTargetableComponent.h"
#include "glitch/scene/IMesh.h"
#include "glitch/scene/ISceneNode.h"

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

void CGameObject::SetScale(const glitch::core::vector3df &scale)
{
    m_scale = scale;
    if (m_sceneNode)
        m_sceneNode->setScale(scale);
}

void CGameObject::SetSceneNode(glitch::scene::ISceneNode *sceneNode)
{
    m_sceneNode = sceneNode;
}

glitch::scene::ISceneNode *CGameObject::GetSceneNode()
{
    return m_sceneNode;
}

bool CGameObject::IsTargetable() const
{
    return m_targetableComponent && m_targetableComponent->m_unk_24;
}

bool CGameObject::IsTargetVisible() const
{
    return m_targetableComponent && m_targetableComponent->m_unk_25;
}

float CGameObject::GetHealth() const
{
    if (!m_healthComponent)
        return 0.0f;
    return m_healthComponent->m_unk_14;
}

void CGameObject::SetHealth(float health)
{
    if (m_healthComponent)
        m_healthComponent->m_unk_14 = health;
}

bool CGameObject::HasActorsCollision() const
{
    return m_actorsCollisionComponent != NULL;
}

void CGameObject::GiveUp()
{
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

CAIGroup *CGameObject::GetGroup()
{
    CGroupComponent *component =
        static_cast<CGroupComponent *>(GetComponent(0x1b));
    if (component)
        return component->m_caiGroup;
    return NULL;
}

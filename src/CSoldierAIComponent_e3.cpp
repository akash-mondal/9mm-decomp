#include "game/CSoldierAIComponent.h"
#include "functions.h"
#include "globals.h"
#include "game/CGameObject.h"
#include "game/CWeaponComponent.h"
#include "glitch/scene/ISceneNode.h"

int CSoldierAIComponent::GetType() const
{
    return 0x2d;
}

void CSoldierAIComponent::ReInit()
{
    ReinitWeapons();
    InitGloves();
    m_unk_96 = 0;
    CGameObject *gameObject = m_gameObject;
    glitch::scene::ISceneNode *sceneNode = gameObject->GetSceneNode()->getSceneNodeFromUID("Bip01_Prop2-node");
    m_unk_60 = sceneNode;
    CWeaponComponent *weaponComponent = m_weaponComponent;
    if (weaponComponent != 0 && sceneNode != 0 && reinterpret_cast<char *>(weaponComponent->m_componentWeapon)[0xc]) {
        sceneNode->addChild(weaponComponent->m_unk_38);
    }
    m_unk_7C = 0;
    m_hitByExplosive = 0;
    RemoveBleedingEffect();
    if (m_unk_CC) {
        m_unk_CC->ReqInvalidate();
        m_unk_CC = 0;
    }
    m_unk_D0 = 0;
    m_unk_D4 = 0;
    m_unk_DC = 0;
    m_unk_C8 = 0;
}

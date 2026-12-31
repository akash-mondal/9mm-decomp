#include "game/CDestroyableComponent.h"
#include "game/CAnimationComponent.h"
#include "game/CCollisionComponent.h"
#include "game/CComponentDestroyable.h"
#include "game/CContainerHitProperty.h"
#include "game/CContainerDestroyableObject.h"
#include "game/CDamage.h"
#include "game/CGameObject.h"
#include "game/CGameProgress.h"
#include "game/CLevel.h"
#include "game/CLuaScriptManager.h"
#include "game/CMemoryStream.h"
#include "game/VoxSoundManager.h"
#include "glitch/core/vector3d.h"
#include "glitch/scene/ISceneNode.h"
#include "functions.h"
#include "globals.h"

int random(int, int);

void CDestroyableComponent::Enable(bool enabled)
{
    m_unk_D = enabled;
}

int CDestroyableComponent::GetType() const
{
    return 0x2f;
}

void CDestroyableComponent::Load(CMemoryStream *stream)
{
    if (stream != NULL) {
        CComponentDestroyable *component = new CComponentDestroyable();
        m_componentDestroyable = component;
        component->Load(stream);
    } else {
        m_componentDestroyable =
            static_cast<CComponentDestroyable *>(m_unk_8);
    }

    if (m_componentDestroyable == NULL) {
        printf("assert %s failed(%d) %s\n", "m_pLocalTemplate", 0x3d,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Components/DestroyableComponent.cpp");
    }

    m_unk_68 = m_componentDestroyable->m_unk_4;
}

void CDestroyableComponent::ReceiveDamage(const CDamage &damage)
{
    int health = m_componentDestroyable->m_unk_4;
    if (health <= 0)
        return;

    m_componentDestroyable->m_unk_4 =
        static_cast<int>(static_cast<float>(health) - damage.m_unk_0);
    DropDecal();

    health = m_componentDestroyable->m_unk_4;
    if (health <= 0) {
        Die();
        if (CGameProgress::Singleton[0] == 0) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x1b,
                   "../../src/GameProgress.h");
        }
        CGameProgress::Singleton[0]->m_trophyManager.OnObjectDestroyed();
        return;
    }

    if (m_componentDestroyable->m_unk_14 &&
        *m_unk_20 < m_unk_68 - health &&
        m_unk_20 != m_unk_14.end().base()) {
        PlayHitAnimation();
        PlayHitSound();
        PlayHitEffect();
        ++m_unk_20;
    }

    ExecuteOnHitScript();
}

void CDestroyableComponent::DestroyChildren()
{
    CComponentDestroyable *componentDestroyable = m_componentDestroyable;
    int *items = reinterpret_cast<int **>(componentDestroyable)[2];
    while (reinterpret_cast<int **>(componentDestroyable)[3] != items) {
        int number = *items;
        CGameObject *gameObject = CLevel::GetLevel()->FindObjectInRooms(number);
        if (gameObject) {
            CDestroyableComponent *destroyableComponent = static_cast<CDestroyableComponent *>(gameObject->GetComponent(0x2f));
            if (destroyableComponent != 0 && destroyableComponent->m_componentDestroyable->m_unk_4 >= 1) {
                destroyableComponent->m_componentDestroyable->m_unk_4 = 0xffffffff;
                destroyableComponent->Die();
            }
        }
        items = &items[1];
        componentDestroyable = m_componentDestroyable;
    }
}

void CDestroyableComponent::Die()
{
    CAnimationComponent *animation = m_gameObject->m_animationComponent;
    animation->PlayAnimation(m_unk_28, 0);
    if (animation->m_unk_14 != 0)
        animation->m_controllers[0].m_unk_34 = false;

    PlayDestroySound();
    PlayDieEffect();
    DropAnyItems();
    ExecuteOnDieScript();

    if (m_componentDestroyable->m_unk_5E) {
        CCollisionComponent *collision =
            static_cast<CCollisionComponent *>(m_gameObject->GetComponent(0xe));
        collision->m_unk_50 = false;
    }

    DamageAllObjects();
    DestroyChildren();
    m_unk_6C = 2000;
}

void CDestroyableComponent::ExecuteOnHitScript()
{
    int script = m_unk_58;
    if (script == -1)
        return;

    if (CLuaScriptManager::Singleton == 0) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xa3,
               "../../src/Gameplay/Core/Scripts/LuaScript.h");
    }
    CLuaScriptManager::Singleton->StartFunction(script, 0, NULL);
}

void CDestroyableComponent::ExecuteOnDieScript()
{
    int script = m_unk_5C;
    if (script == -1)
        return;

    if (CLuaScriptManager::Singleton == 0) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xa3,
               "../../src/Gameplay/Core/Scripts/LuaScript.h");
    }
    CLuaScriptManager::Singleton->StartFunction(script, 0, NULL);
}

void CDestroyableComponent::PlayDestroySound()
{
    if (m_unk_4C.empty())
        return;

    int index = random(0, static_cast<int>(m_unk_4C.size()) - 1);
    glitch::core::vector3df position =
        m_gameObject->GetSceneNode()->getAbsolutePosition();
    const char *sound = m_unk_4C[index];

    if (VoxSoundManager::Singleton == 0) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d,
               "../../src/IO/Audio/VoxSoundManager.h");
    }
    VoxSoundManager::Singleton->Play(sound, position, 0, false);
}

void CDestroyableComponent::Update(int deltaTime)
{
    if (!m_componentDestroyable->m_unk_5F)
        return;

    int destructionTimer = m_unk_6C;
    if (destructionTimer > 0) {
        m_unk_6C = destructionTimer - deltaTime;
        return;
    }
    if (destructionTimer == 0)
        return;

    if (!m_gameObject->IsVisible())
        return;

    CGameObject *player = CLevel::GetLevel()->GetPlayer();
    float offsetX = m_gameObject->m_unk_58.X - player->m_unk_58.X;
    float offsetY = m_gameObject->m_unk_58.Y - player->m_unk_58.Y;
    float offsetZ = m_gameObject->m_unk_58.Z - player->m_unk_58.Z;
    float dot = offsetX * player->m_unk_A8.X +
                offsetY * player->m_unk_A8.Y +
                offsetZ * player->m_unk_A8.Z;
    if (dot < 0.0f)
        m_gameObject->SetVisible(false);
}

void CDestroyableComponent::InitAnimations()
{
    m_unk_2C.clear();
    m_unk_14.clear();

    for (size_t i = 0; i < m_componentDestroyable->m_unk_20.size(); ++i) {
        const CContainerHitProperty &property =
            m_componentDestroyable->m_unk_20[i];
        int animationId =
            m_gameObject->m_animationComponent->GetAnimnationIdFromName(
                property.m_unk_4.c_str());
        m_unk_2C.push_back(animationId);
        m_unk_14.push_back(property.m_unk_0);
    }

    m_unk_14.push_back(m_componentDestroyable->m_unk_4);
    m_unk_38 = &m_unk_2C[0];
    m_unk_20 = &m_unk_14[0];
    m_unk_28 = m_gameObject->m_animationComponent->GetAnimnationIdFromName(
        m_componentDestroyable->m_unk_1C.c_str());
}

CDestroyableComponent::~CDestroyableComponent()
{
    if (m_componentDestroyable != NULL &&
        m_componentDestroyable != m_unk_8) {
        delete m_componentDestroyable;
        m_componentDestroyable = NULL;
    }
}

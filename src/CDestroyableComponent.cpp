#include "glitch/ps/PSConstants.h"
#include "game/CDestroyableComponent.h"
#include "game/CAnimationComponent.h"
#include "game/CComponentDestroyable.h"
#include "game/CDamage.h"
#include "game/CDecalComponent.h"
#include "game/CEffectComponent.h"
#include "game/CGameObject.h"
#include "game/CContainerDestroySound.h"
#include "game/CContainerHitProperty.h"
#include "game/CItemsDroppableComponent.h"
#include "game/CLevel.h"
#include "game/CZone.h"
#include "game/VoxSoundManager.h"
#include "glitch/core/vector3d.h"
#include "glitch/scene/ISceneNode.h"
#include "game/CCollisionComponent.h"
#include "game/CContainerDestroyableObject.h"
#include "game/CGameProgress.h"
#include "game/CLuaScriptManager.h"
#include "game/CMemoryStream.h"
#include "functions.h"
#include "globals.h"


void CDestroyableComponent::InitSounds()
{
    m_unk_3C.clear();
    for (__typeof__(m_componentDestroyable->m_unk_20.begin()) it = m_componentDestroyable->m_unk_20.begin(); it != m_componentDestroyable->m_unk_20.end(); ++it) {
        const glitch::core::stringc &sound = it->m_unk_8;
        if (!sound.empty())
            m_unk_3C.push_back(sound.c_str());
    }
    const std::vector<const char *> &cv = m_unk_3C;
    m_unk_48 = const_cast<const char **>(&*cv.begin());

    for (__typeof__(m_componentDestroyable->m_unk_3C.begin()) jt = m_componentDestroyable->m_unk_3C.begin(); jt != m_componentDestroyable->m_unk_3C.end(); ++jt) {
        const glitch::core::stringc &sound = jt->m_unk_0;
        if (!sound.empty())
            m_unk_4C.push_back(sound.c_str());
    }
}

void CDestroyableComponent::DropAnyItems()
{
    CItemsDroppableComponent *droppable =
        static_cast<CItemsDroppableComponent *>(
            m_gameObject->GetComponent(0x37));
    if (droppable != NULL)
        droppable->DropItems();
}

void CDestroyableComponent::PlayHitSound()
{
    if (m_unk_48 == m_unk_3C.end().base())
        return;

    glitch::core::vector3df position =
        m_gameObject->GetSceneNode()->getAbsolutePosition();
    const char *sound = *m_unk_48;

    if (VoxSoundManager::Singleton == 0)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d,
               "../../src/IO/Audio/VoxSoundManager.h");
    VoxSoundManager::Singleton->Play(sound, position, 0, false);

    ++m_unk_48;
    if (m_unk_48 == m_unk_3C.end().base())
        m_unk_48 = m_unk_3C.begin().base();
}

void CDestroyableComponent::PlayHitAnimation()
{
    CAnimationComponent *animation = m_gameObject->m_animationComponent;
    animation->PlayAnimation(*m_unk_38, 0);

    animation = m_gameObject->m_animationComponent;
    if (animation->m_unk_14 != 0)
        animation->m_controllers[0].m_unk_34 = false;

    ++m_unk_38;
    if (m_unk_38 == m_unk_2C.end().base())
        m_unk_38 = m_unk_2C.begin().base();
}

void CDestroyableComponent::PlayHitEffect()
{
    int effectId = m_componentDestroyable->m_unk_2C;
    if (effectId <= 0)
        return;

    CGameObject *object =
        CLevel::GetLevel()->GetElementById(effectId, true, false);
    if (object == NULL)
        return;

    if (m_unk_60 != NULL)
        m_unk_60->addChild(object->GetSceneNode());
    else
        m_gameObject->GetSceneNode()->addChild(object->GetSceneNode());

    CEffectComponent *effect =
        static_cast<CEffectComponent *>(object->GetComponent(0x47));
    effect->SetVisible(true);
    effect->Restart(false);
}

void CDestroyableComponent::PlayDieEffect()
{
    int effectId = m_componentDestroyable->m_unk_34;
    if (effectId <= 0)
        return;

    CGameObject *object =
        CLevel::GetLevel()->GetElementById(effectId, true, false);
    if (object == NULL)
        return;

    if (m_unk_64 != NULL)
        m_unk_64->addChild(object->GetSceneNode());
    else
        m_gameObject->GetSceneNode()->addChild(object->GetSceneNode());

    CEffectComponent *effect =
        static_cast<CEffectComponent *>(object->GetComponent(0x47));
    effect->SetVisible(true);
    effect->Restart(false);
}

void CDestroyableComponent::DropDecal() const
{
    int decalId = m_componentDestroyable->m_unk_4C;
    if (decalId <= 0)
        return;

    CGameObject *object = CLevel::GetLevel()->FindObjectInRoom(
        decalId, m_gameObject->m_unk_CC);
    if (object == NULL)
        return;

    CDecalComponent *decal =
        static_cast<CDecalComponent *>(object->GetComponent(0x1f));
    if (decal != NULL)
        decal->Activate();
}

void CDestroyableComponent::DamageAllObjects() const
{
    if (static_cast<float>(m_componentDestroyable->m_unk_50) < 0.01f ||
        m_componentDestroyable->m_unk_58 < 0.01f)
        return;

    CGameObject *player = CLevel::GetLevel()->GetPlayer();
    if (m_componentDestroyable->m_unk_5C)
        DamageSingleObject(player);

    std::vector<CGameObject *> &objects =
        m_gameObject->m_unk_CC->m_unk_54;
    for (std::vector<CGameObject *>::iterator it = objects.begin();
         it != objects.end(); ++it) {
        if (*it != player)
            DamageSingleObject(*it);
    }
}

void CDestroyableComponent::DamageSingleObject(CGameObject *target) const
{
    CGameObject *object = m_gameObject;
    if (object == target)
        return;

    float distance = (object->m_unk_58 - target->m_unk_58).getLength();

    float damageRange = static_cast<float>(m_componentDestroyable->m_unk_50);
    if (!(distance <= damageRange))
        return;

    float maxDamage = m_componentDestroyable->m_unk_54;
    float damageAmount = m_componentDestroyable->m_unk_58;
    if (damageRange == 0.0f)
        damageAmount = (maxDamage + damageAmount) * 0.5f;
    else
        damageAmount = (distance / damageRange) * (maxDamage - damageAmount) + damageAmount;

    CDamage damage(damageAmount);
    damage.m_unk_2E = !m_componentDestroyable->m_unk_5D;
    target->ReceiveDamage(damage);
}

bool CDestroyableComponent::IsDestroyed()
{
    return m_componentDestroyable->m_unk_4 <= 0;
}

void CDestroyableComponent::ResetComponent()
{
    Init();
}

void CDestroyableComponent::ReInit()
{
    Init();
}

CDestroyableComponent::CDestroyableComponent(CGameObject *gameObject)
    : IComponent(gameObject), m_unk_20(NULL), m_unk_38(NULL), m_unk_48(NULL), m_unk_58(-1), m_unk_5C(-1), m_unk_60(NULL), m_unk_64(NULL), m_unk_68(0), m_unk_6C(0)
{
}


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
    m_gameObject->m_animationComponent->PlayAnimation(m_unk_28, 0);
    if (m_gameObject->m_animationComponent->m_unk_14 != 0)
        m_gameObject->m_animationComponent->m_controllers[0].m_unk_34 = false;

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

    std::vector<CContainerHitProperty>::const_iterator it = m_componentDestroyable->m_unk_20.begin();
    for (; it != m_componentDestroyable->m_unk_20.end(); ++it) {
        const CContainerHitProperty &property = *it;
        int animationId =
            m_gameObject->m_animationComponent->GetAnimnationIdFromName(
                property.m_unk_4.c_str());
        m_unk_2C.push_back(animationId);
        m_unk_14.push_back(property.m_unk_0);
    }

    m_unk_14.push_back(m_componentDestroyable->m_unk_4);
    std::vector<int>::iterator a = m_unk_2C.begin();
    m_unk_38 = &a[0];
    std::vector<int>::iterator b = m_unk_14.begin();
    m_unk_20 = &b[0];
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


void CDestroyableComponent::Init()
{
    InitAnimations();
    InitSounds();

    m_unk_60 = m_gameObject->GetSceneNode()->getSceneNodeFromUID(
        m_componentDestroyable->m_unk_30.c_str());
    m_unk_64 = m_gameObject->GetSceneNode()->getSceneNodeFromUID(
        m_componentDestroyable->m_unk_38.c_str());

    if (!m_unk_60) {
        m_unk_60 = m_gameObject->GetSceneNode()->getSceneNodeFromUID((m_componentDestroyable->m_unk_30 + "-node").c_str());
    }

    if (!m_unk_64) {
        m_unk_64 = m_gameObject->GetSceneNode()->getSceneNodeFromUID((m_componentDestroyable->m_unk_38 + "-node").c_str());
    }

    const glitch::core::stringc &script = m_componentDestroyable->m_unk_48;
    const char *data = script.c_str();
    int size = static_cast<int>(script.size());
    CLuaScriptManager::GetInstance()->LoadFromBuffer(data, size, "destroyableScript", true);

    char funcName[128];
    std::sprintf(funcName, "Obj%d_OnEnter", m_gameObject->m_unk_54);
    m_unk_58 = CLuaScriptManager::GetInstance()->GetFuncRef(funcName);

    std::sprintf(funcName, "Obj%d_OnExit", m_gameObject->m_unk_54);
    m_unk_5C = CLuaScriptManager::GetInstance()->GetFuncRef(funcName);

    m_componentDestroyable->m_unk_4 = m_unk_68;
    m_unk_6C = 0;
}

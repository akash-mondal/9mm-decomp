#include "game/CEnemySoundsComponent.h"
#include "game/CComponentEnemySounds.h"
#include "game/CGameObject.h"
#include "game/EnemySoundsManager.h"
#include "glitch/core/vector3d.h"
#include <stdio.h>

extern char g_00529348[];

void CEnemySoundsComponent::Init()
{
}

void CEnemySoundsComponent::ReInit()
{
}

void CEnemySoundsComponent::ResetComponent()
{
}

void CEnemySoundsComponent::Update(int)
{
}

void CEnemySoundsComponent::PlayDieSound() const
{
    glitch::core::vector3df position = m_gameObject->m_unk_58;
    int soundId = m_componentEnemySounds->m_unk_4;
    EnemySoundsManager::GetInstance()->PlayDieSound(soundId, position, m_gameObject);
}

void CEnemySoundsComponent::PlayHurtSound() const
{
    glitch::core::vector3df position = m_gameObject->m_unk_58;
    int soundId = m_componentEnemySounds->m_unk_4;
    EnemySoundsManager::GetInstance()->PlayHurtSound(soundId, position);
}

void CEnemySoundsComponent::PlayTalkSound() const
{
    bool playTaunt = m_componentEnemySounds->m_unk_8;
    CGameObject *gameObject = m_gameObject;
    glitch::core::vector3df position = gameObject->m_unk_58;
    int soundId = m_componentEnemySounds->m_unk_4;
    EnemySoundsManager::GetInstance()->PlayTalkSound(soundId, position, -1, gameObject, playTaunt);
}

__attribute__((flatten)) CEnemySoundsComponent::CEnemySoundsComponent(CGameObject *gameObject)
    : IComponent(gameObject)
{
    *reinterpret_cast<void **>(this) = g_00529348;
}

CEnemySoundsComponent::~CEnemySoundsComponent()
{
    *reinterpret_cast<void **>(this) = g_00529348;
    if (m_componentEnemySounds != 0 && m_componentEnemySounds != m_unk_8) {
        delete m_componentEnemySounds;
        m_componentEnemySounds = 0;
    }
}

void CEnemySoundsComponent::Load(CMemoryStream *stream)
{
    if (stream) {
        m_componentEnemySounds = new CComponentEnemySounds;
        m_componentEnemySounds->Load(stream);
    } else {
        m_componentEnemySounds = static_cast<CComponentEnemySounds *>(m_unk_8);
    }

    if (!m_componentEnemySounds) {
        printf("assert %s failed(%d) %s\n", "m_pLocalTemplate", 0x2a,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Components/EnemySoundsComponent.cpp");
    }
}

int CEnemySoundsComponent::GetType() const
{
    return 0x2e;
}

void CEnemySoundsComponent::Enable(bool enabled)
{
    m_unk_D = enabled;
}

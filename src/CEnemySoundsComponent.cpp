#include "glitch/ps/PSConstants.h"
#include "game/CEnemySoundsComponent.h"
#include "game/CComponentEnemySounds.h"
#include "game/CGameObject.h"
#include "game/EnemySoundsManager.h"
#include "glitch/core/vector3d.h"
#include <stdio.h>



void CEnemySoundsComponent::Enable(bool enabled)
{
    m_unk_D = enabled;
}

int CEnemySoundsComponent::GetType() const
{
    return 0x2e;
}

void CEnemySoundsComponent::PlayTalkSound() const
{
    EnemySoundsManager::GetInstance()->PlayTalkSound(m_componentEnemySounds->m_unk_4, m_gameObject->m_unk_58, -1, m_gameObject, m_componentEnemySounds->m_unk_8);
}

void CEnemySoundsComponent::PlayHurtSound() const
{
    EnemySoundsManager::GetInstance()->PlayHurtSound(m_componentEnemySounds->m_unk_4, m_gameObject->m_unk_58);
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

CEnemySoundsComponent::~CEnemySoundsComponent()
{
    if (m_componentEnemySounds != 0 && m_componentEnemySounds != m_unk_8) {
        delete m_componentEnemySounds;
        m_componentEnemySounds = 0;
    }
}

void CEnemySoundsComponent::PlayDieSound() const
{
    EnemySoundsManager::GetInstance()->PlayDieSound(m_componentEnemySounds->m_unk_4, m_gameObject->m_unk_58, m_gameObject);
}

void CEnemySoundsComponent::Update(int)
{
}

void CEnemySoundsComponent::ResetComponent()
{
}

void CEnemySoundsComponent::ReInit()
{
}

void CEnemySoundsComponent::Init()
{
}

// place unknown
__attribute__((flatten)) CEnemySoundsComponent::CEnemySoundsComponent(CGameObject *gameObject)
    : IComponent(gameObject)
{
}

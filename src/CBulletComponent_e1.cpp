#include "game/CBulletComponent.h"
#include "functions.h"
#include "globals.h"
#include "game/CSoldierAIComponent.h"

void CBulletComponent::SetBulletDodged(bool value)
{
    m_hasDodgedThisBullet = value;
}

int CBulletComponent::GetWeaponType()
{
    return m_weaponType;
}

void CBulletComponent::Init()
{
    ReInit();
}

int CBulletComponent::GetType() const
{
    return 0x1a;
}

bool CBulletComponent::HasDodgedThisBullet()
{
    return m_hasDodgedThisBullet;
}

int CBulletComponent::GetSenderTeam() const
{
    if (!m_unk_74) {
        return -1;
    }
    CSoldierAIComponent *soldierAIComponent = static_cast<CSoldierAIComponent *>(m_unk_74->GetComponent(0x2d));
    if (soldierAIComponent) {
        return soldierAIComponent->GetTeam();
    }
    return 0;
}

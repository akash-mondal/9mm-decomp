#include "game/CBulletComponent.h"
#include "functions.h"
#include "globals.h"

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

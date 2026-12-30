#include "game/CBulletComponent.h"
#include "game/CGameObject.h"
#include "game/CLevel.h"
#include "functions.h"
#include "globals.h"

void CBulletComponent::OnEnemyHit()
{
    ApplySplashDamage();
    int number = m_componentBullet->m_unk_2C;
    if (number >= 1) {
        CGameObject *gameObject = CLevel::GetLevel()->GetElementById(number, 1, 0);
        if (gameObject) {
            TriggerExplosion(gameObject);
        }
    }
}

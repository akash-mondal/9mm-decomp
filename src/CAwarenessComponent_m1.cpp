#include "game/CAwarenessComponent.h"
#include "game/CAIController.h"
#include "game/CGameObject.h"
#include "game/CComponentAwareness.h"
#include "game/CHealthComponent.h"
#include "game/CLevel.h"
#include "game/CTarget.h"
#include "game/CZone.h"
#include "game/CZonesManager.h"
#include "glitch/core/vector3d.h"
#include <algorithm>
#include <cstdio>

void CAwarenessComponent::DetectTarget()
{
    if (m_gameObject->m_healthComponent->m_unk_14 <= 0.0f)
        return;

    std::vector<CTarget> targets;
    CGameObject *player = CLevel::GetLevel()->GetPlayer();

    if (m_unk_7C) {
        CTarget target;
        target.m_gameObject = m_unk_7C;
        target.m_unk_4 = 1;
        target.m_unk_10 = glitch::core::vector3df(0.0f, 0.0f, 0.0f);
        void (std::vector<CTarget>::*volatile pushTarget)(const CTarget &) =
            &std::vector<CTarget>::push_back;
        (targets.*pushTarget)(target);
    } else {
        if (m_gameObject->IsEnemy(player)) {
            CTarget target;
            target.m_gameObject = player;
            target.m_unk_4 = 1;
            target.m_unk_10 = glitch::core::vector3df(0.0f, 0.0f, 0.0f);
            void (std::vector<CTarget>::*volatile pushTarget)(const CTarget &) =
                &std::vector<CTarget>::push_back;
            (targets.*pushTarget)(target);
        }

        if (!CZonesManager::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x56,
                   "../../src/Gameplay/Core/Zones/ZonesManager.h");
        }

        CZonesManager *zonesManager = CZonesManager::Singleton;
        for (std::vector<CZone *>::iterator zoneIt = zonesManager->m_unk_24.begin();
             zoneIt != zonesManager->m_unk_24.end(); ++zoneIt) {
            CZone *zone = *zoneIt;
            if (zone->m_unk_8C <= 0)
                continue;

            for (std::vector<CGameObject *>::iterator objectIt = zone->m_unk_54.begin();
                 objectIt != zone->m_unk_54.end(); ++objectIt) {
                CGameObject *object = *objectIt;
                if (m_gameObject == object)
                    continue;
                if (object->GetTeam() == -1)
                    continue;
                if (!object->IsTargetable())
                    continue;
                if (!object->IsVisible())
                    continue;
                if (object->IsDead())
                    continue;
                if (!m_gameObject->IsEnemy(object))
                    continue;

                CTarget target;
                target.m_gameObject = object;
                target.m_unk_4 = 1;
                target.m_unk_10 = glitch::core::vector3df(0.0f, 0.0f, 0.0f);
                void (std::vector<CTarget>::*volatile pushTarget)(const CTarget &) =
                    &std::vector<CTarget>::push_back;
                (targets.*pushTarget)(target);
            }
        }
    }

    int targetCount = static_cast<int>(targets.size());
    m_unk_50 = targetCount * 5 + 5;

    if (targetCount != 0) {
        for (std::vector<CTarget>::iterator it = targets.begin(); it != targets.end(); ++it)
            DetectTarget(*it);

        std::sort(targets.begin(), targets.end());

        CTarget &target = targets.front();
        m_unk_55 = (target.m_unk_4 >> 1) & 1;
        m_unk_56 = (target.m_unk_4 >> 2) & 1;
        m_unk_58 = (target.m_unk_4 >> 7) & 1;
        m_unk_59 = (target.m_unk_4 >> 8) & 1;
        m_unk_5A = (target.m_unk_4 >> 4) & 1;
        m_unk_68 = target.m_unk_10;
        m_zone = target.m_zone;
        m_unk_64 = target.m_unk_C;
        SetCurrentTarget(target.m_gameObject);
    } else {
        SetCurrentTarget(NULL);
    }
}

void CAwarenessComponent::DetectTarget(CTarget &target)
{
    unsigned int initialFlags = target.m_unk_4;
    if (!(initialFlags & 1))
        return;

    target.m_unk_4 = initialFlags & 0xfffffe21u;

    CGameObject *object = target.m_gameObject;
    if (object->IsDead()) {
        target.m_unk_4 = 0;
        target.m_unk_8 = 0.0f;
        return;
    }

    CGameObject *self = m_gameObject;
    CZone *selfZone = self->m_unk_CC;
    if (selfZone && !selfZone->IsCollisionActive())
        return;

    bool alertIfUnaware = (initialFlags & 0xa) == 0;
    float deltaX = object->m_unk_58.X - self->m_unk_58.X;
    float deltaY = object->m_unk_58.Y - self->m_unk_58.Y;
    float deltaZ = object->m_unk_58.Z - self->m_unk_58.Z;
    float horizontalDistance = deltaX * deltaX + deltaY * deltaY;
    target.m_unk_C = horizontalDistance + deltaZ * deltaZ;

    float closeRange = m_componentAwareness->m_unk_14;
    if (horizontalDistance <= closeRange * closeRange) {
        target.m_unk_4 |= 8;
        if (alertIfUnaware)
            target.m_unk_4 |= 0x40;

        m_unk_57 = true;
        m_unk_68 = object->m_unk_58;
        m_zone = object->m_unk_CC;

        if (!CAIController::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x27,
                   "../../src/Gameplay/Core/Ai/AiController.h");
        }
        CAIController::Singleton->RegisterLastPositionOfTarget(m_unk_68, m_gameObject, m_zone);
    }

    if (m_unk_60 * m_unk_60 < horizontalDistance)
        return;

    glitch::core::vector3df direction = glitch::core::vector3df(deltaX, deltaY, 0.0f);
    direction.normalize();

    self = m_gameObject;
    float facing = self->m_unk_A8.X * direction.X
                 + self->m_unk_A8.Y * direction.Y
                 + self->m_unk_A8.Z * direction.Z;
    if (facing < m_unk_5C)
        return;

    float startHeight = self->GetHeight() * m_componentAwareness->m_unk_20 / 100.0f;
    glitch::core::vector3df startPoint(
        self->m_unk_58.X + 0.0f,
        self->m_unk_58.Y + 0.0f,
        self->m_unk_58.Z + startHeight);

    float endHeight = object->GetHeight() * 0.75f;
    CZone *endZone = object->m_unk_CC;
    glitch::core::vector3df endPoint(
        object->m_unk_58.X + 0.0f,
        object->m_unk_58.Y + 0.0f,
        object->m_unk_58.Z + endHeight);

    CZone *startZone = self->m_unk_CC;
    if (CLevel::GetLevel()->VisibilityCheck(startPoint, startZone, endPoint, endZone, true, false))
        target.m_unk_4 |= 2;

    target.m_unk_4 |= 4;
    if (horizontalDistance < m_componentAwareness->m_unk_18 * m_componentAwareness->m_unk_18)
        target.m_unk_4 |= 0x80;

    float nearRange = m_componentAwareness->m_unk_18 * 0.8f;
    if (horizontalDistance < nearRange * nearRange)
        target.m_unk_4 |= 0x100;

    if (alertIfUnaware)
        target.m_unk_4 |= 0x40;

    float meleeRange = m_componentAwareness->m_unk_1C;
    if (horizontalDistance < meleeRange * meleeRange)
        target.m_unk_4 |= 0x10;

    target.m_unk_4 |= 0x20;
    target.m_unk_10 = object->m_unk_58;
    target.m_zone = object->m_unk_CC;

    if (!CAIController::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x27,
               "../../src/Gameplay/Core/Ai/AiController.h");
    }
    CAIController::Singleton->RegisterLastPositionOfTarget(m_unk_68, m_gameObject, m_zone);
}

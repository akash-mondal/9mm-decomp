#include "game/CEnemySpawnPointComponent.h"
#include "game/CComponentEnemySpawnPoint.h"
#include "game/CContainerWaypoint.h"
#include "game/CGameObject.h"
#include "game/CLevel.h"
#include "game/CSoldierAIComponent.h"
#include "game/ILevelPool.h"

#include <algorithm>

CGameObject *CEnemySpawnPointComponent::SpawnEnemy()
{
    CGameObject *enemy = NULL;

    for (int i = 0; i < static_cast<int>(m_unk_28.size()); ++i) {
        enemy = static_cast<ILevelPool *>(CLevel::GetLevel())->GetElementById(m_unk_28[i], true, true);
        if (enemy) {
            if (i + 1 < static_cast<int>(m_unk_28.size())) {
                std::rotate(m_unk_28.begin() + i, m_unk_28.begin() + i + 1, m_unk_28.end());
            }
            break;
        }
    }

    if (enemy) {
        m_unk_18 = 0;
        enemy->Init(NULL);
        enemy->ResetObject();
        enemy->SetPosition(m_gameObject->m_unk_58);
        enemy->SetRotation(m_gameObject->m_unk_64);
        enemy->ResetOldPosition();
        enemy->SetZone(m_gameObject->m_unk_CC);

        if (!m_componentEnemySpawnPoint->m_unk_24.empty()) {
            CSoldierAIComponent *ai = static_cast<CSoldierAIComponent *>(enemy->GetComponent(0x2d));
            ai->m_unk_7C = 1;
            ai->StarRunningToWaypoint(m_unk_34[0]);
            ai->SetForceCover(m_componentEnemySpawnPoint->m_unk_5);
            if (m_componentEnemySpawnPoint->m_unk_24.size() >= 2) {
                std::rotate(m_unk_34.begin(), m_unk_34.begin() + 1, m_unk_34.end());
            }
        }
    }

    return enemy;
}

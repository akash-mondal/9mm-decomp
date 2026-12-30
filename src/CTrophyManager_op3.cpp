#include "game/CTrophyManager.h"
#include <cstring>

static const int LEVEL_STATISTICS_COUNT = 8;

void CTrophyManager::OnMpMatchStarted()
{
    m_unk_4C = 0;
    memset(&m_levelStatistics, 0, LEVEL_STATISTICS_COUNT * sizeof(int));
    m_achievementsThisLevel.resize(0);
}

CTrophyManager::~CTrophyManager()
{
}

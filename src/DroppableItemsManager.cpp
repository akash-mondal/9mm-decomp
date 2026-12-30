#include "game/DroppableItemsManager.h"

int getRand(int, int);

DroppableItemsManager::DroppableItemsManager()
{
    void *(*volatile zero)(void *, int, size_t) = memset;
    zero(this, 0, 12);
}

int DroppableItemsManager::GetRandomDroppableObjectID()
{
    int random = getRand(0, m_unk_C);
    const std::vector<std::pair<int, int> >::size_type count = m_unk_0.size();

    for (std::vector<std::pair<int, int> >::size_type index = 0; index != count; ++index) {
        int cumulative = 0;
        for (std::vector<std::pair<int, int> >::size_type current = 0; current <= index; ++current) {
            cumulative += m_unk_0[current].second;
        }

        if (random <= cumulative)
            return m_unk_0[index].first;
    }

    return 0;
}

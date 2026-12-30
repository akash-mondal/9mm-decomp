#include "game/CArmorManager.h"
#include <cstring>

CArmorManager::CArmorManager()
    : m_isArmorDestroyed(false), m_armorAmount(0.0f)
{
    enum { TYPE_COUNT = 3 };

    m_unk_8[TYPE_COUNT] = 4;
    memset(m_unk_8, 0, TYPE_COUNT * sizeof(int));
}

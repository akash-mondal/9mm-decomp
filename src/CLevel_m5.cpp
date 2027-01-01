#include "game/CLevel.h"
#include "functions.h"
#include <algorithm>
#include "game/C9mmSceneManager.h"
#include "game/CPVSCellSpace.h"
#include "glitch/scene/CCameraSceneNode.h"

extern C9mmSceneManager *g_sceneManager;

template<typename Iterator, typename Value>
Iterator binary_find(Iterator first, Iterator last, Value value)
{
    Iterator it = std::lower_bound(first, last, value);
    if (it != last && *it == value)
        return it;
    return last;
}

unsigned long long CLevel::PackLOMAP(unsigned int low, unsigned int high)
{
    return (static_cast<unsigned long long>(high) << 32) | static_cast<unsigned long long>(low);
}

void CLevel::updateCell(glitch::core::vector3df pos)
{
    if (!m_unk_320) {
        return;
    }

    int cell = m_cpvsCellSpace.getCellForPosition(pos);
    if (cell == m_unk_31C) {
        return;
    }

    m_unk_31C = cell;
    std::vector<unsigned int>::iterator it =
        binary_find(m_unk_2F4.begin(), m_unk_2F4.end(), cell);
    std::vector<unsigned int>::iterator begin = m_unk_2F4.begin();
    if (it != m_unk_2F4.end()) {
        m_unk_318 = static_cast<unsigned int>(it - begin);
    } else if (m_unk_300.size() <= 31) {
        m_unk_318 = static_cast<unsigned int>(m_unk_2E8.size());
    } else {
        m_unk_318 = static_cast<unsigned int>(m_unk_2DC.size());
    }
}

void CLevel::UpdatePVS()
{
    if (!m_unk_320) {
        return;
    }

    updateCell(g_sceneManager->m_cameraSceneNode->getAbsolutePosition());
}

bool CLevel::isCurrentCellValid()
{
    if (!m_unk_320) {
        return false;
    }

    int count = (m_unk_300.size() <= 31)
        ? static_cast<int>(m_unk_2E8.size())
        : static_cast<int>(m_unk_2DC.size());
    return m_unk_318 < count;
}

bool CLevel::isSceneNodePresent(unsigned long long key)
{
    if (!m_unk_320) {
        return true;
    }

    unsigned long long mask = (m_unk_300.size() <= 31)
        ? static_cast<unsigned long long>(m_unk_2E8[m_unk_318])
        : m_unk_2DC[m_unk_318];

    std::map<unsigned long long, unsigned int>::iterator it = m_unk_300.find(key);
    if (it == m_unk_300.end()) {
        return true;
    }

    unsigned long long bitmask = 1ULL << static_cast<unsigned char>(it->second);
    return (mask & bitmask) != 0;
}

void CLevel::UnloadPVS()
{
    m_unk_2DC.clear();
    m_unk_2E8.clear();
    m_unk_300.clear();
    m_unk_2F4.clear();
}

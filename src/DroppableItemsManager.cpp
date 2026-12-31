#include "glitch/ps/PSConstants.h"
#include "game/DroppableItemsManager.h"

int getRand(int, int);

DroppableItemsManager::DroppableItemsManager()
{
}

int DroppableItemsManager::GetRandomDroppableObjectID()
{
    int random = getRand(0, m_unk_C);

    for (unsigned int index = 0; index != m_unk_0.size(); ++index) {
        int cumulative = 0;
        for (unsigned int current = 0; current != index + 1; ++current)
            cumulative += m_unk_0[current].second;

        if (random <= cumulative)
            return m_unk_0[index].first;
    }

    return 0;
}

void DroppableItemsManager::Init(int level)
{
    m_unk_0.clear();
    m_unk_C = 0;

    switch (level) {
    case 0:
        m_unk_0.push_back(std::make_pair(-3, 5));
        m_unk_0.push_back(std::make_pair(-2, 25));
        m_unk_0.push_back(std::make_pair(9138, 20));
        m_unk_0.push_back(std::make_pair(9079, 10));
        m_unk_0.push_back(std::make_pair(9107, 5));
        m_unk_0.push_back(std::make_pair(9139, 5));
        m_unk_0.push_back(std::make_pair(9061, 8));
        m_unk_0.push_back(std::make_pair(9140, 7));
        m_unk_0.push_back(std::make_pair(5028, 8));
        break;
    case 1:
        m_unk_0.push_back(std::make_pair(-3, 5));
        m_unk_0.push_back(std::make_pair(-2, 18));
        m_unk_0.push_back(std::make_pair(9138, 17));
        m_unk_0.push_back(std::make_pair(9079, 3));
        m_unk_0.push_back(std::make_pair(9107, 2));
        m_unk_0.push_back(std::make_pair(9134, 2));
        m_unk_0.push_back(std::make_pair(9181, 7));
        m_unk_0.push_back(std::make_pair(9139, 4));
        m_unk_0.push_back(std::make_pair(9108, 5));
        m_unk_0.push_back(std::make_pair(9061, 2));
        m_unk_0.push_back(std::make_pair(9140, 12));
        m_unk_0.push_back(std::make_pair(9063, 6));
        m_unk_0.push_back(std::make_pair(9144, 12));
        m_unk_0.push_back(std::make_pair(9071, 5));
        break;
    case 2:
        m_unk_0.push_back(std::make_pair(-3, 5));
        m_unk_0.push_back(std::make_pair(-2, 25));
        m_unk_0.push_back(std::make_pair(9138, 11));
        m_unk_0.push_back(std::make_pair(9079, 2));
        m_unk_0.push_back(std::make_pair(9107, 3));
        m_unk_0.push_back(std::make_pair(9134, 2));
        m_unk_0.push_back(std::make_pair(9181, 2));
        m_unk_0.push_back(std::make_pair(9139, 4));
        m_unk_0.push_back(std::make_pair(9108, 2));
        m_unk_0.push_back(std::make_pair(9061, 2));
        m_unk_0.push_back(std::make_pair(9182, 5));
        m_unk_0.push_back(std::make_pair(9140, 5));
        m_unk_0.push_back(std::make_pair(9063, 2));
        m_unk_0.push_back(std::make_pair(5028, 2));
        m_unk_0.push_back(std::make_pair(9110, 10));
        m_unk_0.push_back(std::make_pair(9144, 10));
        m_unk_0.push_back(std::make_pair(9071, 2));
        m_unk_0.push_back(std::make_pair(9109, 6));
        break;
    case 3:
        m_unk_0.push_back(std::make_pair(-3, 100));
        break;
    case 4:
        m_unk_0.push_back(std::make_pair(-3, 2));
        m_unk_0.push_back(std::make_pair(-2, 10));
        m_unk_0.push_back(std::make_pair(9138, 10));
        m_unk_0.push_back(std::make_pair(9079, 3));
        m_unk_0.push_back(std::make_pair(9107, 2));
        m_unk_0.push_back(std::make_pair(9134, 8));
        m_unk_0.push_back(std::make_pair(9181, 2));
        m_unk_0.push_back(std::make_pair(9139, 2));
        m_unk_0.push_back(std::make_pair(9108, 4));
        m_unk_0.push_back(std::make_pair(9061, 2));
        m_unk_0.push_back(std::make_pair(9182, 4));
        m_unk_0.push_back(std::make_pair(9140, 12));
        m_unk_0.push_back(std::make_pair(9063, 2));
        m_unk_0.push_back(std::make_pair(5028, 2));
        m_unk_0.push_back(std::make_pair(9110, 6));
        m_unk_0.push_back(std::make_pair(9144, 10));
        m_unk_0.push_back(std::make_pair(9071, 2));
        m_unk_0.push_back(std::make_pair(9109, 2));
        m_unk_0.push_back(std::make_pair(9184, 7));
        m_unk_0.push_back(std::make_pair(9141, 1));
        m_unk_0.push_back(std::make_pair(9174, 7));
        break;
    case 5:
        m_unk_0.push_back(std::make_pair(-2, 10));
        m_unk_0.push_back(std::make_pair(9138, 7));
        m_unk_0.push_back(std::make_pair(9079, 3));
        m_unk_0.push_back(std::make_pair(9107, 2));
        m_unk_0.push_back(std::make_pair(9134, 3));
        m_unk_0.push_back(std::make_pair(9181, 3));
        m_unk_0.push_back(std::make_pair(9139, 1));
        m_unk_0.push_back(std::make_pair(9108, 2));
        m_unk_0.push_back(std::make_pair(9061, 1));
        m_unk_0.push_back(std::make_pair(9182, 2));
        m_unk_0.push_back(std::make_pair(9183, 5));
        m_unk_0.push_back(std::make_pair(9140, 5));
        m_unk_0.push_back(std::make_pair(9063, 1));
        m_unk_0.push_back(std::make_pair(5028, 4));
        m_unk_0.push_back(std::make_pair(9110, 8));
        m_unk_0.push_back(std::make_pair(9144, 9));
        m_unk_0.push_back(std::make_pair(9071, 2));
        m_unk_0.push_back(std::make_pair(9109, 1));
        m_unk_0.push_back(std::make_pair(9184, 2));
        m_unk_0.push_back(std::make_pair(9135, 7));
        m_unk_0.push_back(std::make_pair(9141, 1));
        m_unk_0.push_back(std::make_pair(9174, 2));
        m_unk_0.push_back(std::make_pair(9177, 5));
        m_unk_0.push_back(std::make_pair(9142, 5));
        m_unk_0.push_back(std::make_pair(9178, 9));
        m_unk_0.push_back(std::make_pair(9143, 2));
        m_unk_0.push_back(std::make_pair(9119, 2));
        break;
    case 6:
        m_unk_0.push_back(std::make_pair(-3, 3));
        m_unk_0.push_back(std::make_pair(-2, 12));
        m_unk_0.push_back(std::make_pair(9138, 8));
        m_unk_0.push_back(std::make_pair(9079, 3));
        m_unk_0.push_back(std::make_pair(9107, 3));
        m_unk_0.push_back(std::make_pair(9134, 5));
        m_unk_0.push_back(std::make_pair(9181, 3));
        m_unk_0.push_back(std::make_pair(9139, 2));
        m_unk_0.push_back(std::make_pair(9108, 3));
        m_unk_0.push_back(std::make_pair(9061, 2));
        m_unk_0.push_back(std::make_pair(9182, 2));
        m_unk_0.push_back(std::make_pair(9183, 3));
        m_unk_0.push_back(std::make_pair(9140, 5));
        m_unk_0.push_back(std::make_pair(9063, 2));
        m_unk_0.push_back(std::make_pair(5028, 2));
        m_unk_0.push_back(std::make_pair(9110, 6));
        m_unk_0.push_back(std::make_pair(9144, 9));
        m_unk_0.push_back(std::make_pair(9071, 2));
        m_unk_0.push_back(std::make_pair(9109, 1));
        m_unk_0.push_back(std::make_pair(9184, 2));
        m_unk_0.push_back(std::make_pair(9135, 1));
        m_unk_0.push_back(std::make_pair(9175, 6));
        m_unk_0.push_back(std::make_pair(9141, 2));
        m_unk_0.push_back(std::make_pair(9174, 1));
        m_unk_0.push_back(std::make_pair(9177, 3));
        m_unk_0.push_back(std::make_pair(9142, 2));
        m_unk_0.push_back(std::make_pair(9178, 1));
        m_unk_0.push_back(std::make_pair(9179, 6));
        m_unk_0.push_back(std::make_pair(9143, 2));
        m_unk_0.push_back(std::make_pair(9119, 1));
        break;
    case 7:
        m_unk_0.push_back(std::make_pair(-3, 3));
        m_unk_0.push_back(std::make_pair(-2, 14));
        m_unk_0.push_back(std::make_pair(9138, 7));
        m_unk_0.push_back(std::make_pair(9079, 2));
        m_unk_0.push_back(std::make_pair(9107, 2));
        m_unk_0.push_back(std::make_pair(9134, 2));
        m_unk_0.push_back(std::make_pair(9181, 3));
        m_unk_0.push_back(std::make_pair(9139, 2));
        m_unk_0.push_back(std::make_pair(9108, 2));
        m_unk_0.push_back(std::make_pair(9061, 2));
        m_unk_0.push_back(std::make_pair(9182, 2));
        m_unk_0.push_back(std::make_pair(9183, 2));
        m_unk_0.push_back(std::make_pair(9140, 5));
        m_unk_0.push_back(std::make_pair(9063, 3));
        m_unk_0.push_back(std::make_pair(5028, 6));
        m_unk_0.push_back(std::make_pair(9110, 4));
        m_unk_0.push_back(std::make_pair(9144, 8));
        m_unk_0.push_back(std::make_pair(9071, 2));
        m_unk_0.push_back(std::make_pair(9109, 1));
        m_unk_0.push_back(std::make_pair(9184, 2));
        m_unk_0.push_back(std::make_pair(9135, 1));
        m_unk_0.push_back(std::make_pair(9175, 2));
        m_unk_0.push_back(std::make_pair(9175, 6));
        m_unk_0.push_back(std::make_pair(9141, 2));
        m_unk_0.push_back(std::make_pair(9174, 2));
        m_unk_0.push_back(std::make_pair(9177, 2));
        m_unk_0.push_back(std::make_pair(9176, 6));
        m_unk_0.push_back(std::make_pair(9142, 3));
        m_unk_0.push_back(std::make_pair(9178, 4));
        m_unk_0.push_back(std::make_pair(9179, 4));
        m_unk_0.push_back(std::make_pair(9143, 2));
        m_unk_0.push_back(std::make_pair(9119, 1));
        break;
    case 8:
        m_unk_0.push_back(std::make_pair(-3, 100));
        break;
    case 9:
        m_unk_0.push_back(std::make_pair(-3, 5));
        m_unk_0.push_back(std::make_pair(-2, 10));
        m_unk_0.push_back(std::make_pair(9138, 5));
        m_unk_0.push_back(std::make_pair(9079, 1));
        m_unk_0.push_back(std::make_pair(9107, 2));
        m_unk_0.push_back(std::make_pair(9134, 1));
        m_unk_0.push_back(std::make_pair(9181, 2));
        m_unk_0.push_back(std::make_pair(9139, 1));
        m_unk_0.push_back(std::make_pair(9108, 2));
        m_unk_0.push_back(std::make_pair(9061, 2));
        m_unk_0.push_back(std::make_pair(9182, 1));
        m_unk_0.push_back(std::make_pair(9183, 2));
        m_unk_0.push_back(std::make_pair(9140, 10));
        m_unk_0.push_back(std::make_pair(9063, 3));
        m_unk_0.push_back(std::make_pair(5028, 2));
        m_unk_0.push_back(std::make_pair(9110, 4));
        m_unk_0.push_back(std::make_pair(9144, 9));
        m_unk_0.push_back(std::make_pair(9071, 2));
        m_unk_0.push_back(std::make_pair(9109, 2));
        m_unk_0.push_back(std::make_pair(9184, 2));
        m_unk_0.push_back(std::make_pair(9135, 2));
        m_unk_0.push_back(std::make_pair(9175, 2));
        m_unk_0.push_back(std::make_pair(9175, 2));
        m_unk_0.push_back(std::make_pair(9141, 5));
        m_unk_0.push_back(std::make_pair(9174, 3));
        m_unk_0.push_back(std::make_pair(9177, 3));
        m_unk_0.push_back(std::make_pair(9176, 2));
        m_unk_0.push_back(std::make_pair(9142, 6));
        m_unk_0.push_back(std::make_pair(9178, 4));
        m_unk_0.push_back(std::make_pair(9179, 5));
        m_unk_0.push_back(std::make_pair(9143, 2));
        m_unk_0.push_back(std::make_pair(9119, 2));
        break;
    case 10:
        m_unk_0.push_back(std::make_pair(-3, 1));
        m_unk_0.push_back(std::make_pair(-2, 5));
        m_unk_0.push_back(std::make_pair(9138, 2));
        m_unk_0.push_back(std::make_pair(9079, 1));
        m_unk_0.push_back(std::make_pair(9107, 1));
        m_unk_0.push_back(std::make_pair(9134, 3));
        m_unk_0.push_back(std::make_pair(9181, 4));
        m_unk_0.push_back(std::make_pair(9139, 2));
        m_unk_0.push_back(std::make_pair(9108, 1));
        m_unk_0.push_back(std::make_pair(9061, 2));
        m_unk_0.push_back(std::make_pair(9182, 1));
        m_unk_0.push_back(std::make_pair(9183, 2));
        m_unk_0.push_back(std::make_pair(9140, 3));
        m_unk_0.push_back(std::make_pair(9063, 2));
        m_unk_0.push_back(std::make_pair(5028, 2));
        m_unk_0.push_back(std::make_pair(9110, 2));
        m_unk_0.push_back(std::make_pair(9144, 5));
        m_unk_0.push_back(std::make_pair(9071, 2));
        m_unk_0.push_back(std::make_pair(9109, 1));
        m_unk_0.push_back(std::make_pair(9184, 2));
        m_unk_0.push_back(std::make_pair(9135, 1));
        m_unk_0.push_back(std::make_pair(9175, 2));
        m_unk_0.push_back(std::make_pair(9175, 1));
        m_unk_0.push_back(std::make_pair(9141, 1));
        m_unk_0.push_back(std::make_pair(9174, 5));
        m_unk_0.push_back(std::make_pair(9177, 2));
        m_unk_0.push_back(std::make_pair(9176, 1));
        m_unk_0.push_back(std::make_pair(9142, 6));
        m_unk_0.push_back(std::make_pair(9178, 5));
        m_unk_0.push_back(std::make_pair(9179, 5));
        m_unk_0.push_back(std::make_pair(9143, 1));
        m_unk_0.push_back(std::make_pair(9119, 1));
        m_unk_0.push_back(std::make_pair(9180, 4));
        m_unk_0.push_back(std::make_pair(9146, 22));
        m_unk_0.push_back(std::make_pair(9137, 1));
        m_unk_0.push_back(std::make_pair(9136, 5));
        break;
    case 11:
        m_unk_0.push_back(std::make_pair(-3, 5));
        m_unk_0.push_back(std::make_pair(-2, 5));
        m_unk_0.push_back(std::make_pair(9138, 8));
        m_unk_0.push_back(std::make_pair(9134, 5));
        m_unk_0.push_back(std::make_pair(9181, 5));
        m_unk_0.push_back(std::make_pair(9139, 5));
        m_unk_0.push_back(std::make_pair(9108, 1));
        m_unk_0.push_back(std::make_pair(9061, 2));
        m_unk_0.push_back(std::make_pair(9182, 2));
        m_unk_0.push_back(std::make_pair(9183, 2));
        m_unk_0.push_back(std::make_pair(9140, 5));
        m_unk_0.push_back(std::make_pair(9110, 5));
        m_unk_0.push_back(std::make_pair(9144, 6));
        m_unk_0.push_back(std::make_pair(9071, 2));
        m_unk_0.push_back(std::make_pair(9109, 2));
        m_unk_0.push_back(std::make_pair(9184, 2));
        m_unk_0.push_back(std::make_pair(9135, 2));
        m_unk_0.push_back(std::make_pair(9175, 2));
        m_unk_0.push_back(std::make_pair(9175, 2));
        m_unk_0.push_back(std::make_pair(9141, 4));
        m_unk_0.push_back(std::make_pair(9174, 2));
        m_unk_0.push_back(std::make_pair(9177, 2));
        m_unk_0.push_back(std::make_pair(9176, 2));
        m_unk_0.push_back(std::make_pair(9142, 16));
        m_unk_0.push_back(std::make_pair(9178, 4));
        m_unk_0.push_back(std::make_pair(9179, 4));
        m_unk_0.push_back(std::make_pair(9143, 1));
        m_unk_0.push_back(std::make_pair(9119, 1));
        m_unk_0.push_back(std::make_pair(9180, 4));
        break;
    case 12:
        m_unk_0.push_back(std::make_pair(9136, 8));
        break;
    default:
        printf("assert %s failed(%d) %s\n", "false", 0x170, "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/DroppableItemsManager.cpp");
        break;
    }

    for (unsigned int i = 0; i != m_unk_0.size(); ++i)
        m_unk_C += m_unk_0[i].second;
}

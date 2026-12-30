#include "game/FlashJoinGameTable.h"
#include "functions.h"
#include "globals.h"
#include "glitch/core/position2d.h"

void FlashJoinGameTable::SetPos(int value, int value2)
{
}

void FlashJoinGameTable::SetBounds(int value, int value2, int value3, int value4, bool enabled)
{
}

int FlashJoinGameTable::GetActiveRow()
{
    return m_activeRow;
}

void FlashJoinGameTable::Move(int value, int value2)
{
}

void FlashJoinGameTable::Update()
{
}

FlashJoinGameTable::~FlashJoinGameTable()
{
}

void FlashJoinGameTable::SetTableTouched(int value, int value2)
{
    m_unk_4C = value;
    m_unk_50 = value2;
    m_unk_54 = 1;
    DetectSelection();
    m_unk_54 = 0;
    m_unk_4C = -1;
    m_unk_50 = -1;
}

glitch::core::position2d<int> FlashJoinGameTable::GetPos() const
{
    int number = m_unk_24.m_unk_4;
    int number2 = m_unk_24.m_unk_C;
    return glitch::core::position2d<int>((m_unk_24.m_unk_0 + m_unk_24.m_unk_8) / 2, (number + number2) / 2);
}

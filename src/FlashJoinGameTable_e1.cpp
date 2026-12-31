#include "game/FlashJoinGameTable.h"
#include "game/FlashManager.h"
#include "functions.h"
#include "globals.h"
#include "glitch/core/position2d.h"

FlashJoinGameTable::FlashJoinGameTable(const char *tableName, const char *boundsName, int colCount, int rowCount)
    : FlashRankTable(tableName, colCount, rowCount, false),
      m_unk_24(),
      m_unk_34(),
      m_unk_48(0),
      m_unk_4C(0),
      m_unk_50(0),
      m_unk_54(false)
{
    m_unk_44 = -1;
    m_activeRow = -1;
    InitTable(tableName);
    FlashManager::GetInstance()->GetBounds(m_unk_24, boundsName);
    m_unk_C = 0xe;
}

void FlashJoinGameTable::ResetTable()
{
    if (m_unk_48 > 0)
    {
        for (int row = 0; row < m_unk_48; ++row)
        {
            for (unsigned int col = 0; col < m_unk_14[row].size(); ++col)
                FlashManager::GetInstance()->SetVisible(m_unk_14[row][col].c_str(), false, false);
        }
        if (m_activeRow > -1)
            FlashManager::GetInstance()->SetVisible(m_unk_34[m_activeRow].first.c_str(), false, false);
    }
    m_unk_44 = -1;
    m_activeRow = -1;
    m_unk_48 = 0;
}

void FlashJoinGameTable::DetectSelection()
{
    if (m_unk_48 != 0 && static_cast<unsigned int>(m_unk_48 - 1) < m_unk_14.size())
    {
        if (m_unk_4C == -1)
            return;
        const int touchY = m_unk_50;
        if (touchY == 1)
            return;
        for (int i = 0; i < m_unk_48; ++i)
        {
            const glitch::core::recti &rect = m_unk_34[i].second;
            if (m_unk_4C >= rect.m_unk_0 && touchY >= rect.m_unk_4 &&
                m_unk_4C <= rect.m_unk_8 && touchY <= rect.m_unk_C)
            {
                if (m_activeRow != i)
                    SelectRow(i);
                return;
            }
        }
    }
}

void FlashJoinGameTable::SelectRow(int row)
{
    if (row > m_unk_48 - 1)
        return;
    m_unk_44 = row;
    if (m_activeRow > -1)
        FlashManager::GetInstance()->SetVisible(m_unk_34[m_activeRow].first.c_str(), false, false);
    FlashManager::GetInstance()->SetVisible(m_unk_34[m_unk_44].first.c_str(), true, false);
    m_activeRow = m_unk_44;
}

bool FlashJoinGameTable::IsPointIn(int x, int y) const
{
    return m_unk_24.isPointInside(glitch::core::position2d<int>(x, y));
}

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

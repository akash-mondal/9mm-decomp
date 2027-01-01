#include "game/FlashJoinGameTable.h"
#include "game/FlashManager.h"
#include "functions.h"
#include "globals.h"
#include "glitch/core/position2d.h"
#include "game/Application.h"
#include "gameswf/edit_text_character.h"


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
            if (m_unk_4C >= rect.UpperLeftCorner.X && touchY >= rect.UpperLeftCorner.Y &&
                m_unk_4C <= rect.LowerRightCorner.X && touchY <= rect.LowerRightCorner.Y)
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
    int number = m_unk_24.UpperLeftCorner.Y;
    int number2 = m_unk_24.LowerRightCorner.Y;
    return glitch::core::position2d<int>((m_unk_24.UpperLeftCorner.X + m_unk_24.LowerRightCorner.X) / 2, (number + number2) / 2);
}


void FlashJoinGameTable::AddTableVisibleRow(std::string first, std::string second, int leftValue, int rightValue, std::string fourth)
{
    if (m_unk_48 > 5)
        return;

    ++m_unk_48;
    FlashManager *manager = FlashManager::GetInstance();
    const bool narrowLayout = Application::GetInstance()->m_unk_88 == 9;

    manager->SetText(m_unk_14[m_unk_48 - 1][0].c_str(), first.c_str(), false, narrowLayout);
    manager->SetText(m_unk_14[m_unk_48 - 1][1].c_str(), second.c_str(), false, narrowLayout);

    manager->SetText(m_unk_14[m_unk_48 - 1][2].c_str(), (IntToString(leftValue) + "/" + IntToString(rightValue)).c_str(), false, narrowLayout);
    manager->SetText(m_unk_14[m_unk_48 - 1][3].c_str(), fourth.c_str(), false, narrowLayout);

    gameswf::edit_text_character *text = FlashManager::GetInstance()->FindEditTextChar(m_unk_14[m_unk_48 - 1][0].c_str());
    if (text != NULL && text->m_unk_194 * 1.5f < text->m_rect.m_unk_C - text->m_rect.m_unk_8)
    {
        const int layout = Application::GetInstance()->m_unk_88;
        if (layout == 6 || layout == 5)
        {
            if (first.size() > 7)
            {
                first.erase(7, first.size() - 1);
                first.append("...");
            }
        }
        else if (layout == 7)
        {
            if (first.size() > 9)
            {
                first.erase(9, first.size() - 1);
                first.append("...");
            }
        }
        else
        {
            if (first.size() > 10)
            {
                first.erase(10, first.size() - 1);
                first.append("...");
            }
        }

        manager->SetText(m_unk_14[m_unk_48 - 1][0].c_str(), first.c_str(), false, narrowLayout);
    }

    for (size_t i = 0; i < m_unk_14[m_unk_48 - 1].size(); ++i)
        manager->SetVisible(m_unk_14[m_unk_48 - 1][i].c_str(), true, false);
}

// FlashJoinGameTable_h1.cpp


void FlashJoinGameTable::InitTable(std::string name)
{
    FlashManager *flash = FlashManager::GetInstance();

    for (int row = 0; row < m_unk_14.size(); row++)
        m_unk_14[row].resize(4);

    for (int row = 0; row < m_unk_14.size(); ++row)
    {
        for (int column = 0; column < m_unk_14[row].size(); ++column)
        {
            const std::string rowName = IntToString(row + 1);
            const std::string columnName = IntToString(column + 1);
            m_unk_14[row][column] = "txt_" + name + "_r" + rowName + "f" + columnName;
        }

        FlashManager *flash = FlashManager::GetInstance();
        std::pair<std::string, glitch::core::recti> selection;
        selection.first = "mc_" + m_unk_10 + "_selection" + IntToString(row + 1);
        flash->GetBounds(selection.second, selection.first.c_str());
        flash->SetVisible(selection.first.c_str(), false, false);
        m_unk_34.push_back(selection);
    }
}

// FlashJoinGameTable_h1.cpp
#include "game/FlashJoinGameTable.h"
#include "game/FlashManager.h"

void FlashJoinGameTable::InitTable(std::string name)
{
    for (unsigned int row = 0; row < m_unk_14.size(); row++)
        m_unk_14[row].resize(4);

    FlashManager *flash = FlashManager::GetInstance();

    for (int row = 0; row < m_unk_14.size(); ++row)
    {
        for (int column = 0; column < m_unk_14[row].size(); ++column)
        {
            const std::string rowName = IntToString(row + 1);
            const std::string columnName = IntToString(column + 1);
            m_unk_14[row][column] = "txt_" + name + "f" + rowName + "mc_" + columnName;
        }

        std::pair<std::string, glitch::core::recti> selection;
        selection.first = "mc_" + m_unk_10 + "_selection" + IntToString(row + 1);
        flash->GetBounds(selection.second, selection.first.c_str());
        flash->SetVisible(selection.first.c_str(), false, false);
        m_unk_34.push_back(selection);
    }
}

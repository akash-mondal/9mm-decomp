// FlashJoinGameTable_h1.cpp
#include "game/FlashJoinGameTable.h"
#include "game/FlashManager.h"

void FlashJoinGameTable::InitTable(std::string name)
{
    for (int row = 0; row < static_cast<int>(m_unk_14.size()); row++)
        m_unk_14[row].resize(4);

    FlashManager *flash = FlashManager::GetInstance();

    for (int row = 0; row < static_cast<int>(m_unk_14.size()); row++)
    {
        const std::string rowName = IntToString(row + 1);
        std::vector<std::string> &cells = m_unk_14[row];

        for (unsigned int column = 0; column < cells.size(); column++)
        {
            const std::string columnName = IntToString(column + 1);
            cells[column] = "txt_" + name + "f" + rowName + "mc_" + columnName;
        }

        std::pair<std::string, glitch::core::recti> selection;
        selection.first = "mc_" + m_unk_10 + "_selection" + IntToString(row + 1);
        flash->GetBounds(selection.second, selection.first.c_str());
        flash->SetVisible(selection.first.c_str(), false, false);
        m_unk_34.push_back(selection);
    }
}

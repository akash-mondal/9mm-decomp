#include "game/FlashJoinGameTable.h"
#include "game/Application.h"
#include "game/FlashManager.h"
#include "gameswf/edit_text_character.h"

void FlashJoinGameTable::AddTableVisibleRow(std::string first, std::string second, int leftValue, int rightValue, std::string fourth)
{
    if (m_unk_48 > 5)
        return;

    ++m_unk_48;
    FlashManager *manager = FlashManager::GetInstance();
    const bool narrowLayout = Application::GetInstance()->m_unk_88 == 9;

    manager->SetText(m_unk_14[m_unk_48 - 1][0].c_str(), first.c_str(), false, narrowLayout);
    manager->SetText(m_unk_14[m_unk_48 - 1][1].c_str(), second.c_str(), false, narrowLayout);

    std::string rightText = IntToString(rightValue);
    std::string leftText = IntToString(leftValue);
    std::string rangeText = leftText + "/" + rightText;
    manager->SetText(m_unk_14[m_unk_48 - 1][2].c_str(), rangeText.c_str(), false, narrowLayout);
    manager->SetText(m_unk_14[m_unk_48 - 1][3].c_str(), fourth.c_str(), false, narrowLayout);

    gameswf::edit_text_character *text = FlashManager::GetInstance()->FindEditTextChar(m_unk_14[m_unk_48 - 1][0].c_str());
    if (text != NULL && text->m_unk_194 * 1.5f < text->m_rect.m_unk_C - text->m_rect.m_unk_8)
    {
        const int layout = Application::GetInstance()->m_unk_88;
        size_t keepLength;
        if (layout == 5 || layout == 6)
            keepLength = 7;
        else if (layout == 7)
            keepLength = 9;
        else
            keepLength = 10;

        if (first.size() > keepLength)
        {
            first.erase(keepLength, first.size() - 1);
            first.append("...");
        }

        manager->SetText(m_unk_14[m_unk_48 - 1][0].c_str(), first.c_str(), false, narrowLayout);
    }

    for (size_t i = 0; i < m_unk_14[m_unk_48 - 1].size(); ++i)
        manager->SetVisible(m_unk_14[m_unk_48 - 1][i].c_str(), true, false);
}

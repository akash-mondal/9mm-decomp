#include "game/FlashRankTable.h"
#include "game/Application.h"
#include "game/FlashManager.h"
#include "gameswf/edit_text_character.h"


void FlashRankTable::InitTable(std::string text)
{
    for (int row = 0; row < m_unk_14.size(); ++row)
        m_unk_14[row].resize(8);

    for (int row = 0; row < m_unk_14.size(); ++row) {
        for (int col = 0; col < m_unk_14[row].size(); ++col) {
            std::string rowStr = IntToString(row + 1);
            std::string colStr = IntToString(col + 1);
            m_unk_14[row][col] = "txt_" + text + "_r" + rowStr + "f" + colStr;
        }
    }
}

void FlashRankTable::FillInTableNameField(int row, int col, std::string text, int numCols, float scale)
{
    if (row < static_cast<int>(m_unk_14.size()) && col < numCols) {
        FlashManager *manager;
        manager = FlashManager::GetInstance();
        if (scale < 0.0f) {
            manager->SetTextWithCorrection(
                m_unk_14[row][col].c_str(), text.c_str(), false, scale, m_scaleRatio);
        } else {
            manager->SetTextScaled(
                m_unk_14[row][col].c_str(), text.c_str(), false, m_scaleRatio);
        }

        gameswf::edit_text_character *editText =
            FlashManager::GetInstance()->FindEditTextChar(m_unk_14[row][col].c_str());
        if (editText != NULL) {
            float scaledHeight = editText->m_unk_194;
            scaledHeight *= 1.5f;
            if (scaledHeight
                   < editText->m_rect.m_unk_C - editText->m_rect.m_unk_8) {
            int mode = Application::GetInstance()->m_unk_88;
            switch (mode) {
            case 5:
                if (text.size() > 9) {
                    text.erase(9, text.size() - 1);
                    text.append("...");
                }
                break;
            case 6:
                if (text.size() > 8) {
                    text.erase(9, text.size() - 1);
                    text.append("...");
                }
                break;
            case 7:
                if (text.size() > 8) {
                    text.erase(8, text.size() - 1);
                    text.append("...");
                }
                break;
            default:
                if (text.size() > 10) {
                    text.erase(10, text.size() - 1);
                    text.append("...");
                }
                break;
            }

            if (scale < 0.0f) {
                manager->SetTextWithCorrection(
                    m_unk_14[row][col].c_str(), text.c_str(), false, scale, m_scaleRatio);
            } else {
                manager->SetTextScaled(
                    m_unk_14[row][col].c_str(), text.c_str(), false, m_scaleRatio);
            }
            }
        }

        manager->SetVisible(m_unk_14[row][col].c_str(), true, false);
    }
}

#include "game/FlashRankTable.h"
#include "functions.h"
#include "globals.h"
#include "game/FlashManager.h"
#include "glitch/core/position2d.h"
#include "glitch/core/rect.h"
#include <cstdio>
#include "game/Application.h"
#include "gameswf/edit_text_character.h"


FlashRankTable::FlashRankTable(const char *name, int unk8, int rowCount, bool init)
    : m_unk_10(),
      m_unk_14(),
      m_scaleRatio(1.0f)
{
    m_unk_10 = name;
    m_unk_8 = unk8;
    m_unk_14.resize(rowCount);
    if (init) {
        InitTable(name);
    }
    m_unk_C = 0xd;
}

void FlashRankTable::SetVisible(bool visible)
{
    FlashManager *manager = FlashManager::GetInstance();
    for (int row = 0; m_unk_14.size() > row; ++row) {
        for (int col = 0; m_unk_14[row].size() > col; ++col) {
            manager->SetVisible(m_unk_14[row][col].c_str(), visible, false);
        }
    }
}

void FlashRankTable::FillInTableField(int row, int col, std::string text, int numCols, float scale)
{
    if (static_cast<int>(m_unk_14.size()) > row && col < numCols) {
        FlashManager *manager = FlashManager::GetInstance();
        if (scale < 0.0f) {
            manager->SetTextWithCorrection(
                m_unk_14[row][col].c_str(), text.c_str(), false, scale, m_scaleRatio);
        } else {
            manager->SetTextScaled(
                m_unk_14[row][col].c_str(), text.c_str(), false, m_scaleRatio);
        }
        manager->SetVisible(m_unk_14[row][col].c_str(), true, false);
    }
}

std::string FlashRankTable::XPIntToString(int value)
{
    char text[50];
    if (value > 999999) {
        value = 999999;
    }
    sprintf(text, "%d", value);
    return std::string(text);
}

std::string FlashRankTable::IntToString(int value)
{
    char text[50];
    sprintf(text, "%d", value);
    return std::string(text);
}

void FlashRankTable::SetScaleRatio(float ratio)
{
    if (ratio < 1.0f) {
        m_scaleRatio = ratio;
    }
}

bool FlashRankTable::IsPointIn(int value, int value2) const
{
    return 1;
}

void FlashRankTable::Update()
{
}

void FlashRankTable::SetBounds(int value, int value2, int value3, int value4, bool enabled)
{
}

void FlashRankTable::SetPos(int value, int value2)
{
}

void FlashRankTable::Move(int value, int value2)
{
}

FlashRankTable::~FlashRankTable()
{
}

void FlashRankTable::ClearTable(int value, int value2)
{
    int i;
    int i2;
    FlashManager *flashManager = FlashManager::GetInstance();
    for (i = 0; i < value; i = i + 1) {
        for (i2 = 0; i2 < value2; i2 = i2 + 1) {
            flashManager->SetVisible(const_cast<char *>(m_unk_14[i][i2].c_str()), 0, 0);
        }
    }
}

glitch::core::position2d<int> FlashRankTable::GetPos() const
{
    glitch::core::rect<int> a_rect;
    a_rect.UpperLeftCorner.X = 0;
    a_rect.UpperLeftCorner.Y = 0;
    a_rect.LowerRightCorner.X = 0;
    a_rect.LowerRightCorner.Y = 0;
    char *text = const_cast<char *>(m_unk_10.c_str());
    FlashManager::GetInstance()->GetBounds(a_rect, text);
    return glitch::core::position2d<int>((a_rect.UpperLeftCorner.X + a_rect.LowerRightCorner.X) / 2, (a_rect.UpperLeftCorner.Y + a_rect.LowerRightCorner.Y) / 2);
}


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

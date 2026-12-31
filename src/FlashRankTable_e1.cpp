#include "game/FlashRankTable.h"
#include "functions.h"
#include "globals.h"
#include "game/FlashManager.h"
#include "glitch/core/position2d.h"
#include "glitch/core/rect.h"
#include <cstdio>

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
    for (unsigned int row = 0; m_unk_14.size() > row; ++row) {
        for (unsigned int col = 0; m_unk_14[row].size() > col; ++col) {
            manager->SetVisible(m_unk_14[row][col].c_str(), visible, false);
        }
    }
}

void FlashRankTable::FillInTableField(int row, int col, std::string text, int numCols, float scale)
{
    if (static_cast<int>(m_unk_14.size()) <= row || col >= numCols) {
        return;
    }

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
    a_rect.m_unk_0 = 0;
    a_rect.m_unk_4 = 0;
    a_rect.m_unk_8 = 0;
    a_rect.m_unk_C = 0;
    char *text = const_cast<char *>(m_unk_10.c_str());
    FlashManager::GetInstance()->GetBounds(a_rect, text);
    return glitch::core::position2d<int>((a_rect.m_unk_0 + a_rect.m_unk_8) / 2, (a_rect.m_unk_4 + a_rect.m_unk_C) / 2);
}

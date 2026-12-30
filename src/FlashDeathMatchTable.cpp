#include "game/FlashDeathMatchTable.h"
#include "game/Application.h"
#include "game/FlashManager.h"

FlashDeathMatchTable::FlashDeathMatchTable(const char *name, int a, int b, bool c)
    : FlashRankTable(name, a, b, c)
{
}

FlashDeathMatchTable::~FlashDeathMatchTable()
{
}

void FlashDeathMatchTable::SetMode(int mode)
{
    m_mode = mode;
    std::string tableName = mode == 1 ? m_unk_10 : "t" + m_unk_10;
    InitTable(tableName);
    m_unk_C4 = 1;
}

void FlashDeathMatchTable::Update()
{
    if (!m_unk_48)
        return;

    m_unk_4C += Application::GetInstance()->m_unk_74;
    if (m_unk_4C > 199) {
        FlashManager::GetInstance()->SetVisible(m_unk_50.c_str(), false, false);
        m_unk_48 = false;
        m_unk_4C = 0;
        m_unk_C8 = true;
        m_unk_70 = -1;
    }
}

std::string FlashDeathMatchTable::GetAddFriendName()
{
    if (m_unk_54.compare("") != 0)
        return m_unk_54;
    return "Error";
}

void FlashDeathMatchTable::FillTableField(int row, int col, std::string text, float scale)
{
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

bool FlashDeathMatchTable::IsPointIn(int x, int y) const
{
    if (x < m_unk_38.m_unk_0)
        return false;
    if (y < m_unk_38.m_unk_4)
        return false;
    if (x > m_unk_38.m_unk_8)
        return false;
    return y <= m_unk_38.m_unk_C;
}

int FlashDeathMatchTable::GetMode()
{
    return m_mode;
}

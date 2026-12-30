#include "game/FlashRankTable.h"
#include "functions.h"
#include "globals.h"
#include "game/FlashManager.h"
#include "glitch/core/position2d.h"
#include "glitch/core/rect.h"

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

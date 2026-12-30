#include "game/FlashRankTable.h"
#include "functions.h"
#include "globals.h"
#include "game/FlashManager.h"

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

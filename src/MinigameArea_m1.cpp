#include "game/MinigameArea.h"
#include "game/CGameProgress.h"
#include "game/FlashManager.h"

static inline CGameProgress* GetGameProgress()
{
    if (!CGameProgress::Singleton[0]) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 27, "../../src/GameProgress.h");
    }
    return CGameProgress::Singleton[0];
}

void MinigameArea::ShowLine(std::string direction, int index)
{
    HideAll();

    if (direction == "right") {
        const char* name = m_unk_2C[index].c_str();
        int posX;
        int posY;
        FlashManager::GetInstance()->GetPosition(name, posX, posY);
        static int originalY = posY;
        int textY = GetCurrentDialogueTextY();
        if ((textY < originalY && GetGameProgress()->m_unk_0 == 7) || GetGameProgress()->m_unk_0 == 3) {
            FlashManager::GetInstance()->SetPosition(m_unk_2C[index].c_str(), posX, textY);
        } else {
            FlashManager::GetInstance()->SetPosition(m_unk_2C[index].c_str(), posX, originalY);
        }
        FlashManager::GetInstance()->SetVisible(m_unk_2C[index].c_str(), true, false);
        FlashManager::GetInstance()->GotoFrame(m_unk_2C[index].c_str(), 0, true);
    } else if (direction == "up") {
        FlashManager::GetInstance()->SetVisible(m_unk_38[index].c_str(), true, false);
        FlashManager::GetInstance()->GotoFrame(m_unk_38[index].c_str(), 0, true);
    }

    if (direction == "left") {
        const char* name = m_unk_44[index].c_str();
        int posX;
        int posY;
        FlashManager::GetInstance()->GetPosition(name, posX, posY);
        static int originalY = posY;
        int textY = GetCurrentDialogueTextY();
        if (textY < originalY && GetGameProgress()->m_unk_0 == 7) {
            FlashManager::GetInstance()->SetPosition(m_unk_44[index].c_str(), posX, textY);
        } else {
            FlashManager::GetInstance()->SetPosition(m_unk_44[index].c_str(), posX, originalY);
        }
        FlashManager::GetInstance()->SetVisible(m_unk_44[index].c_str(), true, false);
        FlashManager::GetInstance()->GotoFrame(m_unk_44[index].c_str(), 0, true);
    } else if (direction == "down") {
        FlashManager::GetInstance()->SetVisible(m_unk_50[index].c_str(), true, false);
        FlashManager::GetInstance()->GotoFrame(m_unk_50[index].c_str(), 0, true);
    }
}

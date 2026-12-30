#include "game/MinigameArea.h"
#include "game/Application.h"
#include "game/FlashManager.h"
#include "glitch/core/position2d.h"
#include "glitch/core/rect.h"
#include "functions.h"
#include "globals.h"
#include "game/CGameProgress.h"

extern int *g_005146a8;
extern int *g_005146c8;
static inline CGameProgress* GetGameProgress()
{
    if (!CGameProgress::Singleton[0]) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 27, "../../src/GameProgress.h");
    }
    return CGameProgress::Singleton[0];
}

void MinigameArea::SetPos(int, int)
{
}

MinigameArea::MinigameArea()
{
}

MinigameArea::~MinigameArea()
{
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

void MinigameArea::ShowCircle(int index)
{
    HideAll();
    FlashManager::GetInstance()->SetVisible(
        m_unk_5C[index].c_str(), true, false);
    FlashManager::GetInstance()->GotoFrame(
        m_unk_5C[index].c_str(), 0, true);
}

void MinigameArea::ShowCraneButtons(std::string first, std::string second)
{
    HideAll();
    for (std::map<std::string, std::string>::iterator it = m_unk_74.begin();
         it != m_unk_74.end(); ++it) {
        FlashManager::GetInstance()->SetVisible(
            it->second.c_str(), true, false);
        const char *frame = it->first == first || it->first == second
            ? "pressed"
            : "disabled";
        FlashManager::GetInstance()->GotoFrame(
            it->second.c_str(), frame, false);
    }
}

void MinigameArea::ShowBadgeButton(int index, int x, int y)
{
    HideAll();
    FlashManager::GetInstance()->SetVisible(
        m_unk_68[index].c_str(), true, false);
    FlashManager::GetInstance()->GotoFrame(
        m_unk_68[index].c_str(), 0, true);
    FlashManager::GetInstance()->SetPosition(
        m_unk_68[index].c_str(), x, y);
}

void MinigameArea::UpdateBadgeButton(int value, int value2)
{
    std::basic_string<char> *basic_string2 = &*m_unk_68.begin();
    if ((reinterpret_cast<int>(&*m_unk_68.end()) - reinterpret_cast<int>(basic_string2)) >> 2) {
        char *text = const_cast<char *>(basic_string2->c_str());
        FlashManager::GetInstance()->GotoFrame(text, value * 0x14 / value2, 0);
    }
}

glitch::core::recti MinigameArea::GetBadgeButtonRect()
{
    glitch::core::recti rect(0, 0, 0, 0);
    const char *name = m_unk_68[0].c_str();
    FlashManager::GetInstance()->GetBounds(rect, name);
    return rect;
}

int MinigameArea::GetCurrentDialogueTextY()
{
    const int gameState = Application::GetInstance()->m_unk_88;
    char dialogueName[32];
    if (static_cast<unsigned int>(gameState - 5) <= 2) {
        dialogueName[0] = 't';
        dialogueName[1] = 'x';
        dialogueName[2] = 't';
        dialogueName[3] = '_';
        dialogueName[4] = 'd';
        dialogueName[5] = 'i';
        dialogueName[6] = 'a';
        dialogueName[7] = 'l';
        dialogueName[8] = 'o';
        dialogueName[9] = 'g';
        dialogueName[10] = 'u';
        dialogueName[11] = 'e';
        dialogueName[12] = '_';
        dialogueName[13] = 'a';
        dialogueName[14] = 'n';
        dialogueName[15] = 'i';
        dialogueName[16] = 's';
        dialogueName[17] = 'a';
        dialogueName[18] = '\0';
    } else {
        dialogueName[0] = 't';
        dialogueName[1] = 'x';
        dialogueName[2] = 't';
        dialogueName[3] = '_';
        dialogueName[4] = 'd';
        dialogueName[5] = 'i';
        dialogueName[6] = 'a';
        dialogueName[7] = 'l';
        dialogueName[8] = 'o';
        dialogueName[9] = 'g';
        dialogueName[10] = 'u';
        dialogueName[11] = 'e';
        dialogueName[12] = '\0';
    }

    glitch::core::recti rect(0, 0, 0, 0);
    FlashManager::GetInstance()->GetBounds(rect, dialogueName);

    static int LINE_OFFSET = (*g_005146a8 * 25) / 320;
    return rect.m_unk_4 - LINE_OFFSET;
}

void MinigameArea::HideAll()
{
    for (std::size_t i = 0; i < m_unk_20.size(); ++i) {
        FlashManager::GetInstance()->SetVisible(m_unk_20[i].c_str(), false, false);
    }
}

bool MinigameArea::IsPointIn(int x, int y) const
{
    return x >= m_unk_10 && y >= m_unk_14 &&
        x <= m_unk_18 && y <= m_unk_1C;
}

void MinigameArea::Move(int, int)
{
}

void MinigameArea::Update()
{
}

glitch::core::position2d<int> MinigameArea::GetPos() const
{
    int number = g_ScreenH;
    return glitch::core::position2d<int>(g_ScreenW / 2, number / 2);
}

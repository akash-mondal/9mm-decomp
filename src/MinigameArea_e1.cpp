#include "game/MinigameArea.h"
#include "game/Application.h"
#include "game/FlashManager.h"
#include "glitch/core/position2d.h"
#include "glitch/core/rect.h"
#include "functions.h"
#include "globals.h"

extern int *g_005146a8;
extern int *g_005146c8;

void MinigameArea::Update()
{
}

void MinigameArea::Move(int, int)
{
}

bool MinigameArea::IsPointIn(int x, int y) const
{
    return x >= m_unk_10 && y >= m_unk_14 &&
        x <= m_unk_18 && y <= m_unk_1C;
}

void MinigameArea::HideAll()
{
    for (std::size_t i = 0; i < m_unk_20.size(); ++i) {
        FlashManager::GetInstance()->SetVisible(m_unk_20[i].c_str(), false, false);
    }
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

glitch::core::recti MinigameArea::GetBadgeButtonRect()
{
    glitch::core::recti rect(0, 0, 0, 0);
    const char *name = m_unk_68[0].c_str();
    FlashManager::GetInstance()->GetBounds(rect, name);
    return rect;
}

glitch::core::position2d<int> MinigameArea::GetPos() const
{
    return glitch::core::position2d<int>(
        *g_005146c8 / 2, *g_005146a8 / 2);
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

void MinigameArea::ShowCircle(int index)
{
    HideAll();
    FlashManager::GetInstance()->SetVisible(
        m_unk_5C[index].c_str(), true, false);
    FlashManager::GetInstance()->GotoFrame(
        m_unk_5C[index].c_str(), 0, true);
}

MinigameArea::~MinigameArea()
{
}

MinigameArea::MinigameArea()
{
}

void MinigameArea::UpdateBadgeButton(int value, int value2)
{
    std::basic_string<char> *basic_string2 = &*m_unk_68.begin();
    if ((reinterpret_cast<int>(&*m_unk_68.end()) - reinterpret_cast<int>(basic_string2)) >> 2) {
        char *text = const_cast<char *>(basic_string2->c_str());
        FlashManager::GetInstance()->GotoFrame(text, value * 0x14 / value2, 0);
    }
}

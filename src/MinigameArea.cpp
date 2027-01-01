#include "glitch/ps/PSConstants.h"

#include "game/MinigameArea.h"

#include "game/Application.h"
#include "game/CGameProgress.h"
#include "game/FlashManager.h"
#include "glitch/core/position2d.h"
#include "glitch/core/rect.h"

#include <cstdio>
#include <cstring>
#include <map>
#include <string>
#include <vector>

extern int g_ScreenW;
extern int g_ScreenH;

enum
{
    LANGUAGE_5 = 5,
    LANGUAGE_7 = 7,

    OBJECT_MINIGAME_AREA = 3,
    ID_MINIGAME_AREA = 6,

    QTE_FRAME_COUNT = 20
};

void MinigameArea::SetPos(int, int)
{
}

MinigameArea::MinigameArea()
{
    m_unk_8 = ID_MINIGAME_AREA;
    m_unk_4 = E_STATE_0;
    static_cast<FlashEventableObject *>(this)->OnStateChange(E_STATE_N1);
    m_bounds.UpperLeftCorner.X = 0;
    m_bounds.UpperLeftCorner.Y = 0;
    m_bounds.LowerRightCorner.X = g_ScreenW;
    m_bounds.LowerRightCorner.Y = g_ScreenH;
    m_unk_C = OBJECT_MINIGAME_AREA;

    m_unk_2C.push_back("minigame_right1");
    m_unk_2C.push_back("minigame_right2");
    m_unk_2C.push_back("minigame_right3");
    m_unk_2C.push_back("success_right");

    m_unk_38.push_back("minigame_up1");
    m_unk_38.push_back("minigame_up2");
    m_unk_38.push_back("minigame_up3");
    m_unk_38.push_back("success_up");

    m_unk_44.push_back("minigame_left1");
    m_unk_44.push_back("minigame_left1");
    m_unk_44.push_back("minigame_left1");
    m_unk_44.push_back("success_left");

    m_unk_50.push_back("minigame_crouch");
    m_unk_50.push_back("minigame_crouch");
    m_unk_50.push_back("minigame_crouch");
    m_unk_50.push_back("success_crouch");

    m_unk_5C.push_back("valve_idle");
    m_unk_5C.push_back("valve_success");

    m_unk_68.push_back("qte_fill");
    m_unk_68.push_back("qte_success");

    m_unk_74["use"] = "btn_crane_hook";

    // the lists for left and down are counted with those for right and up; all have the same length
    for (unsigned int i = 0; i < m_unk_2C.size(); ++i)
        m_unk_20.push_back(m_unk_2C[i]);
    for (int i = 0; i < m_unk_38.size(); ++i)
        m_unk_20.push_back(m_unk_38[i]);
    for (int i = 0; i < m_unk_2C.size(); ++i)
        m_unk_20.push_back(m_unk_44[i]);
    for (int i = 0; i < m_unk_38.size(); ++i)
        m_unk_20.push_back(m_unk_50[i]);
    for (int i = 0; i < m_unk_5C.size(); ++i)
        m_unk_20.push_back(m_unk_5C[i]);
    for (int i = 0; i < m_unk_68.size(); ++i)
        m_unk_20.push_back(m_unk_68[i]);
    for (std::map<std::string, std::string>::iterator it = m_unk_74.begin(); m_unk_74.end() != it; ++it)
        m_unk_20.push_back(it->second);
}

MinigameArea::~MinigameArea()
{
}

void MinigameArea::ShowLine(std::string direction, int index)
{
    HideAll();

    if (direction == "right") {
        const char *name = m_unk_2C[index].c_str();
        int posX;
        int posY;
        FlashManager::GetInstance()->GetPosition(name, posX, posY);
        static int originalY = posY;
        int textY = GetCurrentDialogueTextY();
        if ((textY < originalY && CGameProgress::GetInstance()->m_unk_0 == 7) || CGameProgress::GetInstance()->m_unk_0 == 3) {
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
        const char *name = m_unk_44[index].c_str();
        int posX;
        int posY;
        FlashManager::GetInstance()->GetPosition(name, posX, posY);
        static int originalY = posY;
        int textY = GetCurrentDialogueTextY();
        if (textY < originalY && CGameProgress::GetInstance()->m_unk_0 == 7) {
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
    FlashManager::GetInstance()->SetVisible(m_unk_5C[index].c_str(), true, false);
    FlashManager::GetInstance()->GotoFrame(m_unk_5C[index].c_str(), 0, true);
}

void MinigameArea::ShowCraneButtons(std::string first, std::string second)
{
    HideAll();
    std::map<std::string, std::string>::iterator it;
    for (it = m_unk_74.begin(); m_unk_74.end() != it; ++it) {
        FlashManager::GetInstance()->SetVisible(it->second.c_str(), true, false);
        if (it->first == first || it->first == second)
            FlashManager::GetInstance()->GotoFrame(it->second.c_str(), "pressed", false);
        else
            FlashManager::GetInstance()->GotoFrame(it->second.c_str(), "disabled", false);
    }
}

void MinigameArea::ShowBadgeButton(int index, int x, int y)
{
    HideAll();
    FlashManager::GetInstance()->SetVisible(m_unk_68[index].c_str(), true, false);
    FlashManager::GetInstance()->GotoFrame(m_unk_68[index].c_str(), 0, true);
    FlashManager::GetInstance()->SetPosition(m_unk_68[index].c_str(), x, y);
}

void MinigameArea::UpdateBadgeButton(int value, int maximum)
{
    if (m_unk_68.size())
        FlashManager::GetInstance()->GotoFrame(m_unk_68[0].c_str(), value * QTE_FRAME_COUNT / maximum, false);
}

glitch::core::position2d<int> MinigameArea::GetPos() const
{
    return glitch::core::position2d<int>(g_ScreenW / 2, g_ScreenH / 2);
}

glitch::core::recti MinigameArea::GetBadgeButtonRect()
{
    glitch::core::recti bounds(0, 0, 0, 0);
    FlashManager::GetInstance()->GetBounds(bounds, m_unk_68[0].c_str());
    return bounds;
}

int MinigameArea::GetCurrentDialogueTextY()
{
    char textName[20];
    // these languages use a system font
    int language = Application::GetInstance()->m_unk_88;
    if (language >= LANGUAGE_5 && language <= LANGUAGE_7)
        strcpy(textName, "txt_dialogue_asian");
    else
        strcpy(textName, "txt_dialogue");

    glitch::core::recti bounds(0, 0, 0, 0);
    FlashManager::GetInstance()->GetBounds(bounds, textName);
    static int LINE_OFFSET = g_ScreenH * 25 / 320;
    return bounds.UpperLeftCorner.Y - LINE_OFFSET;
}

void MinigameArea::HideAll()
{
    for (int i = 0; i < m_unk_20.size(); ++i)
        FlashManager::GetInstance()->SetVisible(m_unk_20[i].c_str(), false, false);
}

bool MinigameArea::IsPointIn(int x, int y) const
{
    return m_bounds.isPointInside(glitch::core::position2d<int>(x, y));
}

void MinigameArea::Move(int, int)
{
}

void MinigameArea::Update()
{
}

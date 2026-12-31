#include "glitch/ps/PSConstants.h"
#include "game/QuickTapMinigame.h"
#include "game/QuickTapButton.h"
#include "game/EvGeneric.h"
#include "game/GlobalEventManager.h"
#include <stdio.h>

extern int g_ScreenW;
extern int g_ScreenH;

enum { EVENT_QUICK_TAP_FINISHED = 0x22 };

QuickTapMinigame *QuickTapMinigame::Singleton;

void QuickTapMinigame::StartGame(bool twoButtons, int gameDuration, int targetCount)
{
    m_unk_4->QuickTapButton::Reset();
    m_unk_C = !twoButtons;
    m_unk_10 = gameDuration;
    m_unk_14 = targetCount;

    m_unk_4->SetPos(50, g_ScreenH / 2);
    m_unk_8->SetPos(g_ScreenW - 50, g_ScreenH / 2);

    m_unk_4->m_unk_74 = 0;
    m_unk_4->m_unk_70 = targetCount;
    m_unk_4->SetState(0);

    if (!twoButtons)
        return;

    m_unk_8->QuickTapButton::Reset();
    m_unk_8->m_unk_74 = 0;
    m_unk_8->m_unk_70 = targetCount;
    m_unk_8->SetState(0);
}

void QuickTapMinigame::IncreaseButtonCountdown(int buttonIndex)
{
    QuickTapButton *button;
    if (buttonIndex == 1)
        button = m_unk_4;
    else if (buttonIndex == 2)
        button = m_unk_8;
    else
        return;

    button->SetTapCount(button->m_unk_74 + 1);
}

QuickTapMinigame::~QuickTapMinigame()
{
    if (!Singleton)
        printf("assert %s failed(%d) %s\n", "Singleton", 46,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Game/Gameplay/QuickTapMinigame.cpp");
    Singleton = 0;
}

void QuickTapMinigame::Update(int delta)
{
    if (m_unk_10 > 0) {
        m_unk_10 -= delta;
        if (m_unk_10 <= 0)
            StopGame();
    }
}

void QuickTapMinigame::StopGame()
{
    m_unk_4->SetState(4);
    m_unk_8->SetState(4);

    const bool ok = m_unk_4->m_unk_74 >= m_unk_14 && !m_unk_C && m_unk_8->m_unk_74 >= m_unk_14;
    if (ok)
        m_unk_18 = true;
    else
        m_unk_18 = false;

    GlobalEventManager::GetInstance()->raiseSync(EvGeneric(EVENT_QUICK_TAP_FINISHED));

    m_unk_10 = 0;
    m_unk_14 = 0;
    m_unk_C = false;
}

QuickTapMinigame::QuickTapMinigame(QuickTapButton *leftButton, QuickTapButton *rightButton)
    : m_unk_4(leftButton), m_unk_8(rightButton), m_unk_C(false), m_unk_10(0), m_unk_14(0), m_unk_18(true)
{
    if (Singleton != NULL)
        printf("assert %s failed(%d) %s\n", "0 == Singleton", 23,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Game/Gameplay/QuickTapMinigame.cpp");
    Singleton = this;

    m_unk_4->SetEnable(false);
    m_unk_8->SetEnable(false);
    m_unk_4->SetVisible(false);
    m_unk_8->SetVisible(false);
}

void QuickTapMinigame::Reset()
{
    m_unk_4->FlashEventableObject::SetEnable(false);
    m_unk_8->FlashEventableObject::SetEnable(false);
    m_unk_4->QuickTapButton::SetVisible(false);
    m_unk_8->QuickTapButton::SetVisible(false);
    m_unk_4->QuickTapButton::Reset();
    m_unk_8->QuickTapButton::Reset();
    m_unk_10 = 0;
    m_unk_14 = 0;
    m_unk_C = false;
}

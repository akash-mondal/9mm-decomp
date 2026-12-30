#include "game/QuickTapMinigame.h"
#include "game/QuickTapButton.h"
#include "game/EvGeneric.h"
#include "game/GlobalEventManager.h"
#include <stdio.h>

extern int *g_005146a8;
extern int *g_005146c8;
extern GlobalEventManager **g_005146e0;
extern void *g_00529010;

struct SetVisibleCall {
    void hide(bool visible, QuickTapButton *extra) __attribute__((always_inline))
    {
        typedef void (SetVisibleCall::*SetVisibleFunction)(bool, QuickTapButton *);
        SetVisibleFunction function =
            reinterpret_cast<SetVisibleFunction>(&QuickTapButton::SetVisible);
        [[clang::musttail]] return (this->*function)(visible, extra);
    }
};

QuickTapMinigame *QuickTapMinigame::Singleton;

QuickTapMinigame::QuickTapMinigame(
    QuickTapButton *leftButton, QuickTapButton *rightButton)
    : m_unk_4(leftButton)
    , m_unk_8(rightButton)
    , m_unk_C(false)
    , m_unk_10(0)
    , m_unk_14(0)
    , m_unk_18(true)
{
    *reinterpret_cast<void **>(this) = &g_00529010;

    if (Singleton != 0)
        printf("assert %s failed(%d) %s\n", "0 == Singleton", 23,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Game/Gameplay/QuickTapMinigame.cpp");
    Singleton = this;

    m_unk_4->FlashEventableObject::SetEnable(false);
    m_unk_8->FlashEventableObject::SetEnable(false);
    m_unk_4->QuickTapButton::SetVisible(false);
    reinterpret_cast<SetVisibleCall *>(m_unk_8)->hide(false, m_unk_8);
}

QuickTapMinigame::~QuickTapMinigame()
{
    *reinterpret_cast<void **>(this) = &g_00529010;

    if (!Singleton)
        printf("assert %s failed(%d) %s\n", "Singleton", 46,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Game/Gameplay/QuickTapMinigame.cpp");
    Singleton = 0;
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

void QuickTapMinigame::StopGame()
{
    m_unk_4->SetState(4);
    m_unk_8->SetState(4);

    if (m_unk_4->m_unk_74 >= m_unk_14 && !m_unk_C && m_unk_14 <= m_unk_8->m_unk_74)
        m_unk_18 = true;
    else
        m_unk_18 = false;

    EvGeneric event;
    event.m_unk_4 = 0x22;

    GlobalEventManager **manager = g_005146e0;
    if (!*manager)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b,
               "../../src/Gameplay/Core/EventsManager/EventManager.h");
    (*manager)->raiseSync(event);

    m_unk_10 = 0;
    m_unk_14 = 0;
    m_unk_C = false;
}

void QuickTapMinigame::Update(int delta)
{
    if (m_unk_10 > 0) {
        m_unk_10 -= delta;
        if (m_unk_10 <= 0)
            StopGame();
    }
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

void QuickTapMinigame::StartGame(bool twoButtons, int gameDuration, int targetCount)
{
    m_unk_4->QuickTapButton::Reset();
    m_unk_C = !twoButtons;
    m_unk_10 = gameDuration;
    m_unk_14 = targetCount;

    m_unk_4->SetPos(50, *g_005146a8 / 2);
    m_unk_8->SetPos(*g_005146c8 - 50, *g_005146a8 / 2);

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

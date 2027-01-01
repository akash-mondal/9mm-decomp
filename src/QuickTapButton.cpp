#include "game/QuickTapButton.h"
#include "game/QuickTapMinigame.h"
#include "game/VoxSoundManager.h"
#include "glitch/core/vector3d.h"
#include "functions.h"
#include "globals.h"
#include "glitch/core/position2d.h"

QuickTapButton::QuickTapButton(int type, int x, int y)
    : m_unk_60(0, 0, 0, 0)
{
    m_unk_10 = type == 0 ? "qte_pump1" : "qte_pump2";
    m_unk_38 = type == 0 ? "qte_success1" : "qte_success2";
    m_unk_8 = type == 0 ? 18 : 19;
    m_unk_78 = false;
    m_unk_4 = E_STATE_4;
    m_unk_C = 9;
    m_unk_10.GetBounds(m_unk_60);
    SetPos(x, y);
}

void QuickTapButton::SetVisible(bool visible)
{
    if (visible)
        SetState(E_STATE_0);
    else
        SetState(E_STATE_4);
}

void QuickTapButton::SetPos(int x, int y)
{
    int oldX = m_unk_60.UpperLeftCorner.X;
    int oldBottom = m_unk_60.LowerRightCorner.Y;
    int oldY = m_unk_60.UpperLeftCorner.Y;
    m_unk_60.UpperLeftCorner.X = x;
    m_unk_60.UpperLeftCorner.Y = y;
    m_unk_60.LowerRightCorner.X = (m_unk_60.LowerRightCorner.X - oldX) + x;
    m_unk_60.LowerRightCorner.Y = (oldBottom - oldY) + y;
    m_unk_10.SetPosition(x, y);
    m_unk_38.SetPosition(x, y);
}

void QuickTapButton::Update()
{
    if (m_unk_4 == E_STATE_5 && !m_unk_38.IsPlaying()) {
        SetState(E_STATE_4);
    }
}

void QuickTapButton::SetTapCount(int count)
{
    m_unk_74 = count;
    if (count >= m_unk_70) {
        glitch::core::vector3df pos = { 0.0f, 0.0f, 0.0f };
        if (!VoxSoundManager::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d,
                "../../src/Io/Audio/VoxSoundManager.h");
        }
        VoxSoundManager::Singleton->Play("sfx_dealer_int_good_answer", pos, 0, false);
        SetState(E_STATE_5);
    } else {
        SetState(E_STATE_0);
    }
}

void QuickTapButton::OnStateChange(FlashEventableObject::eState prevState)
{
    if (prevState == E_STATE_4) {
        if (!QuickTapMinigame::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 18, "../../src/Game/Gameplay/QuickTapMinigame.h");
        }
        if (QuickTapMinigame::Singleton->m_unk_10 <= 0) {
            m_unk_74 = 0;
        }
    }

    switch (m_unk_4) {
    case E_STATE_1:
    case E_STATE_4:
        m_unk_10.SetVisible(false);
        m_unk_38.SetVisible(false);
        break;
    case E_STATE_0:
        m_unk_10.SetVisible(true);
        m_unk_10.GotoFrame("activated", true);
        m_unk_38.SetVisible(false);
        break;
    case E_STATE_3:
        ++m_unk_74;
        if (read_again(m_unk_74) >= m_unk_70) {
            glitch::core::vector3df pos = { 0.0f, 0.0f, 0.0f };
            if (!VoxSoundManager::Singleton) {
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 61, "../../src/Io/Audio/VoxSoundManager.h");
            }
            VoxSoundManager::Singleton->Play("sfx_dealer_int_good_answer", pos, 0, false);
            SetState(E_STATE_5);
        } else {
            SetState(E_STATE_0);
        }
        break;
    case E_STATE_5:
        m_unk_10.SetVisible(false);
        m_unk_38.SetVisible(true);
        m_unk_38.GotoFrame("activated", true);
        break;
    default:
        break;
    }
}


bool QuickTapButton::IsPointIn(int value, int value2) const
{
    bool ok;
    int number = m_unk_60.LowerRightCorner.X;
    int number2 = m_unk_60.UpperLeftCorner.X;
    value += (number - number2) / 2;
    int number3 = m_unk_60.LowerRightCorner.Y;
    int number4 = m_unk_60.UpperLeftCorner.Y;
    if (number2 <= value && (value2 = (number3 - number4) / 2 + value2, number4 <= value2) && number >= value) {
        ok = number3 >= value2;
    } else {
        ok = 0;
    }
    return ok;
}

QuickTapButton::~QuickTapButton()
{
}

void QuickTapButton::Reset()
{
    m_unk_38.GotoFrame(1, 1);
}

glitch::core::position2d<int> QuickTapButton::GetPos() const
{
    int number;
    int number2;
    m_unk_10.GetPosition(*&number, number2);
    return glitch::core::position2d<int>(number, number2);
}

void QuickTapButton::Move(int value, int value2)
{
}

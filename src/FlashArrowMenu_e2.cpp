#include "game/FlashArrowMenu.h"
#include "game/FlashManager.h"
#include "game/FlashEventManager.h"
#include "game/Application.h"
#include "glitch/core/position2d.h"
#include "functions.h"
#include "globals.h"

static FlashEventManager *GetFlashEventManager()
{
    return FlashManager::GetInstance()->GetEvManager();
}

FlashArrowMenu::~FlashArrowMenu()
{
}

void FlashArrowMenu::EndSlide(bool a1)
{
    if (m_isSlideingNow)
    {
        int offset = 0;

        if (!m_unk_184)
        {
            if (!a1)
            {
                glitch::core::position2d<int> pos = GetPos();
                offset = m_unk_158 - pos.X;
            }
        }
        else
        {
            if (!a1)
            {
                glitch::core::position2d<int> pos = GetPos();
                offset = m_unk_15C - pos.Y;
            }
        }

        ProcessSlide(offset, a1);
        m_unk_174 = 0;
        m_unk_162 = true;
    }

    RefreshMenuButtons();
}

void FlashArrowMenu::ProcessSlide(int a1, bool a2)
{
    const int absOffset = a1 < 0 ? -a1 : a1;
    if (absOffset > 9)
    {
        if (a1 > 0)
        {
            m_unk_170 = 1;
            GoForward(DetermineActiveIndexAfterSlide());
            return;
        }
        if (a1 < 0)
        {
            m_unk_170 = -1;
            GoBackward(DetermineActiveIndexAfterSlide());
            return;
        }
        return;
    }

    SetContentPositions(m_currentMenuIndex, true, false);
}

void FlashArrowMenu::GoForward(int a1)
{
    if (m_unk_10.empty())
        return;

    if (a1 > -1)
    {
        if ((unsigned int)a1 >= m_unk_10.size())
        {
            RefreshMenuButtons();
            return;
        }
        m_unk_12C = a1;
    }
    else
    {
        if (m_unk_12C >= 0 && (unsigned int)m_unk_12C < m_unk_10.size() - 1)
        {
            m_unk_12C += 1;
        }
        else
        {
            if ((unsigned int)m_unk_12C == m_unk_10.size() - 1)
            {
                int bit = 1;
                if (static_cast<unsigned int>(m_unk_A4.m_unk_8) <= 0x11)
                    bit <<= m_unk_A4.m_unk_8;
                if (static_cast<unsigned int>(m_unk_A4.m_unk_8) <= 0x11 && (bit & 0x3a806))
                {
                    m_unk_A4.m_unk_4 = (FlashEventableObject::eState)4;
                }
                else if (m_unk_A4.m_unk_4 != 0)
                {
                    const int oldState = m_unk_A4.m_unk_4;
                    m_unk_A4.m_unk_4 = (FlashEventableObject::eState)0;
                    static_cast<FlashEventableObject *>(&m_unk_A4)->OnStateChange((FlashEventableObject::eState)oldState);
                }
                if (m_isSlideingNow)
                {
                    SetContentPositions(m_currentMenuIndex, true, false);
                }
            }
            else
            {
                RefreshMenuButtons();
            }
            return;
        }
    }

    InterpolateTo();
    UpdateMenu(false);
    RefreshMenuButtons();
}

void FlashArrowMenu::GoBackward(int a1)
{
    if (m_unk_10.empty())
        return;

    if (a1 > -1)
    {
        if ((unsigned int)a1 >= m_unk_10.size())
        {
            RefreshMenuButtons();
            return;
        }
        m_unk_12C = a1;
    }
    else if (m_unk_12C > 0)
    {
        if ((unsigned int)m_unk_12C >= m_unk_10.size())
        {
            RefreshMenuButtons();
            return;
        }
        m_unk_12C -= 1;
    }
    else
    {
        if (m_unk_12C == 0)
        {
            switch (m_unk_28.m_unk_8)
            {
            case 1:
            case 2:
            case 11:
            case 13:
            case 15:
            case 16:
            case 17:
                m_unk_28.m_unk_4 = FlashEventableObject::E_STATE_4;
                break;
            default:
            {
                FlashEventableObject::eState previousState = m_unk_28.m_unk_4;
                if (previousState != FlashEventableObject::E_STATE_0)
                {
                    m_unk_28.m_unk_4 = FlashEventableObject::E_STATE_0;
                    FlashEventableObject *o = &m_unk_28;
                    o->OnStateChange(previousState);
                }
            }
            }
            if (m_isSlideingNow)
            {
                SetContentPositions(m_currentMenuIndex, true, false);
            }
        }
        else
        {
            RefreshMenuButtons();
        }
        return;
    }

    InterpolateTo();
    UpdateMenu(false);
    RefreshMenuButtons();
}

void FlashArrowMenu::Update()
{
    if (m_unk_160 && m_unk_162) {
        int number = m_unk_174;
        number += Application::GetInstance()->m_unk_74;
        m_unk_174 = number;
        if (number >= 0xfa) {
            m_isSlideingNow = 0;
            m_unk_17C = -1;
            m_unk_180 = -1;
            m_unk_162 = 0;
            m_unk_174 = 0;
        }
    }
    if (m_unk_163) {
        int number2 = Application::GetInstance()->m_unk_74;
        m_unk_168 = number2;
        InterpolateToPos(static_cast<int>(static_cast<float>(m_unk_164) * (static_cast<float>(number2) / static_cast<float>(m_unk_16C))));
    }
}

void FlashArrowMenu::InterpolateToPos(int a1)
{
    if (m_unk_10.empty() || m_unk_1C.begin() == m_unk_1C.end())
        return;
    if (m_unk_10.size() != m_unk_1C.size())
        return;

    int pos;
    int target;

    if (!m_unk_184)
    {
        pos = m_unk_1C[m_unk_12C].X;
        target = m_unk_158;

        if (pos < target)
        {
            UpdateContentPositions(a1);
            target = m_unk_158;
        }
        else if (pos > target)
        {
            UpdateContentPositions(-a1);
            target = m_unk_158;
        }
    }
    else
    {
        pos = m_unk_1C[m_unk_12C].Y;
        target = m_unk_15C;

        if (pos < target)
        {
            UpdateContentPositions(a1);
            target = m_unk_15C;
        }
        else if (pos > target)
        {
            UpdateContentPositions(-a1);
            target = m_unk_15C;
        }
    }

    if (pos < target + 20 && pos > target - 20)
    {
        m_unk_163 = false;
        SetContentPositions(m_currentMenuIndex, true, false);
        m_unk_168 = 0;
    }
}

void FlashArrowMenu::SetWantedContent(int a1)
{
    m_unk_12C = a1;
    m_currentMenuIndex = a1;
    InitMenu(true, false, false);
}

bool FlashArrowMenu::InitMenu(bool a1, bool a2, bool a3)
{
    if (m_unk_10.begin() == m_unk_10.end())
        return false;

    if (m_currentMenuIndex < 0 || (unsigned int)m_currentMenuIndex >= m_unk_10.size() || a3)
    {
        m_unk_12C = 0;
        m_currentMenuIndex = 0;
    }

    FlashManager::GetInstance()->GetBounds(m_unk_138, m_unk_10[m_currentMenuIndex].c_str());

    if (a2)
    {
        m_unk_148 = m_unk_138;
        const int y = (m_unk_138.UpperLeftCorner.Y + m_unk_138.LowerRightCorner.Y) / 2;
        m_unk_158 = (m_unk_138.UpperLeftCorner.X + m_unk_138.LowerRightCorner.X) / 2;
        m_unk_15C = y;
    }

    m_unk_1C.clear();
    glitch::core::position2d<int> origin;
    m_unk_1C.resize(m_unk_10.size(), origin);

    SetContentPositions(m_currentMenuIndex, true, a1);
    UpdateMenu(true);
    return true;
}

glitch::core::position2d<int> FlashArrowMenu::GetPos() const
{
    if (m_unk_10.end() == m_unk_10.begin())
        return glitch::core::position2d<int>(-1, -1);

    glitch::core::recti bounds;
    FlashManager::GetInstance()->GetBounds(bounds, m_unk_10[m_currentMenuIndex].c_str());
    return glitch::core::position2d<int>((bounds.UpperLeftCorner.X + bounds.LowerRightCorner.X) / 2, (bounds.UpperLeftCorner.Y + bounds.LowerRightCorner.Y) / 2);
}

void FlashArrowMenu::AddMenuBtnsForEvents()
{
    if (!m_unk_160)
        GetFlashEventManager()->Remove(this);

    GetFlashEventManager()->Add(&m_unk_A4);
    GetFlashEventManager()->Add(&m_unk_28);

    if (!m_unk_160)
        GetFlashEventManager()->Add(this);
}

void FlashArrowMenu::UpdateMenu(bool a1)
{
    const bool show = a1;
    if (m_unk_10.empty())
        return;

    if (show)
    {
        m_unk_A4.m_unk_14.SetVisible(true);
        m_unk_28.m_unk_14.SetVisible(true);

        for (int i = 0; i < m_unk_10.size(); ++i)
        {
            FlashManager::GetInstance()->SetVisible(m_unk_10[i].c_str(), true, false);
        }
    }
    else if (m_unk_12C != m_currentMenuIndex)
    {
        RefreshMenuButtons();
        int newIndex = m_unk_12C;
        if (newIndex >= 0 && static_cast<unsigned int>(newIndex) < m_unk_10.size())
        {
            m_currentMenuIndex = newIndex;
        }
    }
}

void FlashArrowMenu::RefreshMenuButtons()
{
    FlashButton *nextButton = &m_unk_A4;
    FlashButton *prevButton = &m_unk_28;

    if (m_direction)
    {
        nextButton = &m_unk_28;
        prevButton = &m_unk_A4;
    }

    if (m_currentMenuIndex >= (int)m_unk_10.size() - (m_unk_18C + 1))
    {
        nextButton->SetEnable(false);
        nextButton->SetVisible(false);
    }
    else
    {
        nextButton->SetVisible(true);
        nextButton->SetEnable(true);
    }

    if (m_currentMenuIndex <= m_unk_188)
    {
        prevButton->SetEnable(false);
        prevButton->SetVisible(false);
        return;
    }

    prevButton->SetVisible(true);
    prevButton->SetEnable(true);
}

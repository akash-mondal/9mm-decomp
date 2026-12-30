#include "game/FlashArrowMenu.h"
#include "game/FlashManager.h"
#include "game/FlashEventManager.h"
#include "game/Application.h"
#include "glitch/core/position2d.h"

static __attribute__((noinline)) FlashEventManager *GetFlashEventManager()
{
    return FlashManager::GetInstance()->GetEvManager();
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

    if (m_currentMenuIndex >= (int)m_unk_10.size() - 1 - m_unk_18C)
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

void FlashArrowMenu::UpdateMenu(bool a1)
{
    if (m_unk_10.empty())
        return;

    if (a1)
    {
        m_unk_A4.m_unk_14.SetVisible(true);
        m_unk_28.m_unk_14.SetVisible(true);

        for (size_t i = 0; i < m_unk_10.size(); ++i)
        {
            FlashManager::GetInstance()->SetVisible(m_unk_10[i].c_str(), true, false);
        }
    }
    else if (m_unk_12C != m_currentMenuIndex)
    {
        RefreshMenuButtons();
        int newIndex = m_unk_12C;
        if (newIndex >= 0 && (unsigned int)newIndex < m_unk_10.size())
        {
            m_currentMenuIndex = newIndex;
        }
    }
}

void FlashArrowMenu::AddMenuBtnsForEvents()
{
    if (!m_unk_160)
    {
        GetFlashEventManager()->Remove(this);
    }

    GetFlashEventManager()->Add(&m_unk_A4);
    GetFlashEventManager()->Add(&m_unk_28);

    if (!m_unk_160)
    {
        GetFlashEventManager()->Add(this);
    }
}

glitch::core::position2d<int> FlashArrowMenu::GetPos() const
{
    glitch::core::position2d<int> pos;

    if (m_unk_10.empty())
    {
        pos.X = -1;
        pos.Y = -1;
        return pos;
    }

    glitch::core::recti bounds = {};
    FlashManager::GetInstance()->GetBounds(bounds, m_unk_10[m_currentMenuIndex].c_str());
    pos.X = (bounds.m_unk_0 + bounds.m_unk_8) / 2;
    pos.Y = (bounds.m_unk_4 + bounds.m_unk_C) / 2;
    return pos;
}

bool FlashArrowMenu::InitMenu(bool a1, bool a2, bool a3)
{
    if (m_unk_10.empty())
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
        m_unk_158 = (m_unk_138.m_unk_0 + m_unk_138.m_unk_8) / 2;
        m_unk_15C = (m_unk_138.m_unk_4 + m_unk_138.m_unk_C) / 2;
    }

    m_unk_1C.clear();
    glitch::core::position2d<int> origin = { 0, 0 };
    m_unk_1C.resize(m_unk_10.size(), origin);

    SetContentPositions(m_currentMenuIndex, true, a1);
    UpdateMenu(true);
    return true;
}

void FlashArrowMenu::SetWantedContent(int a1)
{
    m_unk_12C = a1;
    m_currentMenuIndex = a1;
    InitMenu(true, false, false);
}

void FlashArrowMenu::InterpolateToPos(int a1)
{
    if (m_unk_10.empty())
        return;
    if (m_unk_1C.empty())
        return;
    if (m_unk_10.size() != m_unk_1C.size())
        return;

    int pos;
    int target;

    if (m_unk_184)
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
    else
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

    if (pos < target + 20 && pos > target - 20)
    {
        m_unk_163 = false;
        SetContentPositions(m_currentMenuIndex, true, false);
        m_unk_168 = 0;
    }
}

void FlashArrowMenu::Update()
{
    if (m_unk_160 && m_unk_162)
    {
        m_unk_174 += Application::GetInstance()->m_unk_74;
        if (m_unk_174 >= 250)
        {
            m_isSlideingNow = false;
            m_unk_17C = -1;
            m_unk_180 = -1;
            m_unk_162 = false;
            m_unk_174 = 0;
        }
    }

    if (m_unk_163)
    {
        int elapsed = Application::GetInstance()->m_unk_74;
        m_unk_168 = elapsed;
        InterpolateToPos((int)((float)m_unk_164 * ((float)elapsed / (float)m_unk_16C)));
    }
}

void FlashArrowMenu::GoBackward(int a1)
{
    if (m_unk_10.empty())
        return;

    if (a1 >= 0)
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
        if (m_unk_12C <= 0)
        {
            if (m_unk_12C == 0)
            {
                m_unk_28.SetState(FlashEventableObject::E_STATE_0);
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

        if ((unsigned int)m_unk_12C >= m_unk_10.size())
        {
            RefreshMenuButtons();
            return;
        }

        m_unk_12C -= 1;
    }

    InterpolateTo();
    UpdateMenu(false);
    RefreshMenuButtons();
}

void FlashArrowMenu::GoForward(int a1)
{
    if (m_unk_10.empty())
        return;

    if (a1 >= 0)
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
        unsigned int count = m_unk_10.size();

        if (m_unk_12C < 0 || (unsigned int)m_unk_12C >= count - 1)
        {
            if ((unsigned int)m_unk_12C == count - 1)
            {
                m_unk_A4.SetState(FlashEventableObject::E_STATE_0);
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

        m_unk_12C += 1;
    }

    InterpolateTo();
    UpdateMenu(false);
    RefreshMenuButtons();
}

void FlashArrowMenu::ProcessSlide(int a1, bool a2)
{
    if (a1 >= -9 && a1 <= 9)
    {
        SetContentPositions(m_currentMenuIndex, true, false);
        return;
    }

    if (a1 > 0)
    {
        m_unk_170 = 1;
        GoForward(DetermineActiveIndexAfterSlide());
        return;
    }

    if (a1 == 0)
        return;

    m_unk_170 = -1;
    GoBackward(DetermineActiveIndexAfterSlide());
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
                const FlashEventableObject *menu = this;
                glitch::core::position2d<int> pos = menu->GetPos();
                offset = m_unk_158 - pos.X;
            }
        }
        else
        {
            if (!a1)
            {
                const FlashEventableObject *menu = this;
                glitch::core::position2d<int> pos = menu->GetPos();
                offset = m_unk_15C - pos.Y;
            }
        }

        ProcessSlide(offset, a1);
        m_unk_174 = 0;
        m_unk_162 = true;
    }

    RefreshMenuButtons();
}

FlashArrowMenu::~FlashArrowMenu()
{
}

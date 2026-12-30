#include "game/InteractableText.h"
#include "game/FlashManager.h"
#include "glitch/core/position2d.h"

void InteractableText::Move(int, int)
{
}

bool InteractableText::IsPointIn(int x, int y) const
{
    return x >= m_unk_10.m_unk_0 && y >= m_unk_10.m_unk_4 &&
           x <= m_unk_10.m_unk_8 && y <= m_unk_10.m_unk_C;
}

void InteractableText::Hide()
{
    m_unk_2C = false;

    FlashManager::GetInstance()->SetVisible(m_unk_20.c_str(), false, false);
    FlashManager::GetInstance()->SetVisible(m_unk_24.c_str(), false, false);
    FlashManager::GetInstance()->SetVisible(m_unk_28.c_str(), false, false);
    FlashManager::GetInstance()->SetVisible("txt_hint_title", false, false);
}

void InteractableText::Show()
{
    m_unk_2C = true;

    FlashManager::GetInstance()->GotoFrame(m_unk_20.c_str(), 1, true);
    FlashManager::GetInstance()->SetVisible(m_unk_20.c_str(), true, false);
    FlashManager::GetInstance()->SetVisible(m_unk_24.c_str(), true, false);
    FlashManager::GetInstance()->SetVisible(m_unk_28.c_str(), true, false);
    FlashManager::GetInstance()->SetVisible("txt_hint_title", true, false);
}

void InteractableText::Update()
{
    switch (m_unk_4) {
    case E_STATE_0:
        if (!m_unk_2C)
            Show();
        break;
    case E_STATE_1:
    case E_STATE_4:
        if (m_unk_2C)
            Hide();
        break;
    default:
        break;
    }
}

void InteractableText::GetPos(int &x, int &y) const
{
    FlashManager::GetInstance()->GetPosition(m_unk_20.c_str(), x, y);
}

glitch::core::position2d<int> InteractableText::GetPos() const
{
    glitch::core::position2d<int> pos;
    pos.X = 0;
    pos.Y = 0;
    GetPos(pos.X, pos.Y);
    return pos;
}

void InteractableText::SetPos(int x, int y)
{
    FlashManager::GetInstance()->SetPosition(m_unk_20.c_str(), x, y);
    FlashManager::GetInstance()->SetPosition(m_unk_24.c_str(), x, y);
    FlashManager::GetInstance()->SetPosition(m_unk_28.c_str(), x, y);
}

InteractableText::~InteractableText()
{
}

InteractableText::InteractableText(const char *name, const char *text,
                                   const char *label, int id)
    : FlashEventableObject(), m_unk_10(), m_unk_20(name), m_unk_24(text),
      m_unk_28(label), m_unk_2C(false)
{
    FlashManager::GetInstance()->GetBounds(m_unk_10, m_unk_20.c_str());
    m_unk_8 = id;
}

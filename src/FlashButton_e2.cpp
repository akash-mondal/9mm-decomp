#undef _GLIBCXX_EXTERN_TEMPLATE
#define _GLIBCXX_EXTERN_TEMPLATE 1

#include "game/FlashButton.h"
#include "game/Application.h"
#include "game/CStrings.h"
#include "game/FlashManager.h"
#include "glitch/core/position2d.h"

void GXCharToChar(char *, const char *, bool);

bool FlashButton::IsFlashButtonInstance() const
{
    return true;
}

void FlashButton::SetText(int textId)
{
    char text[512];

    if (!m_unk_3C.initialized())
    {
        std::string name(m_unk_14.GetName());
        name.append(".txt");
        m_unk_3C = name.c_str();
    }

    m_unk_74 = textId;

    CStrings *strings = Application::GetInstance()->m_unk_44;
    GXCharToChar(text, strings->m_unk_0 + strings->m_unk_4[textId], false);
    m_unk_3C.SetText(text, true);
}

FlashButton::FlashButton(const char *name, int state, const char *textName,
                         int textId, bool textEnabled, bool enabled)
    : m_unk_14(name, false),
      m_unk_3C(textName, textEnabled),
      m_bounds(0, 0, 0, 0),
      m_unk_74(textId),
      m_unk_78(enabled),
      m_unk_79(false)
{
    m_unk_8 = state;
    m_unk_4 = E_STATE_1;

    switch (state)
    {
    case 1:
    case 2:
    case 11:
    case 13:
    case 15:
    case 16:
    case 17:
        m_unk_4 = E_STATE_4;
        break;

    default:
        m_unk_4 = E_STATE_0;
        static_cast<FlashEventableObject *>(this)->OnStateChange(E_STATE_1);
        break;
    }

    m_unk_C = 0;
    m_unk_14.GetBounds(m_bounds);
}

void FlashButton::Update()
{
    if (m_unk_4 == 5)
    {
        LocalizeButton();
        if (!m_unk_14.IsPlaying())
            SetState(E_STATE_0);
    }
}

glitch::core::position2d<int> FlashButton::GetPos() const
{
    glitch::core::position2d<int> pos;
    m_unk_14.GetPosition(pos.X, pos.Y);
    return pos;
}

void FlashButton::SetPos(int x, int y, bool updateBounds)
{
    SetPos(x, y);
    if (m_unk_8 == 0xf)
        FlashManager::GetInstance()->SetPosition("hint_sprint", x, y);

    if (updateBounds)
        m_unk_14.GetBounds(m_bounds);
}

void FlashButton::SetBounds(glitch::core::recti *bounds, int x, int y)
{
    const int height = bounds->m_unk_C - bounds->m_unk_4;
    const int width = bounds->m_unk_8 - bounds->m_unk_0;
    const int halfWidth = width / 2;
    bounds->m_unk_0 = x - halfWidth;
    const int halfHeight = height / 2;
    bounds->m_unk_4 = y - halfHeight;
    bounds->m_unk_8 = x + halfWidth;
    bounds->m_unk_C = y + halfHeight;
}

FlashButton::~FlashButton()
{
}

void FlashButton::SetBounds(int x, int y, int width, int height, bool updateCharacter)
{
    const int halfWidth = width / 2;
    m_bounds.m_unk_0 = x - halfWidth;
    const int halfHeight = height / 2;
    m_bounds.m_unk_4 = y - halfHeight;
    m_bounds.m_unk_8 = x + halfWidth;
    m_bounds.m_unk_C = y + halfHeight;

    if (updateCharacter)
        m_unk_14.SetPosition(x, y);
}

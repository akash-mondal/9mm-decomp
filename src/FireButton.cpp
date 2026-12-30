#include "glitch/ps/PSConstants.h"
#include "game/FireButton.h"

extern void *g_0052a4a8;

DEFINED_IN_HEADER(FireButton::~FireButton() {})

void FireButton::SetPos(int x, int y)
{
    FlashButton::SetPos(x, y);
    m_flashCharacter.SetPosition(x, y);
}

void FireButton::OnStateChange(FlashEventableObject::eState)
{
    switch (m_unk_4) {
    case FlashEventableObject::E_STATE_4:
        m_unk_14.SetVisible(false);
        break;
    case FlashEventableObject::E_STATE_1:
        m_unk_14.SetVisible(true);
        m_unk_14.GotoFrame("disabled", false);
        break;
    case FlashEventableObject::E_STATE_0:
        m_unk_14.SetVisible(true);
        m_unk_14.GotoFrame("activated", false);
        break;
    case FlashEventableObject::E_STATE_2:
        m_unk_14.SetVisible(true);
        m_unk_14.GotoFrame("pressed", false);
        break;
    case FlashEventableObject::E_STATE_3:
        SetState(0);
        break;
    }
}

// place unknown
FireButton::FireButton(const char *name, int id)
    : FlashButton(name, id, 0, -1, false, false)
    , m_flashCharacter("hint_primary", false)
{
}

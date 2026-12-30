#include "game/MenuState.h"
#include "game/FlashEventableObject.h"
#include "game/FlashManager.h"

static inline bool IsButtonDisabled(const FlashEventableObject *button)
{
    return button->m_unk_4 != FlashEventableObject::E_STATE_0;
}

void MenuState::HandleEvent(const SEventInfo &)
{
}

void MenuState::ConsumeEvent()
{
    m_eventInfo.m_unk_4 = 0;
}

void MenuState::LostFocus()
{
    m_unk_C0 = false;
}

bool MenuState::Notify(const MenuWidget *, int)
{
    return false;
}

void MenuState::UpdateLocalization()
{
}

void MenuState::OnBoundsTaken()
{
}

void MenuState::FocusUpperControl()
{
    int currentIndex = m_unk_A4;
    int excludedIndex = m_unk_B0;
    if (excludedIndex != currentIndex) {
        int index = currentIndex;
        do {
            --index;
            if (index < 0)
                index = m_unk_5C.size() - 1;
        } while ((excludedIndex != -1 && index == excludedIndex) ||
                 (IsButtonDisabled(m_unk_5C[index]) &&
                  index != currentIndex) ||
                 m_unk_5C[index]->m_unk_8 == 0x114 ||
                 m_unk_5C[index]->m_unk_8 == 0x115 ||
                 m_unk_5C[index]->m_unk_8 == 0x116 ||
                 m_unk_5C[index]->m_unk_C == 0xF);

        if (index != currentIndex)
            FocusButton(index);
    }
}

void MenuState::FocusLowerControl()
{
    int currentIndex = m_unk_A4;
    int excludedIndex = m_unk_B0;
    if (excludedIndex != currentIndex) {
        int index = currentIndex;
        do {
            ++index;
            if (index > m_unk_5C.size() - 1)
                index = 0;
        } while ((excludedIndex != -1 && index == excludedIndex) ||
                 (m_unk_5C[index]->m_unk_4 != FlashEventableObject::E_STATE_0 &&
                  index != currentIndex) ||
                 m_unk_5C[index]->m_unk_8 == 0x114 ||
                 m_unk_5C[index]->m_unk_8 == 0x115 ||
                 m_unk_5C[index]->m_unk_8 == 0x116 ||
                 m_unk_5C[index]->m_unk_C == 0xF);

        if (index != currentIndex)
            FocusButton(index);
    }
}

void MenuState::SetupMenuForInput()
{
    FocusFirstButton();
    FindAndRegisterBackButton();
    m_unk_B8 = false;
    m_unk_BC = -1;
}

void MenuState::UpdateFocusedSlider(int, int, int)
{
}

void MenuState::Update()
{
    if (m_unk_A4 == -1)
        FocusFirstButton();

    if (m_unk_A4 > -1 &&
        m_unk_A4 < m_unk_5C.size() &&
        m_unk_5C[m_unk_A4]->m_unk_4 != FlashEventableObject::E_STATE_8) {
        FlashManager *manager = FlashManager::GetInstance();
        if (manager->ConfrimForActionMenu() == 0)
            m_unk_5C[m_unk_A4]->SetState(FlashEventableObject::E_STATE_8);
    }

    if (m_eventInfo.m_unk_4 != 0)
        HandleEvent(m_eventInfo);
}

void MenuState::FocusFirstButton()
{
    int index = 0;
    for (std::vector<FlashEventableObject *>::iterator it = m_unk_5C.begin();
         m_unk_5C.end() != it; ++it) {
        if (*it != 0 && (*it)->m_unk_4 == FlashEventableObject::E_STATE_0) {
            m_unk_A4 = index;
            m_unk_B4 = index;
            m_unk_A8 = -1;
            break;
        }
        ++index;
    }
}

void MenuState::FocusLeftControl()
{
    int index = m_unk_B0;
    if (m_unk_B0 == -1 || m_unk_A4 == -1)
        return;

    if (m_unk_B0 == m_unk_A4) {
        if (m_unk_B0 != m_unk_A8)
            FocusButton(m_unk_A8);
        else
            FocusButton(m_unk_B4);
    } else {
        if (!IsButtonDisabled(m_unk_5C[index]))
            FocusButton(index);
    }
}

void MenuState::FocusRightControl()
{
    if (m_unk_B0 == -1)
        return;

    if (m_unk_B0 == m_unk_A4) {
        if (m_unk_B0 != m_unk_A8)
            FocusButton(m_unk_A8);
        else
            FocusButton(m_unk_B4);
    } else {
        if (!IsButtonDisabled(m_unk_5C[m_unk_B0]))
            FocusButton(m_unk_B0);
    }
}

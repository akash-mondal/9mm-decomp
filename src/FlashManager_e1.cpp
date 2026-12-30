#include "game/FlashManager.h"
#include "game/FlashButton.h"
#include "game/FlashDeathMatchTable.h"
#include "game/MenuWidget.h"
#include "game/MyMenuFX.h"
#include "game/SlomoButton.h"
#include "game/StanceButton.h"
#include "glitch/core/position2d.h"
#include "Menus/ConfrimForActionMenuState.h"
#include "Menus/MainMenuConfirm.h"
#include "Menus/MpInGameMenu.h"

int FlashManager::GetDepth() const
{
    return m_myMenuFX->m_unk_114.m_unk_4;
}

void FlashManager::EnableAnims(bool enabled)
{
    m_unk_C1 = enabled;
}

bool FlashManager::AreAnimsEnabled() const
{
    return m_unk_C1;
}

MenuWidget *FlashManager::GetWidget(int index)
{
    if (index < 0)
        return 0;
    if (static_cast<unsigned int>(index) >= m_unk_C8.size())
        return 0;
    return m_unk_C8[index];
}

int FlashManager::GetWidgetsCount() const
{
    return static_cast<int>(m_unk_C8.size());
}

void FlashManager::DestroyWidgets()
{
    for (int index = 0; index < static_cast<int>(m_unk_C8.size()); ++index)
    {
        if (m_unk_C8[index] != 0)
        {
            delete m_unk_C8[index];
            m_unk_C8[index] = 0;
        }
    }
    m_unk_C8.clear();
}

void FlashManager::DestroyStates()
{
    for (int index = 0; index < static_cast<int>(m_unk_1F4.size()); ++index)
    {
        if (m_unk_1F4[index] != 0)
        {
            delete m_unk_1F4[index];
            m_unk_1F4[index] = 0;
        }
    }
    m_unk_1F4.clear();
}

void FlashManager::SetVisible(bool visible)
{
    m_visible = visible;
}

FlashEventManager *FlashManager::GetEvManager()
{
    return m_evManager;
}

void FlashManager::ResetButtonPositions()
{
    for (int index = 0; index < m_unk_20C.size(); ++index)
    {
        FlashEventableObject *object = m_unk_20C[index];
        if (object == 0)
            continue;

        switch (object->m_unk_8)
        {
        case 1:
            static_cast<FlashButton *>(object)->SetPos(m_unk_200[0].X, m_unk_200[0].Y, true);
            break;
        case 0xc:
            static_cast<SlomoButton *>(object)->SetPos(m_unk_200[1].X, m_unk_200[1].Y, true);
            static_cast<FlashButton *>(m_unk_20C[5])->SetPos(m_unk_200[1].X, m_unk_200[1].Y, true);
            static_cast<FlashButton *>(m_unk_20C[6])->SetPos(m_unk_200[1].X, m_unk_200[1].Y, true);
            break;
        case 0xd:
            static_cast<StanceButton *>(object)->SetPos(m_unk_200[2].X, m_unk_200[2].Y, true);
            break;
        case 0xf:
            static_cast<FlashButton *>(object)->SetPos(m_unk_200[3].X, m_unk_200[3].Y, true);
            break;
        case 0xb:
            static_cast<FlashButton *>(object)->SetPos(m_unk_200[4].X, m_unk_200[4].Y, true);
            break;
        default:
            break;
        }
    }
}

void FlashManager::SetCustomButtonPosition(int x, int y, int buttonId)
{
    for (int index = 0; index < m_unk_20C.size(); ++index)
    {
        FlashEventableObject *object = m_unk_20C[index];
        if (object == 0 || object->m_unk_8 != buttonId)
            continue;

        switch (buttonId)
        {
        case 0xc:
            static_cast<SlomoButton *>(object)->SetPos(x, y, true);
            static_cast<FlashButton *>(m_unk_20C[5])->SetPos(x, y, true);
            static_cast<FlashButton *>(m_unk_20C[6])->SetPos(x, y, true);
            break;
        case 0xd:
            static_cast<StanceButton *>(object)->SetPos(x, y, true);
            break;
        case 1:
        case 0xb:
        case 0xf:
            static_cast<FlashButton *>(object)->SetPos(x, y, true);
            break;
        default:
            break;
        }
    }
}

Menus::MainMenuConfirm *FlashManager::ConfirmForActionMainMenu()
{
    MenuFX::State *state = m_myMenuFX->GetCurrentState();
    if (state != 0 && strstr(state->pad_8, "MainMenuConfirm") != 0)
        return static_cast<Menus::MainMenuConfirm *>(state);
    return 0;
}

Menus::ConfrimForActionMenuState *FlashManager::ConfrimForActionMenu()
{
    MenuFX::State *state = m_myMenuFX->GetCurrentState();
    if (state != 0 && strstr(state->pad_8, "ConfrimForActionMenuState") != 0)
        return static_cast<Menus::ConfrimForActionMenuState *>(state);
    return 0;
}

bool FlashManager::UpdateScoreBoard()
{
    MenuFX::State *state = m_myMenuFX->GetCurrentState();
    if (state != 0 && strstr(state->pad_8, "MpInGameMenu") != 0)
    {
        static_cast<Menus::MpInGameMenu *>(state)->m_flashDeathMatchTable->FillInTableRows();
        return true;
    }
    return false;
}

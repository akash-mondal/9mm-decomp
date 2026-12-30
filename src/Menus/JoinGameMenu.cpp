#include "Menus/JoinGameMenu.h"
#include "game/Comms.h"
#include "game/DeviceDetails.h"
#include "game/FlashButton.h"
#include "game/FlashEventManager.h"
#include "game/FlashEventableObject.h"
#include "game/FlashJoinGameTable.h"
#include "game/MpManager.h"

extern "C" FlashEventManager *fn_0013fc82();

namespace Menus {

bool JoinGameMenu::Notify(const MenuWidget *, int)
{
    return true;
}

void JoinGameMenu::FocusUpperControl()
{
}

void JoinGameMenu::FocusLowerControl()
{
}

void JoinGameMenu::DeterminePageCount()
{
    m_unk_33C = 0;

    int gameCount = static_cast<int>(
        static_cast<unsigned int>(
            (reinterpret_cast<const char *>(m_unk_C4.end().base()) -
             reinterpret_cast<const char *>(m_unk_C4.begin().base())) >>
            2) *
        0x38e38e39u);
    if (gameCount > 0)
        m_unk_33C = gameCount % 6 != 0 ? gameCount / 6 + 1 : gameCount / 6;

    if (m_unk_33C > 1) {
        std::vector<FlashEventableObject *> &controls = m_unk_5C;
        for (unsigned int index = 0;
             index < static_cast<unsigned int>(
                         (reinterpret_cast<const char *>(controls.end().base()) -
                          reinterpret_cast<const char *>(controls.begin().base())) >>
                         2);
             ++index) {
            if (controls[index]->m_unk_8 == 0x1c7 ||
                controls[index]->m_unk_8 == 0x1c8) {
                controls[index]->SetState(FlashEventableObject::E_STATE_1);
                controls[index]->SetState(FlashEventableObject::E_STATE_0);
            }
        }
    }
}

int JoinGameMenu::GetSelectedGame()
{
    int selected = m_flashJoinGameTable->GetActiveRow();
    if (selected <= -1) {
        selected = -1;
    } else {
        selected += m_unk_340 * 6;
        if (selected > -1 &&
            static_cast<unsigned int>(selected) < m_unk_C4.size()) {
            return selected;
        }
        selected = -1;
    }

    return selected;
}

void JoinGameMenu::HandleMouseMoveEvent(const SEventInfo &event)
{
    if (event.m_weaponSwitcher->m_unk_C != 0xe &&
        event.m_unk_20 != 0x1c7 && event.m_unk_20 != 0x1c8) {
        MenuState::HandleMouseMoveEvent(event);
    }
}

void JoinGameMenu::LostFocus()
{
    MenuState::LostFocus();
    fn_0013fc82()->RemoveAllObjects();
    fn_0013fc82()->SetHandler(0);
    m_unk_D0 = 0;
}

JoinGameMenu::~JoinGameMenu()
{
}

JoinGameMenu::JoinGameMenu()
    : MenuState("JoinGameMenu"),
      m_unk_D0(0),
      m_unk_334(false),
      m_unk_335(false),
      m_unk_336(false),
      m_unk_33C(0),
      m_unk_340(0),
      m_unk_344(-1)
{
    m_unk_90.push_back(10);

    m_unk_5C.push_back(new FlashButton("btn_back", 0x104, "txt_back", 0x2fc, false, false));
    m_unk_5C.push_back(new FlashButton(
        "btn_refresh", 0x1c6, "txt_refresh", 0x331, false, false));
    m_unk_5C.push_back(new FlashButton("btn_join", 0x1de, "txt_join4", 0x332, false, false));
    m_unk_348 = static_cast<int>(m_unk_5C.size()) - 1;

    m_unk_5C.push_back(new FlashButton(
        "btn_arrow_join_l", 0x1c7, 0, -1, false, false));
    m_unk_5C.push_back(new FlashButton(
        "btn_arrow_join_r", 0x1c8, 0, -1, false, false));

    m_flashJoinGameTable = new FlashJoinGameTable("tjoin", "mc_tjoin", 0x1dc, 6);
    m_unk_5C.push_back(m_flashJoinGameTable);

    m_flashCharacter = FlashCharacter("loading_animation_join", false);
}

void JoinGameMenu::FocusRightControl()
{
    int previous = m_unk_A4;
    int index = previous;

    do {
        ++index;
        if (index >= 3)
            index = 0;

        if (index == previous)
            return;
    } while (m_unk_5C[index]->m_unk_4 == FlashEventableObject::E_STATE_1);

    FocusButton(index);
}

void JoinGameMenu::FocusLeftControl()
{
    int previous = m_unk_A4;
    int index = previous;

    do {
        --index;
        if (index < 0)
            index = 2;

        if (index == previous)
            return;
    } while (m_unk_5C[index]->m_unk_4 == FlashEventableObject::E_STATE_1);

    FocusButton(index);
}

int JoinGameMenu::GetRealGameIndex()
{
    int selectedGame = GetSelectedGame();
    if (selectedGame == -1)
        return -1;

    for (int index = 0; index < 0x1e; ++index) {
        const DeviceDetails *details = MpManager::GetInstance()->GetComms()->m_unk_5C[index];
        if (details != NULL &&
            memcmp(details, &m_unk_C4[selectedGame], sizeof(DeviceDetails)) == 0) {
            return index;
        }
    }

    return -1;
}

void JoinGameMenu::Update()
{
    MenuState::Update();
    if (m_unk_344 == -1)
        m_unk_5C[m_unk_348]->SetState(FlashEventableObject::E_STATE_1);
    UpdateInternalState();
}

}

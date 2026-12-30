#include "Menus/DetectGamepad.h"
#include "game/EvJoystick.h"
#include "game/FlashButton.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"
#include "game/GlobalEventManager.h"
#include "game/IEvent.h"

extern "C" FlashEventManager *fn_000a5d43();
extern unsigned char *g_005149ec;

namespace Menus {

bool DetectGamepad::Notify(const MenuWidget *, int)
{
    return false;
}

DetectGamepad::~DetectGamepad()
{
}

#pragma clang optimize off
DetectGamepad::DetectGamepad(int stateId)
    : MenuState("DetectGamepad")
    , m_unk_C8(stateId)
{
    m_unk_90.push_back(m_unk_C8);

    if (m_unk_C8 == 0x21) {
        m_flashButton = new FlashButton("btn_igmback", 0x14, "txt_back", 0x2fc, false, false);
    } else {
        m_flashButton = new FlashButton("btn_back", 0x104, "txt_back", 0x54, false, false);
    }
    m_unk_5C.push_back(m_flashButton);
}
#pragma clang optimize on

void DetectGamepad::LostFocus()
{
    MenuState::LostFocus();
    FlashManager::GetInstance()->m_unk_284 = false;

    if (m_unk_C8 == 0x21)
        FlashManager::GetInstance()->SetVisible("widgetIGM", false, false);

    *g_005149ec = 0;
    fn_000a5d43()->RemoveAllObjects();
    fn_000a5d43()->SetHandler(NULL);

    if (!GlobalEventManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b,
               "../../src/Gameplay/Core/EventsManager/EventManager.h");
    }
    GlobalEventManager::Singleton->detach(EVENT_JOYSTICK, this);
}

}

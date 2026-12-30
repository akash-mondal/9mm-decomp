#include "Menus/MainMenuInfo.h"
#include "game/CGameSettings.h"
#include "game/FlashButton.h"
#include "game/FlashManager.h"
#include "game/VoxSoundManager.h"
#include "glitch/core/vector3d.h"

extern "C" char __dso_handle = 0;

void FLASH_DBG(int, char *, ...);
extern char cheatButton1Name[11];
extern char cheatButton2Name[11];

extern "C" void fn_0019ece4(void *);
extern "C" int __cxa_guard_acquire(void *);
extern "C" void __cxa_guard_release(void *);
extern "C" int __cxa_atexit(void (*)(void *), void *, void *);
extern "C" void fn_004445d8(std::vector<int> *, std::vector<int>::iterator);

extern "C" bool _ZGVZN5Menus12MainMenuInfo18ProcessInputCheatsEiE12cheatsClicks;
extern "C" std::vector<int> _ZZN5Menus12MainMenuInfo18ProcessInputCheatsEiE12cheatsClicks;
extern "C" bool _ZZN5Menus12MainMenuInfo18ProcessInputCheatsEiE4once;
extern "C" bool _ZGVZN5Menus12MainMenuInfo18ProcessInputCheatsEiE18cheatsClicksNeeded;
extern "C" int _ZZN5Menus12MainMenuInfo18ProcessInputCheatsEiE18cheatsClicksNeeded;
extern "C" void *g_005146d0;

namespace Menus {

__attribute__((noinline, optnone)) static void PushInt(std::vector<int> &values, const int &value)
{
    values.push_back(value);
}

__attribute__((optnone))
MainMenuInfo::MainMenuInfo()
    : MenuState("MainMenuInfo")
{
    m_unk_90.push_back(26);
    m_unk_5C.push_back(new FlashButton("btn_about", 0x111, "txt_about", 0x86, false, false));
    m_unk_5C.push_back(new FlashButton("btn_twitter", 0x110, 0, -1, false, false));
    m_unk_5C.push_back(new FlashButton(cheatButton1Name, 0x114, 0, -1, false, false));
    m_unk_5C.push_back(new FlashButton(cheatButton2Name, 0x115, 0, -1, false, false));
    m_unk_5C.push_back(new FlashButton("btn_back", 0x104, "txt_back", 0x54, false, false));
}

void MainMenuInfo::ProcessInputCheats(int input)
{
    if (!_ZGVZN5Menus12MainMenuInfo18ProcessInputCheatsEiE12cheatsClicks &&
        __cxa_guard_acquire(&_ZGVZN5Menus12MainMenuInfo18ProcessInputCheatsEiE12cheatsClicks)) {
        new (&_ZZN5Menus12MainMenuInfo18ProcessInputCheatsEiE12cheatsClicks) std::vector<int>();
        __cxa_guard_release(&_ZGVZN5Menus12MainMenuInfo18ProcessInputCheatsEiE12cheatsClicks);
        __cxa_atexit(fn_0019ece4, 0, g_005146d0);
    }
    if (_ZZN5Menus12MainMenuInfo18ProcessInputCheatsEiE4once) {
        PushInt(_ZZN5Menus12MainMenuInfo18ProcessInputCheatsEiE12cheatsClicks, 1);
        PushInt(_ZZN5Menus12MainMenuInfo18ProcessInputCheatsEiE12cheatsClicks, 1);
        PushInt(_ZZN5Menus12MainMenuInfo18ProcessInputCheatsEiE12cheatsClicks, 1);
        PushInt(_ZZN5Menus12MainMenuInfo18ProcessInputCheatsEiE12cheatsClicks, 2);
        PushInt(_ZZN5Menus12MainMenuInfo18ProcessInputCheatsEiE12cheatsClicks, 2);
        PushInt(_ZZN5Menus12MainMenuInfo18ProcessInputCheatsEiE12cheatsClicks, 2);
        PushInt(_ZZN5Menus12MainMenuInfo18ProcessInputCheatsEiE12cheatsClicks, 1);
        PushInt(_ZZN5Menus12MainMenuInfo18ProcessInputCheatsEiE12cheatsClicks, 1);
        PushInt(_ZZN5Menus12MainMenuInfo18ProcessInputCheatsEiE12cheatsClicks, 1);
        _ZZN5Menus12MainMenuInfo18ProcessInputCheatsEiE4once = false;
    }
    if (!_ZGVZN5Menus12MainMenuInfo18ProcessInputCheatsEiE18cheatsClicksNeeded &&
        __cxa_guard_acquire(&_ZGVZN5Menus12MainMenuInfo18ProcessInputCheatsEiE18cheatsClicksNeeded)) {
        _ZZN5Menus12MainMenuInfo18ProcessInputCheatsEiE18cheatsClicksNeeded =
            static_cast<int>(_ZZN5Menus12MainMenuInfo18ProcessInputCheatsEiE12cheatsClicks.size());
        __cxa_guard_release(&_ZGVZN5Menus12MainMenuInfo18ProcessInputCheatsEiE18cheatsClicksNeeded);
    }

    if (m_unk_C4.size() > 19) {
        fn_004445d8(&m_unk_C4, m_unk_C4.begin());
    }
    PushInt(m_unk_C4, input);

    if (CGameSettings::Singleton == 0) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 53,
               "../../src/GameSettings.h");
    }
    if (CGameSettings::Singleton->m_unk_62 != 0) {
        return;
    }

    int clicksCount = m_unk_C4.size();
    if (clicksCount < _ZZN5Menus12MainMenuInfo18ProcessInputCheatsEiE18cheatsClicksNeeded) {
        return;
    }
    for (int i = _ZZN5Menus12MainMenuInfo18ProcessInputCheatsEiE18cheatsClicksNeeded - 1; i >= 0; --i) {
        if (m_unk_C4[clicksCount - _ZZN5Menus12MainMenuInfo18ProcessInputCheatsEiE18cheatsClicksNeeded + i] !=
            _ZZN5Menus12MainMenuInfo18ProcessInputCheatsEiE12cheatsClicks[i]) {
            return;
        }
    }
    EnableCheats();
}

int MainMenuInfo::HandleEvent(const SEventInfo &event)
{
    if (m_eventInfo.m_unk_4 == 0 && event.m_unk_C == 2) {
        m_eventInfo = event;
    }

    if (event.m_unk_8) {
        if (event.m_unk_20 == 0x114) {
            ProcessInputCheats(1);
            FLASH_DBG(8, "CHEAT_1");
        } else if (event.m_unk_20 == 0x115) {
            ProcessInputCheats(2);
            FLASH_DBG(8, "CHEAT_2");
        }
    }

    if (AllButtonsReady()) {
        m_eventInfo.m_unk_4 = 0;
        if (event.m_unk_C == 2) {
            switch (event.m_unk_20) {
            case 0x110: {
                glitch::core::vector3df soundPos = {0.0f, 0.0f, 0.0f};
                if (VoxSoundManager::Singleton == 0) {
                    printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
                           "../../src/IO/Audio/VoxSoundManager.h");
                }
                VoxSoundManager::Singleton->Play("sfx_menu_confirm", soundPos, 0, false);
                FLASH_DBG(8, "TWITTER");
                break;
            }
            case 0x111: {
                glitch::core::vector3df soundPos = {0.0f, 0.0f, 0.0f};
                if (VoxSoundManager::Singleton == 0) {
                    printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
                           "../../src/IO/Audio/VoxSoundManager.h");
                }
                VoxSoundManager::Singleton->Play("sfx_menu_confirm", soundPos, 0, false);
                FlashManager::GetInstance()->PushMenu("MainMenuCredits", false);
                FLASH_DBG(8, "CREDITS");
                break;
            }
            case 0x104: {
                glitch::core::vector3df soundPos = {0.0f, 0.0f, 0.0f};
                if (VoxSoundManager::Singleton == 0) {
                    printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
                           "../../src/IO/Audio/VoxSoundManager.h");
                }
                VoxSoundManager::Singleton->Play("sfx_menu_back", soundPos, 0, false);
                FLASH_DBG(8, "BACK");
                FlashManager::GetInstance()->PopMenu(false);
                break;
            }
            }
        }
    }
    return 1;
}

}

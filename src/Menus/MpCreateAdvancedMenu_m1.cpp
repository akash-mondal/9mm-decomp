#include "Menus/MpCreateAdvancedMenu.h"
#include "game/Application.h"
#include "game/CGameSettings.h"
#include "game/CStrings.h"
#include "game/FlashEventManager.h"
#include "game/FlashEventableObject.h"
#include "game/FlashManager.h"
#include "game/FlashMultiTextButton.h"
#include "game/FlashSwitchButton.h"
#include "game/FlashSwitchButtonCopSt.h"
#include "game/MpManager.h"

extern void fn_00443bc4(int level, const char *fmt, ...);
#define FLASH_DBG fn_00443bc4
extern FlashEventManager *fn_0013b7f1();
extern void GXCharToChar(char *dst, const char *src, bool forceAscii);

extern const int k_004779ac[4];
extern const int k_004779bc[5];
extern const int k_004779e0[11];

static CGameSettings *GetGameSettings()
{
    if (CGameSettings::Singleton == 0) {
        std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 53,
                    "../../src/GameSettings.h");
    }
    return CGameSettings::Singleton;
}

static MpManager *GetMpManager()
{
    if (MpManager::Singleton == 0) {
        std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 110,
                    "../../src/MultiplayerManager/MpManager.h");
    }
    return MpManager::Singleton;
}

namespace Menus {

void MpCreateAdvancedMenu::SetAdvancedScreenDefautls()
{
    CGameSettings *settings = GetGameSettings();
    int timeLimit = settings->m_unk_588;
    int scoreLimit = settings->m_unk_590;
    int playerLimit = settings->m_unk_594;
    int friendlyFire = settings->m_unk_598;
    int autoAim = settings->m_unk_59C;

    bool foundTime = false;
    bool foundScore = false;
    bool foundPlayer = false;

    for (unsigned int i = 0; i < m_unk_5C.size(); ++i) {
        FlashEventableObject *obj = m_unk_5C[i];
        switch (obj->m_unk_8) {
        case 0x1d4: {
            FlashMultiTextButton *btn = static_cast<FlashMultiTextButton *>(obj);
            for (int j = 0; j < 4; ++j) {
                if (k_004779ac[j] == timeLimit) {
                    btn->SetDesiredIndex(j);
                    GetMpManager()->m_unk_10 = timeLimit;
                    foundTime = true;
                    break;
                }
            }
            if (!foundTime) {
                int idx = btn->GetContentIndex();
                GetMpManager()->m_unk_10 = k_004779ac[idx];
            }
            break;
        }
        case 0x1d5: {
            FlashMultiTextButton *btn = static_cast<FlashMultiTextButton *>(obj);
            for (int j = 0; j < 5; ++j) {
                if (k_004779bc[j] == scoreLimit) {
                    btn->SetDesiredIndex(j);
                    GetMpManager()->m_unk_14 = scoreLimit;
                    foundScore = true;
                    break;
                }
            }
            if (!foundScore) {
                int idx = btn->GetContentIndex();
                GetMpManager()->m_unk_14 = k_004779bc[idx];
            }
            break;
        }
        case 0x1d6: {
            FlashMultiTextButton *btn = static_cast<FlashMultiTextButton *>(obj);
            for (int j = 0; j < 11; ++j) {
                if (k_004779e0[j] == playerLimit) {
                    btn->SetDesiredIndex(j);
                    GetMpManager()->m_unk_18 = playerLimit;
                    foundPlayer = true;
                    break;
                }
            }
            if (!foundPlayer) {
                int idx = btn->GetContentIndex();
                GetMpManager()->m_unk_18 = k_004779e0[idx];
            }
            break;
        }
        case 0x1d9: {
            FlashSwitchButton *sw = static_cast<FlashSwitchButton *>(obj);
            sw->On(autoAim > 0);
            GetMpManager()->m_unk_1C = autoAim;
            break;
        }
        case 0x1da: {
            if (GetMpManager()->m_unk_C != 1) {
                FlashSwitchButton *sw = static_cast<FlashSwitchButton *>(m_unk_5C[i]);
                sw->On(friendlyFire > 0);
                GetMpManager()->m_unk_24 = friendlyFire;
            }
            break;
        }
        default:
            break;
        }
    }

    if (GetMpManager()->IsBluetooth()) {
        GetMpManager()->m_unk_18 = 2;
    }
    GetMpManager()->m_unk_20 = 0;
}

void MpCreateAdvancedMenu::GotFocus()
{
    MenuState::GotFocus();

    char title[1024];
    CStrings *strings = Application::GetInstance()->m_unk_44;
    const int *basePtr = reinterpret_cast<const int *>(strings);
    const char *rawTitle = reinterpret_cast<const char *>(
        basePtr[0] + *reinterpret_cast<const int *>(basePtr[1] + 0x980));
    GXCharToChar(title, rawTitle, false);
    FlashManager::GetInstance()->SetText("txt_custom_game", title, false);

    fn_0013b7f1()->SetHandler(this);
    SetAdvancedScreenDefautls();

    FlashSwitchButtonCopSt *friendlyFireBtn =
        static_cast<FlashSwitchButtonCopSt *>(fn_0013b7f1()->GetObject(0x1da));
    friendlyFireBtn->SetVisible(GetMpManager()->m_unk_C != 1, true);

    if (GetMpManager()->IsBluetooth()) {
        if (fn_0013b7f1()->GetObject(0x1d6) != 0) {
            fn_0013b7f1()->GetObject(0x1d6)->SetState(4);
        }
    } else {
        if (fn_0013b7f1()->GetObject(0x1d6) != 0) {
            fn_0013b7f1()->GetObject(0x1d6)->SetState(0);
        }
    }

    FlashSwitchButtonCopSt *ffSwitch =
        static_cast<FlashSwitchButtonCopSt *>(fn_0013b7f1()->GetObject(0x1da));
    if (ffSwitch->IsOn()) {
        FLASH_DBG(8, "MP_SW_FRIENDLY_FIRE_ON");
        GetMpManager()->m_unk_24 = 1;
        GetGameSettings()->m_unk_598 = 1;
        ffSwitch->SetSwitcherText(true);
    } else {
        FLASH_DBG(8, "MP_SW_FRIENDLY_FIRE_OFF");
        GetMpManager()->m_unk_24 = 0;
        GetGameSettings()->m_unk_598 = 0;
        ffSwitch->SetSwitcherText(false);
    }

    FlashSwitchButtonCopSt *autoAimSwitch =
        static_cast<FlashSwitchButtonCopSt *>(fn_0013b7f1()->GetObject(0x1d9));
    if (autoAimSwitch->IsOn()) {
        FLASH_DBG(8, "MP_SW_AUTO_AIM_ON");
        GetMpManager()->m_unk_1C = 1;
        GetGameSettings()->m_unk_59C = 1;
        autoAimSwitch->SetSwitcherText(true);
    } else {
        FLASH_DBG(8, "MP_SW_AUTO_AIM_OFF");
        GetMpManager()->m_unk_1C = 0;
        GetGameSettings()->m_unk_59C = 0;
        autoAimSwitch->SetSwitcherText(false);
    }

    GetGameSettings()->m_unk_4 = 0;
    m_unk_CC = 1;
    m_unk_C4 = (GetMpManager()->m_unk_C == 1) + 3;
    m_unk_C8 = 0;
}

}

#include "Menus/JoinGameMenu.h"
#include "game/Application.h"
#include "game/CGameSettings.h"
#include "game/CStrings.h"
#include "game/DeviceDetails.h"
#include "game/FlashEventManager.h"
#include "game/FlashEventableObject.h"
#include "game/FlashJoinGameTable.h"
#include "game/FlashManager.h"
#include "game/FlashRankTable.h"
#include <cstdio>

extern void GXCharToChar(char *dst, const char *src, bool flag);
extern int *GetLevelInfoMP(int index);
extern FlashEventManager *fn_0013fc82(); // file-local GetFlashEventManager()

namespace Menus {

void JoinGameMenu::LocalizePage()
{
    float scale;
    if (Application::GetInstance()->m_unk_88 != 5 &&
        Application::GetInstance()->m_unk_88 == 9) {
        scale = 0.8f;
    } else {
        scale = 1.0f;
    }

    char text[1024];
    CStrings *strings = Application::GetInstance()->m_unk_44;
    GXCharToChar(text, strings->m_unk_0 + strings->m_unk_4[0xb7c / 4], false);
    FlashManager::GetInstance()->SetTextScaled("txt_title_host", text, false, scale);
    FlashManager::GetInstance()->SetVisible("txt_title_host", true, false);

    strings = Application::GetInstance()->m_unk_44;
    GXCharToChar(text, strings->m_unk_0 + strings->m_unk_4[0xcbc / 4], false);
    FlashManager::GetInstance()->SetTextScaled("txt_title_map", text, false, scale);
    FlashManager::GetInstance()->SetVisible("txt_title_map", true, false);

    strings = Application::GetInstance()->m_unk_44;
    GXCharToChar(text, strings->m_unk_0 + strings->m_unk_4[0xb90 / 4], false);
    FlashManager::GetInstance()->SetTextScaled("txt_title_players", text, false, scale);
    FlashManager::GetInstance()->SetVisible("txt_title_players", true, false);

    strings = Application::GetInstance()->m_unk_44;
    GXCharToChar(text, strings->m_unk_0 + strings->m_unk_4[0xcc0 / 4], false);
    FlashManager::GetInstance()->SetTextScaled("txt_title_type", text, false, scale);
    FlashManager::GetInstance()->SetVisible("txt_title_type", true, false);

    strings = Application::GetInstance()->m_unk_44;
    GXCharToChar(text, strings->m_unk_0 + strings->m_unk_4[0x280 / 4], false);
    FlashManager::GetInstance()->SetText("txt_jointitle", text, false, scale != 0.0f);
    FlashManager::GetInstance()->SetVisible("title_localjoin", true, false);
}

void JoinGameMenu::GotFocus()
{
    MenuState::GotFocus();
    LocalizePage();

    for (int i = 0; i < m_unk_5C.size(); ++i) {
        FlashEventableObject *obj = m_unk_5C[i];
        bool isSpecial;
        if (obj->m_unk_8 == 0x1c7) {
            isSpecial = true;
        } else if (obj->m_unk_8 == 0x1c8) {
            isSpecial = true;
        } else {
            isSpecial = false;
        }
        if (isSpecial) {
            obj->SetState(4);
        }
    }

    FlashManager::GetInstance()->SetVisible("txt_pages", false, false);
    if (m_flashJoinGameTable) {
        m_flashJoinGameTable->SetVisible(false);
        m_flashJoinGameTable->ResetTable();
        float scale = (Application::GetInstance()->m_unk_88 == 9) ? 0.8f : 1.0f;
        m_flashJoinGameTable->SetScaleRatio(scale);
    }

    m_unk_344 = -1;
    fn_0013fc82()->SetHandler(this);
    m_unk_D0 = 1;

    if (!CGameSettings::Singleton) {
        std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x35, "../../src/GameSettings.h");
    }
    CGameSettings::Singleton->m_unk_68 = 4;

    if (fn_0013fc82()->GetObject(0x1c6)) {
        fn_0013fc82()->GetObject(0x1c6)->SetState(1);
    }

    if (!CGameSettings::Singleton) {
        std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x35, "../../src/GameSettings.h");
    }
    CGameSettings::Singleton->m_unk_4 = false;
}

}

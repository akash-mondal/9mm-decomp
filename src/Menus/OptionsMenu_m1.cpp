#include "Menus/OptionsMenu.h"
#include "game/Application.h"
#include "game/CGameSettings.h"
#include "game/CStrings.h"
#include "game/FlashButton.h"
#include "game/FlashEventableObject.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"
#include "game/FlashMultiTextButton.h"
#include "game/MpManager.h"

extern void GXCharToChar(char *, const char *, bool);
extern FlashEventManager *fn_0005468d();

namespace Menus {

__attribute__((optnone)) void OptionsMenu::GotFocus()
{
    MenuState::GotFocus();

    FlashManager *manager = FlashManager::GetInstance();
    manager->SetVisible("widgetIGM", true, false);
    manager->SetVisible("btn_resume", false, false);
    manager->SetVisible("btn_options", false, false);
    FlashManager::GetInstance()->SetVisible("btn_maimmenu_igm", false, false);
    manager->SetVisible("btn_armory", false, false);
    manager->SetVisible("btn_score", false, false);
    manager->SetVisible("btn_objective", false, false);
    manager->SetVisible("btn_shop", false, false);

    if (!MpManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e,
               "../../src/MultiplayerManager/MpManager.h");
    }
    if (MpManager::Singleton->IsMultiplayerGame()) {
        for (unsigned int i = 0; i < m_unk_5C.size(); ++i) {
            FlashEventableObject *object = m_unk_5C[i];
            if (object->m_unk_8 == 0x5a)
                fn_0005468d()->Remove(object);
        }
        manager->SetVisible("btn_cheats", false, false);
    }

    FlashMultiTextButton *difficultyButton =
        static_cast<FlashMultiTextButton *>(fn_0005468d()->GetObject(0x33));

    if (!CGameSettings::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x35,
               "../../src/GameSettings.h");
    }
    difficultyButton->SetDesiredIndex(CGameSettings::Singleton->m_unk_58);
    difficultyButton->UpdateButton(false);

    if (!MpManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e,
               "../../src/MultiplayerManager/MpManager.h");
    }

    FlashEventableObject *difficultyObject;
    if (MpManager::Singleton->IsMultiplayerGame()) {
        manager->SetVisible("txt_selectdifficulty_title_igm", false, false);
        manager->SetVisible("txt_difficulty_select", false, false);
        difficultyObject = fn_0005468d()->GetObject(0x33);
        difficultyObject->SetVisible(false);
    } else {
        char text[1024];
        CStrings *strings = Application::GetInstance()->m_unk_44;
        GXCharToChar(text, strings->m_unk_0 + strings->m_unk_4[0x1ec / 4], false);
        manager->SetText("txt_selectdifficulty_title_igm", text, false);
        manager->SetVisible("txt_selectdifficulty_title_igm", true, false);
        manager->SetVisible("txt_difficulty_select", true, false);
        difficultyObject = fn_0005468d()->GetObject(0x33);
        difficultyObject->SetVisible(true);
    }

    fn_0005468d()->SetHandler(this);
}

__attribute__((optnone, optimize("no-strong-eval-order"))) OptionsMenu::OptionsMenu()
    : MenuState("IgmOptions")
{
    m_unk_90.push_back(3);

    m_unk_5C.push_back(new FlashButton("btn_sounds", 0x19, "txt_sounds", 0x2ff, false, false));
    m_unk_5C.push_back(new FlashButton("btn_controls", 0x27, "txt_controls_igm", 0x300, false, false));
    m_unk_5C.push_back(new FlashButton("btn_advanced", 0x1a, "txt_advanced", 0x550, false, false));
    m_unk_5C.push_back(new FlashButton("btn_help_igm", 100, "txt_help_igm", 0x87, false, false));

    std::vector<int> difficultyStrings;
    difficultyStrings.push_back(0x422);
    difficultyStrings.push_back(0x423);
    difficultyStrings.push_back(0x424);
    difficultyStrings.push_back(0x4ed);

    m_unk_5C.push_back(new FlashMultiTextButton(
        "btn_difficulty_select", 0x33, std::string("txt_difficulty_select"),
        difficultyStrings, 0, false));

    m_unk_5C.push_back(new FlashButton("btn_igmback", 0x14, "txt_back", 0x2fc, false, false));
}

}

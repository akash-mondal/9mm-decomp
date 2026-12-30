#include "Menus/OnlineAdvancedMenu.h"
#include "game/Application.h"
#include "game/CStrings.h"
#include "game/FlashArrowMenu.h"
#include "game/FlashButton.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"
#include "game/FlashMultiTextButton.h"

struct LevelInfoMP
{
    int m_unk_0;
    int m_unk_4;
    int m_unk_8;
};

extern void GXCharToChar(char *, const char *, bool);
extern LevelInfoMP *GetIGMLevelInfoMP(int);
extern FlashEventManager *fn_00172c50();
extern int g_005146dc;
extern "C" void __stack_chk_fail();

namespace Menus {

bool OnlineAdvancedMenu::Notify(const MenuWidget *, int)
{
    return true;
}

void OnlineAdvancedMenu::FocusUpperControl()
{
    int current = m_unk_A4;
    int target;

    if (m_unk_108 == 1) {
        target = current - 1;
        if (target < 0)
            target = 6;
    } else if (m_unk_108 == 0) {
        target = current - 1;
        if (target <= 7)
            target = 9;
    } else {
        return;
    }

    if (m_unk_A4 != target)
        FocusButton(target);
}

void OnlineAdvancedMenu::FocusLowerControl()
{
    int current = m_unk_A4;
    int target;

    if (m_unk_108 == 1) {
        target = current + 1;
        if (target > 6)
            target = 0;
    } else if (m_unk_108 == 0) {
        target = current + 1;
        if (target >= 10)
            target = 8;
    } else {
        return;
    }

    if (m_unk_A4 != target)
        FocusButton(target);
}

void OnlineAdvancedMenu::FocusRightControl()
{
    int current = m_unk_A4;
    int target;

    if (m_unk_108 == 1) {
        m_unk_104 = current;
        target = m_unk_100;
        m_unk_108 = 0;
    } else if (m_unk_108 == 0) {
        m_unk_100 = current;
        m_unk_108 = 2;
        target = 7;
    } else if (m_unk_108 == 2) {
        target = m_unk_104;
        m_unk_108 = 1;
    } else {
        return;
    }

    if (m_unk_A4 != target)
        FocusButton(target);
}

void OnlineAdvancedMenu::FocusLeftControl()
{
    int current = m_unk_A4;
    int target;

    if (m_unk_108 == 1) {
        m_unk_104 = current;
        m_unk_108 = 2;
        target = 7;
    } else if (m_unk_108 == 0) {
        m_unk_100 = current;
        target = m_unk_104;
        m_unk_108 = 1;
    } else if (m_unk_108 == 2) {
        target = m_unk_100;
        m_unk_108 = 0;
    } else {
        return;
    }

    if (m_unk_A4 != target)
        FocusButton(target);
}

void OnlineAdvancedMenu::SetEnabledOtherObjects(int focused, bool enabled)
{
    for (int index = 0; index < static_cast<int>(m_unk_5C.size()); ++index) {
        if (index != focused)
            m_unk_5C[index]->SetState(!enabled);
    }
}

__attribute__((optnone)) void OnlineAdvancedMenu::EnableGameCustomization(bool enabled)
{
    FlashButton *button = static_cast<FlashButton *>(fn_00172c50()->GetObject(0x1f2));
    button->SetEnable(enabled);

    button = static_cast<FlashButton *>(fn_00172c50()->GetObject(0x1f3));
    button->SetEnable(enabled);

    button = static_cast<FlashButton *>(fn_00172c50()->GetObject(0x1f4));
    button->SetEnable(enabled);

    button = static_cast<FlashButton *>(fn_00172c50()->GetObject(0x1f6));
    button->SetEnable(enabled);

    button = static_cast<FlashButton *>(fn_00172c50()->GetObject(0x1f5));
    button->SetEnable(enabled);

    button = static_cast<FlashButton *>(fn_00172c50()->GetObject(0x1f7));
    button->SetEnable(enabled);

    button = static_cast<FlashButton *>(fn_00172c50()->GetObject(0x1fa));
    button->SetEnable(enabled);
    button->SetVisible(enabled);
}

void OnlineAdvancedMenu::ShowGameTypeIcons(int gameType)
{
    if (gameType == 0) {
        FlashManager::GetInstance()->SetVisible("freefa_online", false, false);
        FlashManager::GetInstance()->SetVisible("teamdm_online", false, false);
    } else if (gameType == 1) {
        FlashManager::GetInstance()->SetVisible("freefa_online", true, false);
        FlashManager::GetInstance()->SetVisible("teamdm_online", false, false);
    } else if (gameType == 2) {
        FlashManager::GetInstance()->SetVisible("freefa_online", false, false);
        FlashManager::GetInstance()->SetVisible("teamdm_online", true, false);
    }
}

__attribute__((optimize("no-stack-protector")))
void OnlineAdvancedMenu::ShowUnrankedGamesStr(bool show)
{
    int guard = *reinterpret_cast<int *>(0x5146dc);

    if (m_unk_D0) {
        if (!show) {
            m_unk_D4.SetVisible(false);
            m_unk_D0 = false;
        }
    } else if (show) {
        CStrings *strings = Application::GetInstance()->m_unk_44;
        char text[1024];
        GXCharToChar(text, strings->m_unk_0 + strings->m_unk_4[0xca8 / 4], false);
        m_unk_D4.SetText(text, false);
        m_unk_D4.SetVisible(true);
        m_unk_D0 = true;
    }

    if (guard != *reinterpret_cast<int *>(0x5146dc))
        __stack_chk_fail();
}

void OnlineAdvancedMenu::SetLevelNameField(int level)
{
    int stringId = 0x51d;
    if (level != -1)
        stringId = GetIGMLevelInfoMP(level)->m_unk_8;

    CStrings *strings = Application::GetInstance()->m_unk_44;
    char text[1024];
    GXCharToChar(text, strings->m_unk_0 + strings->m_unk_4[stringId], false);
    FlashManager::GetInstance()->SetText("txt_mapname_online", text, false);
}

void OnlineAdvancedMenu::ResetScreen()
{
    for (int index = 0; index < m_unk_5C.size(); ++index) {
        FlashEventableObject *object = m_unk_5C[index];
        if (object->m_unk_C == 0xc) {
            FlashArrowMenu *menu = static_cast<FlashArrowMenu *>(object);
            if (menu->GetCurrentMenuIndex() > 0) {
                menu->InitMenu(true, false, true);
                SetLevelNameField(menu->GetCurrentMenuIndex());
            }
        } else if (object->m_unk_C == 0x10) {
            static_cast<FlashMultiTextButton *>(object)->SetDesiredIndex(0);
        }
    }

    ShowUnrankedGamesStr(false);
    ShowGameTypeIcons(0);
}

void OnlineAdvancedMenu::ShowTexts()
{
    FlashManager *manager = FlashManager::GetInstance();
    manager->SetVisible("btn_next", false, false);

    CStrings *strings = Application::GetInstance()->m_unk_44;
    char text[1024];
    GXCharToChar(text, strings->m_unk_0 + strings->m_unk_4[0xc94 / 4], false);
    manager->SetText("txt_online_create", text, false);
    manager->SetVisible("btn_online_create", true, false);

    strings = Application::GetInstance()->m_unk_44;
    GXCharToChar(text, strings->m_unk_0 + strings->m_unk_4[0xcc8 / 4], false);
    manager->SetText("txt_join", text, false);
    manager->SetVisible("btn_online_join", true, false);
}

void OnlineAdvancedMenu::LostFocus()
{
    MenuState::LostFocus();
    fn_00172c50()->RemoveAllObjects();
    fn_00172c50()->SetHandler(0);
}

OnlineAdvancedMenu::~OnlineAdvancedMenu()
{
}

}

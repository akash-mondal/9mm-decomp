#include "Menus/CreateGameMenu.h"
#include "game/Application.h"
#include "game/CStrings.h"
#include "game/FlashCharacter.h"
#include "game/FlashEventableObject.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"

struct LevelInfoMP
{
    int m_unk_0;
    int m_unk_4;
    int m_unk_8;
};

extern void GXCharToChar(char *, const char *, bool);
extern LevelInfoMP *GetIGMLevelInfoMP(int);
extern FlashEventManager *fn_0013b7f1();

namespace Menus {

bool CreateGameMenu::Notify(const MenuWidget *, int)
{
    return true;
}

void CreateGameMenu::FocusLeftControl()
{
    FocusRightControl();
}

void CreateGameMenu::SetEnabledOtherObjects(int focused, bool enabled)
{
    for (int index = 0; index < static_cast<int>(m_unk_5C.size()); ++index) {
        if (index != focused)
            m_unk_5C[index]->SetState(!enabled);
    }
}

void CreateGameMenu::LostFocus()
{
    m_unk_D8 = 0;
    MenuState::LostFocus();
    fn_0013b7f1()->RemoveAllObjects();
    fn_0013b7f1()->SetHandler(NULL);
    m_unk_E0 = false;
}

CreateGameMenu::~CreateGameMenu()
{
}

void CreateGameMenu::HandleMouseMoveEvent(const SEventInfo &event)
{
    if (event.m_unk_20 == 0x102 || event.m_unk_20 == 0x103)
        return;

    if (m_unk_A4 == 3)
        m_unk_D4->SetVisible(false);

    MenuState::HandleMouseMoveEvent(event);

    if (m_unk_A4 == 3)
        m_unk_D4->SetVisible(true);
}

void CreateGameMenu::FocusRightControl()
{
    int current = m_unk_A4;
    if (current == 3)
        m_unk_D4->SetVisible(false);

    int target;
    if (m_unk_CC == 1) {
        m_unk_C8 = current;
        target = m_unk_C4;
        m_unk_CC = 0;
    } else {
        m_unk_C4 = current;
        target = m_unk_C8;
        m_unk_CC = 1;
    }

    FocusButton(target);

    if (target == 3)
        m_unk_D4->SetVisible(true);
}

void CreateGameMenu::FocusLowerControl()
{
    int current = m_unk_A4;
    if (current == 3)
        m_unk_D4->SetVisible(false);

    int target = current + 1;
    if (m_unk_CC == 1) {
        if (target > 2)
            target = 0;
        FocusButton(target);
        return;
    }

    if (target > 4)
        target = 3;
    FocusButton(target);

    if (target == 3)
        m_unk_D4->SetVisible(true);
}

void CreateGameMenu::FocusUpperControl()
{
    int current = m_unk_A4;
    if (current == 3)
        m_unk_D4->SetVisible(false);

    int target = current - 1;
    if (m_unk_CC == 1) {
        if (target < 0)
            target = 2;
    } else if (target <= 2) {
        target = 4;
    }

    FocusButton(target);

    if (target == 3)
        m_unk_D4->SetVisible(true);
}

void CreateGameMenu::SetLevelNameField(int level)
{
    int stringId = GetIGMLevelInfoMP(level)->m_unk_8;
    CStrings *strings = Application::GetInstance()->m_unk_44;

    char text[1024];
    GXCharToChar(text, strings->m_unk_0 + strings->m_unk_4[stringId], false);
    FlashManager::GetInstance()->SetText("txt_mapname", text, false);
}

CreateGameMenu::CreateGameMenu()
    : MenuState(0)
{
}

void CreateGameMenu::Update()
{
    MenuState::Update();
    UpdateInternalState();
}

}

// Menus/IGMWeaponSelectMenu_e1.cpp
#include "Menus/IGMWeaponSelectMenu.h"
#include "game/CGameProgress.h"
#include "game/CLevel.h"
#include "game/CWeaponManager.h"
#include "game/FlashArrowMenu.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"
#include "game/MpManager.h"
#include "game/SSkillData.h"
#include "game/SWeaponSelectData.h"
#include "functions.h"
#include "globals.h"

extern FlashEventManager *fn_00154960();
const SWeaponSelectData *GetWeaponPrimWeaponInfoIGM(int);
const SWeaponSelectData *GetWeaponSecWeaponInfoIGM(int);
const SSkillData *GetSkillInfoIGM(int);
#define GetFlashEventManager fn_00154960

namespace Menus {

void IGMWeaponSelectMenu::ProcesSlide(int item)
{
    HideAllUnlockButtons();

    if (m_unk_C4 == 0) {
        FlashManager::GetInstance()->SetVisible(GetWeaponPrimWeaponInfoIGM(m_unk_C8)->m_unk_0.c_str(), false, false);
        m_unk_C8 = item;
        FlashManager::GetInstance()->SetVisible(GetWeaponPrimWeaponInfoIGM(item)->m_unk_0.c_str(), true, false);
    } else if (m_unk_C4 == 1) {
        FlashManager::GetInstance()->SetVisible(GetWeaponSecWeaponInfoIGM(m_unk_CC)->m_unk_0.c_str(), false, false);
        m_unk_CC = item;
        FlashManager::GetInstance()->SetVisible(GetWeaponSecWeaponInfoIGM(item)->m_unk_0.c_str(), true, false);
    } else if (m_unk_C4 == 2) {
        FlashManager::GetInstance()->SetVisible(GetSkillInfoIGM(m_unk_D0)->m_unk_0.c_str(), false, false);
        m_unk_D0 = item;
        FlashManager::GetInstance()->SetVisible(GetSkillInfoIGM(item)->m_unk_0.c_str(), true, false);
    }

    ShowUnlockButtonIfNeeded();
    SetWeaponData();
}

void IGMWeaponSelectMenu::PrepLockIcons()
{
    FlashManager::GetInstance()->SetVisible(m_unk_110[0].c_str(), !m_unk_100[0][m_unk_C8], false);
    FlashManager::GetInstance()->SetVisible(m_unk_110[1].c_str(), !m_unk_100[1][m_unk_CC], false);
    FlashManager::GetInstance()->SetVisible(m_unk_110[2].c_str(), !m_unk_100[2][m_unk_D0] && m_unk_D0 != 0, false);
}

bool IGMWeaponSelectMenu::IsItemUnlocked(int type, int item)
{
    if (type == -1) {
        type = m_unk_C4;
        switch (type) {
        case 0:
            item = GetWeaponPrimWeaponInfoIGM(m_unk_C8)->m_unk_24;
            break;
        case 1:
            item = GetWeaponSecWeaponInfoIGM(m_unk_CC)->m_unk_24;
            break;
        case 2:
            item = GetSkillInfoIGM(m_unk_D0)->m_unk_14;
            break;
        }
    }

    if (item == -1)
        return 1;
    if (static_cast<unsigned int>(type) > 2)
        return 0;
    return CGameProgress::GetInstance()->m_upgradesManager.IsItemUnlocked(item, 0);
}

void IGMWeaponSelectMenu::LostFocus()
{
    MenuState::LostFocus();
    FlashManager::GetInstance()->SetVisible("btn_igmback", false, false);
    GetFlashEventManager()->RemoveAllObjects();
    GetFlashEventManager()->SetHandler(0);
    for (int i = 0; i < static_cast<int>(m_unk_5C.size()); ++i) {
        FlashEventableObject *object = m_unk_5C[i];
        if (object->m_unk_C == 0)
            object->SetState(4);
    }
}

void IGMWeaponSelectMenu::FocusLowerControl()
{
    int index;
    switch (m_unk_16C) {
    case 0:
        m_unk_16C = 1;
        m_unk_174->SetVisible(true);
        index = 0;
        break;
    case 1:
        index = m_unk_C4 + m_unk_10C;
        if (m_unk_5C[index]->m_unk_4 == 4)
            index = 4;
        else
            m_unk_178->SetVisible(true);
        m_unk_16C = 2;
        m_unk_174->SetVisible(false);
        break;
    case 2:
        m_unk_16C = 0;
        index = m_unk_170;
        m_unk_178->SetVisible(false);
        break;
    default:
        return;
    }
    if (m_unk_A4 != index)
        FocusButton(index);
}

void IGMWeaponSelectMenu::FocusUpperControl()
{
    int index;
    switch (m_unk_16C) {
    case 0:
        index = m_unk_C4 + m_unk_10C;
        if (m_unk_5C[index]->m_unk_4 == 4)
            index = 4;
        else
            m_unk_178->SetVisible(true);
        m_unk_16C = 2;
        break;
    case 1:
        m_unk_16C = 0;
        index = m_unk_170;
        m_unk_174->SetVisible(false);
        break;
    case 2:
        m_unk_16C = 1;
        m_unk_174->SetVisible(true);
        m_unk_178->SetVisible(false);
        index = 0;
        break;
    default:
        return;
    }
    if (m_unk_A4 != index)
        FocusButton(index);
}

void IGMWeaponSelectMenu::HideAllUnlockButtons()
{
    FlashManager::GetInstance()->SetVisible("txt_unlock_desc", false, false);
    m_unk_5C[m_unk_10C]->SetState(4);
    m_unk_5C[m_unk_10C + 1]->SetState(4);
    m_unk_5C[m_unk_10C + 2]->SetState(4);
}

void IGMWeaponSelectMenu::HandleKeyboardEvent(EvKeyboard *event)
{
    MenuState::HandleKeyboardEvent(event);
}

bool IGMWeaponSelectMenu::CanPressBtn()
{
    if (m_unk_D8 < 0 || static_cast<unsigned int>(m_unk_D8) >= m_unk_5C.size())
        return false;
    FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_D8]);
    return !arrow->IsSlideingNow();
}

void IGMWeaponSelectMenu::HandleMouseMoveEvent(const SEventInfo &event)
{
    if (static_cast<unsigned int>(event.m_unk_20 - 0x1e6) <= 1)
        return;

    MenuState::HandleMouseMoveEvent(event);

    if (event.m_unk_20 == 0x1e5) {
        FocusButton(0);
        m_unk_16C = 1;
        m_unk_174->SetVisible(true);
        m_unk_178->SetVisible(false);
        return;
    }

    if (static_cast<unsigned int>(m_unk_A4 - 1) <= 2)
        m_unk_16C = 0;
    else
        m_unk_16C = 2;
    m_unk_174->SetVisible(false);
    m_unk_178->SetVisible(static_cast<unsigned int>(m_unk_A4 - 6) <= 2);
}

bool IGMWeaponSelectMenu::Notify(const MenuWidget *, int)
{
    return true;
}

void IGMWeaponSelectMenu::Update()
{
}

}

Menus::IGMWeaponSelectMenu::~IGMWeaponSelectMenu()
{
}

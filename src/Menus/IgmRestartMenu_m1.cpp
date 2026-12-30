#include "Menus/IgmRestartMenu.h"
#include "Menus/ConfrimForActionMenuState.h"
#include "game/FlashButton.h"
#include "game/FlashManager.h"
#include "game/VoxSoundManager.h"
#include "glitch/core/vector3d.h"

void FLASH_DBG(int, char *, ...);
extern VoxSoundManager **g_00514678;

namespace Menus {

__attribute__((optnone))
IgmRestartMenu::IgmRestartMenu()
    : MenuState("IgmRestartMenu")
{
    m_unk_90.push_back(4);
    m_unk_5C.push_back(new FlashButton("btn_rescheck", 0x17, "txt_rescheck", 0x264, true, false));
    m_unk_5C.push_back(new FlashButton("btn_reslevel", 0x16, "txt_reslevel", 0x2f, true, false));
    m_unk_5C.push_back(new FlashButton("btn_igmback", 0x14, "txt_back", 0x2fc, false, false));
}

void IgmRestartMenu::HandleEvent(const SEventInfo &event)
{
    if (!m_eventInfo.m_unk_4 && event.m_unk_C == 2)
        __builtin_memcpy(&m_eventInfo, &event, sizeof(SEventInfo));
    m_eventInfo.m_unk_4 = 0;

    if (event.m_unk_C != 2)
        return;

    switch (event.m_unk_20) {
    case 0x16: {
        return;
        FLASH_DBG(8, "IGM_RESTART_LV");

        FlashManager *flashManager = FlashManager::GetInstance();
        flashManager->PushMenu("ConfrimForActionMenuState", false);
        ConfrimForActionMenuState *confirmMenu = FlashManager::GetInstance()->ConfrimForActionMenu();
        confirmMenu->SetConfirmActionType(1);
        confirmMenu = FlashManager::GetInstance()->ConfrimForActionMenu();
        confirmMenu->ShowConfirmText();

        glitch::core::vector3df soundPos = { 0.0f, 0.0f, 0.0f };
        if (!*g_00514678)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d, "../../src/IO/Audio/VoxSoundManager.h");
        (*g_00514678)->Play("sfx_menu_confirm", soundPos, 0, false);
        return;
    }
    case 0x17: {
        return;
        FLASH_DBG(8, "IGM_RESTART_CHECK_PNT");

        FlashManager *flashManager = FlashManager::GetInstance();
        flashManager->PushMenu("ConfrimForActionMenuState", false);
        ConfrimForActionMenuState *confirmMenu = FlashManager::GetInstance()->ConfrimForActionMenu();
        confirmMenu->SetConfirmActionType(2);
        confirmMenu = FlashManager::GetInstance()->ConfrimForActionMenu();
        confirmMenu->ShowConfirmText();

        glitch::core::vector3df soundPos = { 0.0f, 0.0f, 0.0f };
        if (!*g_00514678)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d, "../../src/IO/Audio/VoxSoundManager.h");
        (*g_00514678)->Play("sfx_menu_confirm", soundPos, 0, false);
        return;
    }
    case 0x14: {
        FLASH_DBG(8, "IGM_BACK");

        glitch::core::vector3df soundPos = { 0.0f, 0.0f, 0.0f };
        if (!*g_00514678)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d, "../../src/IO/Audio/VoxSoundManager.h");
        (*g_00514678)->Play("sfx_dealer_int_wrong_answer", soundPos, 0, false);
        FlashManager::GetInstance()->PopMenu(false);
        return;
    }
    default:
        return;
    }
}

}

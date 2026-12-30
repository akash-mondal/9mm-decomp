#include "Menus/MainMenuHelpScrn.h"
#include "game/Application.h"
#include "game/CStrings.h"
#include "game/FlashButton.h"
#include "game/FlashManager.h"
#include "game/SEventInfo.h"
#include "game/VoxSoundManager.h"
#include "glitch/core/vector3d.h"
#include <cstdio>

extern void GXCharToChar(char *dst, const char *src, bool flag);
extern void fn_00443bc4(int level, char *fmt, ...); // FLASH_DBG thunk
#define FLASH_DBG fn_00443bc4

__attribute__((noinline, optnone)) static void PushInt(std::vector<int> &values, const int &value)
{
    values.push_back(value);
}

namespace Menus {

void MainMenuHelpScrn::DisplayHelpMessage(int page)
{
    if (m_unk_118.empty()) {
        m_unk_C4.SetVisible(false);
        m_unk_EC.SetVisible(false);
    }

    if (Application::GetInstance()->m_unk_88 == 7) {
        const char *textName = m_unk_EC.GetName();
        FlashManager::GetInstance()->SetTextScaled(textName, "", false, 0.98f);
    }

    std::string message("");
    char text[1024];
    for (std::vector<int>::size_type i = 0; i < m_unk_118[page].size(); ++i) {
        int stringId = m_unk_118[page][i];
        CStrings *strings = Application::GetInstance()->m_unk_44;
        GXCharToChar(text, strings->m_unk_0 + strings->m_unk_4[stringId], false);

        if (i == 0) {
            m_unk_C4.SetText(text, true);
        } else {
            FormatHelpString(text, page, i);
            message.append(text);
            message.append("\n");
        }
    }

    m_unk_EC.SetText(message.c_str(), true);
}

void MainMenuHelpScrn::HandleEvent(const SEventInfo &ev)
{
    if (!m_eventInfo.m_unk_4 && ev.m_unk_C == 2) {
        m_eventInfo = ev;
    }
    m_eventInfo.m_unk_4 = 0;

    if (ev.m_unk_C != 2) {
        return;
    }

    glitch::core::vector3df backSoundPos;
    glitch::core::vector3df forwardSoundPos;
    glitch::core::vector3df menuSoundPos;

    switch (ev.m_unk_20) {
    case 0x164: {
        GoBackward();
        FLASH_DBG(8, const_cast<char *>("BTN_HELP_ARROW_BACK, SCREEN %d"), m_unk_114);
        backSoundPos.X = 0.0f;
        backSoundPos.Y = 0.0f;
        backSoundPos.Z = 0.0f;
        if (!VoxSoundManager::Singleton) {
            std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d,
                        "../../src/IO/Audio/VoxSoundManager.h");
        }
        VoxSoundManager::Singleton->Play("sfx_menu_confirm", backSoundPos, 0, false);
        break;
    }
    case 0x165: {
        GoForward();
        FLASH_DBG(8, const_cast<char *>("BTN_HELP_ARROW_FRONT, SCREEN %d"), m_unk_114);
        forwardSoundPos.X = 0.0f;
        forwardSoundPos.Y = 0.0f;
        forwardSoundPos.Z = 0.0f;
        if (!VoxSoundManager::Singleton) {
            std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d,
                        "../../src/IO/Audio/VoxSoundManager.h");
        }
        VoxSoundManager::Singleton->Play("sfx_menu_confirm", forwardSoundPos, 0, false);
        break;
    }
    case 0x104: {
        FLASH_DBG(8, const_cast<char *>("BACK"));
        menuSoundPos.X = 0.0f;
        menuSoundPos.Y = 0.0f;
        menuSoundPos.Z = 0.0f;
        if (!VoxSoundManager::Singleton) {
            std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d,
                        "../../src/IO/Audio/VoxSoundManager.h");
        }
        VoxSoundManager::Singleton->Play("sfx_menu_back", menuSoundPos, 0, false);
        FlashManager::GetInstance()->PopMenu(false);
        break;
    }
    default:
        break;
    }
}

__attribute__((optnone))
MainMenuHelpScrn::MainMenuHelpScrn()
    : MenuState("MainMenuHelpScrn")
    , m_unk_C4("txt_help_title", false)
    , m_unk_EC("txt_help_content", true)
    , m_unk_114(0)
{
    PushInt(m_unk_90, 0x20);
    m_unk_5C.push_back(new FlashButton("btn_arrow_help_r", 0x165, 0, -1, false, false));
    m_unk_5C.push_back(new FlashButton("btn_arrow_help_l", 0x164, 0, -1, false, false));
    m_unk_5C.push_back(new FlashButton("btn_back", 0x104, "txt_back", 0x54, false, false));
    InitHelpMessages();
}

}

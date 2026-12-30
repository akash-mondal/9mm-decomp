#include "Menus/MainMenuCredits.h"
#include "game/Application.h"
#include "game/CGameSettings.h"
#include "game/CStrings.h"
#include "game/FlashButton.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"
#include "game/GS_FlashMainMenu.h"
#include "game/VoxSoundManager.h"
#include "game/gxStateStack.h"
#include "glitch/core/rect.h"
#include "glitch/core/vector3d.h"

extern "C" char __dso_handle = 0;

extern void fn_00443bc4(int level, const char *fmt, ...);
#define FLASH_DBG fn_00443bc4

extern FlashEventManager *fn_0019e8a7();
extern void GXCharToChar(char *, const char *, bool);
extern void itoa(int, char *);

namespace Menus {

void MainMenuCredits::RefreshTextPositions()
{
    float scrollPos = (m_unk_2A8 - static_cast<float>(m_unk_2A4)) + static_cast<float>(m_unk_2A0);
    if (scrollPos < 0.0f) {
        scrollPos += static_cast<float>(m_unk_EC);
    } else if (scrollPos > static_cast<float>(m_unk_EC)) {
        scrollPos -= static_cast<float>(m_unk_EC);
    }

    FlashManager *flash = FlashManager::GetInstance();
    int slot = 0;
    int textIndex = 0;
    for (int i = 1; i < m_unk_FC + 1; ++i) {
        if (slot >= m_unk_100) {
            return;
        }

        int lineY = m_unk_CC[i];
        int lineHeight = m_unk_D8[i];
        if (static_cast<float>(lineY + lineHeight) >= scrollPos &&
            static_cast<float>(lineY) <= scrollPos + static_cast<float>(m_unk_F0 * 2)) {
            if (m_unk_284[slot] != textIndex) {
                m_unk_284[slot] = textIndex;
                flash->SetText(m_fieldNames[slot], m_unk_2B8[textIndex].c_str(), false);
            }
            flash->SetVisible(m_fieldNames[slot], true, false);
            int screenY = static_cast<int>((static_cast<float>(lineY) - scrollPos) + static_cast<float>(m_unk_E4));
            flash->SetPosition(m_fieldNames[slot], m_unk_E8, screenY);
            ++slot;
        }
        ++textIndex;
    }

    while (slot < m_unk_100) {
        flash->SetVisible(m_fieldNames[slot], false, false);
        ++slot;
    }
}

void MainMenuCredits::HandleEvent(const SEventInfo &event)
{
    if (!m_eventInfo.m_unk_4 && event.m_unk_C == 2) {
        m_eventInfo = event;
    }

    if (event.m_unk_8 && event.m_unk_20 == 0x116) {
        FLASH_DBG(8, "CHEAT_3");
        ProcessInputCheats(3);
    }

    if (event.m_unk_C == 0) {
        if (event.m_unk_20 == 0x112) {
            if (!m_unk_29C) {
                m_unk_2A0 = event.m_unk_1C;
                m_unk_2A4 = event.m_unk_1C;
                m_unk_29C = true;
            } else {
                m_unk_2A4 = event.m_unk_1C;
                char buf[20];
                itoa(m_unk_2A4 - m_unk_2A0, buf);
                FLASH_DBG(8, buf);
            }
        }
    } else if (event.m_unk_C == 2) {
        if (event.m_unk_20 == 0x104) {
            glitch::core::vector3df soundPos = {0.0f, 0.0f, 0.0f};
            if (!VoxSoundManager::Singleton) {
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
                       "../../src/IO/Audio/VoxSoundManager.h");
            }
            VoxSoundManager::Singleton->Play("sfx_menu_back", soundPos, 0, false);
            FLASH_DBG(8, "BACK");
            FlashManager::GetInstance()->PopMenu(false);
        } else if (event.m_unk_20 == 0x112) {
            m_unk_29C = false;
            m_unk_2A8 += static_cast<float>(m_unk_2A0 - m_unk_2A4);
            m_unk_2A4 = 0;
            m_unk_2A0 = 0;
            if (m_unk_2A8 < 0.0f) {
                m_unk_2A8 += static_cast<float>(m_unk_EC);
            } else if (m_unk_2A8 > static_cast<float>(m_unk_EC)) {
                m_unk_2A8 -= static_cast<float>(m_unk_EC);
            }
        }
    }

    m_eventInfo.m_unk_4 = 0;
}

int MainMenuCredits::LoadTexts()
{
    char text[1024];
    char version[32];

    for (int id = m_unk_F4; id <= m_unk_F8; ++id) {
        if (id == 0x1ce || id == 0x1cf || id == 0x4a7) {
            bool isEng = (Application::GetInstance()->m_unk_88 == 1);
            CStrings *strings = Application::GetInstance()->m_unk_44;
            GXCharToChar(text, strings->m_unk_0 + strings->m_unk_4[id], isEng);
            m_unk_2B8.push_back(std::string(text));
        } else if (id != 0x1ff) {
            CStrings *strings = Application::GetInstance()->m_unk_44;
            GXCharToChar(text, strings->m_unk_0 + strings->m_unk_4[id], false);
            if (id == 0x1cb) {
                Application::GetInstance()->GetVersion(version);
                size_t len = std::strlen(text);
                text[len] = ' ';
                text[len + 1] = '\0';
                std::strcat(text, version);
                len = std::strlen(text);
                text[len] = 'k';
                text[len + 1] = '\0';
            }
            m_unk_2B8.push_back(std::string(text));
        }
    }

    return 0;
}

void MainMenuCredits::GotFocus()
{
    MenuState::GotFocus();

    FlashManager *flash = FlashManager::GetInstance();
    GS_FlashMainMenu *mainMenu =
        static_cast<GS_FlashMainMenu *>(Application::GetInstance()->m_gxStateStack.CurrentState());
    mainMenu->StopUpdateAndRender();

    m_unk_2A8 = 0.0f;
    m_unk_29C = false;

    for (int i = 0; i < m_unk_100; ++i) {
        flash->SetVisible(m_fieldNames[i], false, false);
        m_unk_284[i] = -1;
    }

    flash->SetVisible("mc_lines", false, false);
    flash->SetVisible("mc_eagle", false, false);
    flash->SetVisible("mc_circle", false, false);

    m_unk_2B8.clear();
    LoadTexts();
    CalculateTextParameters();

    bool isKorean = (Application::GetInstance()->m_unk_88 == 6);
    FlashManager *flash2 = FlashManager::GetInstance();
    flash2->SetVisible("korean_ratings", isKorean, false);
    flash2->SetVisible("grb_credits", false, false);
    flash2->SetVisible("grb_credits1", false, false);
    flash2->SetVisible("grb_credits2", false, false);

    m_unk_C8 = static_cast<int>(static_cast<float>(m_unk_C8) * flash2->m_unk_B8);
    fn_0019e8a7()->SetHandler(this);
}

}

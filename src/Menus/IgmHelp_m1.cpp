#include "Menus/IgmHelp.h"
#include "game/Application.h"
#include "game/CStrings.h"
#include "game/FlashButton.h"
#include "game/FlashManager.h"
#include "game/VoxSoundManager.h"
#include "gameswf/edit_text_character.h"
#include "glitch/core/vector3d.h"

void FLASH_DBG(int, char *, ...);
void GXCharToChar(char *, const char *, bool);

template <typename T>
static __attribute__((always_inline)) inline void PushBack(std::vector<T> &vector, const T &value)
{
    void (std::vector<T>::* volatile pushBack)(const T &) = &std::vector<T>::push_back;
    (vector.*pushBack)(value);
}

namespace Menus {

void IgmHelp::DisplayHelpMessage(int page)
{
    if (m_unk_118.empty()) {
        m_unk_C4.SetVisible(false);
        m_unk_EC.SetVisible(false);
    }

    std::string message("");
    for (unsigned int i = 0; i < m_unk_118[page].size(); ++i) {
        int stringId = m_unk_118[page][i];
        Application *app = Application::GetInstance();
        CStrings *strings = app->m_unk_44;
        const char *rawText = reinterpret_cast<const char *>(strings->m_unk_0) +
                              reinterpret_cast<const int *>(strings->m_unk_4)[stringId];
        char text[1024];
        GXCharToChar(text, rawText, false);

        if (i == 0) {
            bool useHtml = Application::GetInstance()->m_unk_88 == 9;
            m_unk_C4.SetText(text, false, useHtml);
        } else {
            FormatHelpString(text, page, i);
            message.append(text);
            message.append("\n");
        }
    }

    if (Application::GetInstance()->m_unk_88 == 7) {
        const char *textName = m_unk_EC.GetName();
        gameswf::edit_text_character *editText =
            FlashManager::GetInstance()->FindEditTextChar(textName);
        if (editText != 0) {
            static float textHeight = editText->m_unk_194;
            if (page == 5 || page == 0x14) {
                editText->m_unk_194 = textHeight * 0.9f;
            } else {
                editText->m_unk_194 = textHeight;
            }
        }
    }

    bool useHtml = Application::GetInstance()->m_unk_88 == 9;
    const char *textName = m_unk_EC.GetName();
    FlashManager::GetInstance()->SetText(textName, message.c_str(), false, useHtml);
}

int IgmHelp::HandleEvent(const SEventInfo &event)
{
    int previousState = m_eventInfo.m_unk_4;
    if (previousState == 0 && event.m_unk_C == 2) {
        m_eventInfo = event;
    }
    m_eventInfo.m_unk_4 = 0;

    if (event.m_unk_C != 2) {
        return previousState;
    }

    switch (event.m_unk_20) {
    case 0x65: {
        GoBackward();
        FLASH_DBG(8, "IGM_HELP_LEFT, SCREEN %d", m_unk_114);
        glitch::core::vector3df soundPos = {0.0f, 0.0f, 0.0f};
        if (VoxSoundManager::Singleton == 0) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
                   "../../src/IO/Audio/VoxSoundManager.h");
        }
        return VoxSoundManager::Singleton->Play("sfx_tap_continue", soundPos, 0, false);
    }
    case 0x66: {
        GoForward();
        FLASH_DBG(8, "IGM_HELP_RIGHT, SCREEN %d", m_unk_114);
        glitch::core::vector3df soundPos = {0.0f, 0.0f, 0.0f};
        if (VoxSoundManager::Singleton == 0) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
                   "../../src/IO/Audio/VoxSoundManager.h");
        }
        return VoxSoundManager::Singleton->Play("sfx_tap_continue", soundPos, 0, false);
    }
    case 0x14: {
        FLASH_DBG(8, "BACK");
        glitch::core::vector3df soundPos = {0.0f, 0.0f, 0.0f};
        if (VoxSoundManager::Singleton == 0) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
                   "../../src/IO/Audio/VoxSoundManager.h");
        }
        VoxSoundManager::Singleton->Play("sfx_dealer_int_wrong_answer", soundPos, 0, false);
        FlashManager::GetInstance()->PopMenu(false);
        return 0;
    }
    default:
        return event.m_unk_20;
    }
}

IgmHelp::IgmHelp()
    : MenuState("IgmHelp")
    , m_unk_C4("txt_helpscreen_smalltitle", false)
    , m_unk_EC("txt_helpscreen_content", true)
    , m_unk_114(0)
{
    PushBack(m_unk_90, 0x1f);
    PushBack<FlashEventableObject *>(m_unk_5C, new FlashButton("btn_arrow_helpscreen_r", 0x66, 0, -1, false, false));
    PushBack<FlashEventableObject *>(m_unk_5C, new FlashButton("btn_arrow_helpscreen_l", 0x65, 0, -1, false, false));
    PushBack<FlashEventableObject *>(m_unk_5C, new FlashButton("btn_igmback", 0x14, "txt_back", 0x54, false, false));
    InitHelpMessages();
}

}

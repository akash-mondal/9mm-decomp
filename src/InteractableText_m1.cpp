#include "game/InteractableText.h"
#include "game/Application.h"
#include "game/CStrings.h"
#include "game/FlashManager.h"

void GXCharToChar(char *, const char *, bool);

void InteractableText::SetText(const char *text, bool isBottom, bool /*unused*/)
{
    Application *app = Application::GetInstance();
    CStrings *strings = Application::GetInstance()->m_unk_44;
    char title[1024];
    GXCharToChar(title, strings->m_unk_0 + strings->m_unk_4[0xb9c / 4], false);
    FlashManager::GetInstance()->SetText("txt_hint_title", title, true);

    if (isBottom) {
        FlashManager::GetInstance()->SetText(m_unk_24.c_str(), "", true);
        FlashManager::GetInstance()->SetText(m_unk_28.c_str(), text, true);
    } else {
        if (app->m_unk_88 == 9) {
            FlashManager::GetInstance()->SetTextScaled(m_unk_24.c_str(), text, true, 0.9f);
        } else {
            FlashManager::GetInstance()->SetText(m_unk_24.c_str(), text, true);
        }
        FlashManager::GetInstance()->SetText(m_unk_28.c_str(), "", true);
    }
}

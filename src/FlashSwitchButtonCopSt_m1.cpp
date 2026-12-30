#include "game/FlashSwitchButtonCopSt.h"
#include "game/Application.h"
#include "game/CStrings.h"
#include "game/FlashManager.h"

extern void GXCharToChar(char *, const char *, bool);

int FlashSwitchButtonCopSt::SetSwitcherText(bool isOn)
{
    int labelId = isOn ? m_unk_34 : m_unk_38;
    m_unk_10 = !isOn;

    std::string text;
    char buf[1024];

    CStrings *s1 = Application::GetInstance()->m_unk_44;
    GXCharToChar(buf, s1->m_unk_0 + s1->m_unk_4[labelId], true);
    text = buf;

    if (m_unk_3C) {
        int stateId = isOn ? 0x271 : 0x272;
        CStrings *s2 = Application::GetInstance()->m_unk_44;
        GXCharToChar(buf, s2->m_unk_0 + s2->m_unk_4[stateId], true);
        const char *sep = (Application::GetInstance()->m_unk_88 == 1) ? " : " : ": ";
        text += sep;
        text += buf;
    }

    bool flag = (Application::GetInstance()->m_unk_88 == 9);
    FlashManager::GetInstance()->SetText(m_unk_30.c_str(), text.c_str(), false, flag);
    return 0;
}

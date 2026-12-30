#include "game/FlashMultiTextButton.h"
#include "game/Application.h"
#include "game/CStrings.h"

void GXCharToChar(char *, const char *, bool);

void FlashMultiTextButton::UpdateButton(bool active)
{
    if (active) {
        if (!m_unk_94.empty() && m_unk_90 >= 0 &&
            m_unk_90 < static_cast<int>(m_unk_94.size())) {
            for (int i = 0; i < static_cast<int>(m_unk_94.size()); ++i) {
                if (m_unk_90 == i) {
                    m_unk_74 = m_unk_94[i];
                    int stringId = m_unk_94[i];

                    CStrings *strings = Application::GetInstance()->m_unk_44;
                    char text[1024];
                    GXCharToChar(text, strings->m_unk_0 + strings->m_unk_4[stringId], false);
                    m_unk_3C.SetText(text, true);
                }
            }
        }
    } else if (m_unk_90 != m_contentIndex) {
        if (!m_unk_94.empty() && m_unk_90 >= 0 &&
            static_cast<unsigned int>(m_unk_90) < m_unk_94.size()) {
            m_unk_74 = m_unk_94[m_unk_90];
            int stringId = m_unk_94[m_unk_90];

            CStrings *strings = Application::GetInstance()->m_unk_44;
            char text[1024];
            GXCharToChar(text, strings->m_unk_0 + strings->m_unk_4[stringId], false);
            m_unk_3C.SetText(text, true);
            m_contentIndex = m_unk_90;
        }
    }
}

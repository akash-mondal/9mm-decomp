#include "game/FlashMultiTextButton.h"
#include "game/Application.h"
#include "game/CStrings.h"

void GXCharToChar(char *, const char *, bool);

FlashMultiTextButton::~FlashMultiTextButton()
{
}

FlashMultiTextButton::FlashMultiTextButton(const char *name, int frame, std::string text,
                                           std::vector<int> &ids, int initialIndex, bool flag)
    : FlashButton(name, frame, text.c_str(), -1, flag, false),
      m_unk_7C(0),
      m_unk_80(0),
      m_unk_84(0),
      m_unk_88(0),
      m_unk_94(ids)
{
    m_unk_90 = initialIndex;
    m_contentIndex = initialIndex;
    UpdateButton(true);
    m_unk_C = 0x10;
}

void FlashMultiTextButton::LocalizeButton()
{
    if (m_unk_74 == -1 || !m_unk_3C.initialized())
        return;

    Application *app = Application::GetInstance();
    CStrings *strings = app->m_unk_44;
    char text[512];
    GXCharToChar(text, strings->m_unk_0 + strings->m_unk_4[m_unk_74], false);
    m_unk_3C.SetText(text, false, app->m_unk_88 == 9);
}

void FlashMultiTextButton::GoForward()
{
    m_unk_A0 = true;
    if (m_unk_94.empty())
        return;

    const int current = m_unk_90;
    if (current >= 0 && static_cast<unsigned int>(current) < m_unk_94.size() - 1) {
        ++m_unk_90;
    } else if (m_unk_90 == m_unk_94.size() - 1) {
        m_unk_90 = 0;
    } else {
        return;
    }
    UpdateButton(false);
}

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

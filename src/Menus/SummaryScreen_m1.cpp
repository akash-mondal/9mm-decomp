#include "Menus/SummaryScreen.h"
#include "game/Application.h"
#include "game/CStrings.h"
#include "game/FlashButton.h"
#include "game/FlashCharacter.h"
#include "game/VoxSoundManager.h"

extern void GXCharToChar(char *dst, const char *src, bool flag);

namespace {

struct AchievementData {
    int m_unk_0;
    int m_titleStringId;
    int m_descriptionStringId;
};

extern AchievementData achievementsData[40];

}

namespace Menus {

SummaryScreen::~SummaryScreen()
{
    for (int i = 0; i < 4; ++i)
    {
        if (m_unk_3E4[i] != 0)
        {
            delete m_unk_3E4[i];
        }
    }
}

void SummaryScreen::ShowAchievements()
{
    int start = m_unk_3C0 * 4 - 4;
    int end = m_unk_3C0 * 4 - 1;
    int count = static_cast<int>(m_unk_3CC.size());
    if (static_cast<unsigned int>(end) >= static_cast<unsigned int>(count))
        end = count - 1;

    for (int i = 0; i < 38; ++i)
    {
        m_unk_3D8[i]->SetVisible(false);
        m_unk_3D8[i]->SetEnable(false);
        m_unk_3D8[i]->SetPos(-1000, -1000);
    }

    int slot = 0;
    for (int i = start; i <= end; ++i)
    {
        int x = 0;
        int y = 0;
        m_unk_3E4[slot]->GetPosition(x, y);
        m_unk_3D8[m_unk_3CC[i]]->SetPos(x, y, true);
        m_unk_3D8[m_unk_3CC[i]]->SetVisible(true);
        m_unk_3D8[m_unk_3CC[i]]->SetEnable(true);
        ++slot;
    }

    m_unk_364.SetText("", true);

    char buf[128];
    const char *descText;
    if (m_unk_3CC.empty())
    {
        descText = "";
    }
    else
    {
        CStrings *strings = Application::GetInstance()->m_unk_44;
        const char *raw = reinterpret_cast<const char *>(strings->m_unk_0) +
                          reinterpret_cast<const int *>(strings->m_unk_4)[1303];
        GXCharToChar(buf, raw, false);
        descText = buf;
    }
    m_unk_38C.SetText(descText, true);
}

__attribute__((optnone)) void SummaryScreen::FocusAchievement(int index)
{
    int x;
    int y;

    if (index < 0 || index >= static_cast<int>(m_unk_3CC.size())) {
        return;
    }

    int achievement = m_unk_3CC[index];
    const AchievementData &data = achievementsData[achievement];

    char text[128];
    CStrings *strings = Application::GetInstance()->m_unk_44;
    GXCharToChar(text, strings->m_unk_0 + strings->m_unk_4[data.m_titleStringId], false);
    m_unk_364.SetText(text, false);

    strings = Application::GetInstance()->m_unk_44;
    GXCharToChar(text, strings->m_unk_0 + strings->m_unk_4[data.m_descriptionStringId], false);
    m_unk_38C.SetText(text, false);

    if (m_unk_3C8 != achievement) {
        glitch::core::vector3df soundPos = {0.0f, 0.0f, 0.0f};
        if (VoxSoundManager::Singleton == 0) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
                   "../../src/IO/Audio/VoxSoundManager.h");
        }
        VoxSoundManager::Singleton->Play("sfx_tap_continue", soundPos, 0, false);
    }
    m_unk_3C8 = achievement;

    m_unk_3E4[m_unk_418]->GetPosition(x, y);
    m_unk_420->SetVisible(true);
    m_unk_420->SetPosition(x, y);
}

}

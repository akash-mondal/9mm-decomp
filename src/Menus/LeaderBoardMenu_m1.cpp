#include "Menus/LeaderBoardMenu.h"
#include "game/Application.h"
#include "game/CStrings.h"
#include "game/COnline.h"
#include "game/FlashButton.h"
#include "game/FlashCharacter.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"
#include "game/FlashMultiTextButton.h"
#include "game/FlashRankTable.h"
#include "game/VoxSoundManager.h"
#include "game/XPlayerManager.h"
#include "game/XPlayerLeaderBoard.h"
#include "glitch/core/vector3d.h"

void FLASH_DBG(int, char *, ...);
void GXCharToChar(char *, const char *, bool);

extern "C" FlashEventManager *fn_0014df1d();

namespace Menus {

__attribute__((optnone)) void LeaderBoardMenu::LocalizePage()
{
    char text[1024];
    float scale;
    if (Application::GetInstance()->m_unk_88 == 5 || Application::GetInstance()->m_unk_88 == 6) {
        scale = 0.8f;
    } else if (Application::GetInstance()->m_unk_88 == 9) {
        scale = 0.7f;
    } else if (Application::GetInstance()->m_unk_88 == 3) {
        scale = 0.9f;
    } else {
        scale = 1.0f;
    }

    CStrings *strings = Application::GetInstance()->m_unk_44;
    GXCharToChar(text, strings->m_unk_0 + strings->m_unk_4[0x984 / 4], false);
    FlashManager::GetInstance()->SetTextScaled("txt_leaderboard_title", text, false, scale);
    FlashManager::GetInstance()->SetVisible("title_leaderboard_title", true, false);

    strings = Application::GetInstance()->m_unk_44;
    GXCharToChar(text, strings->m_unk_0 + strings->m_unk_4[0xbc8 / 4], false);
    FlashManager::GetInstance()->SetTextScaled("txt_title_pos", text, false, scale);
    FlashManager::GetInstance()->SetVisible("txt_title_pos", true, false);

    strings = Application::GetInstance()->m_unk_44;
    GXCharToChar(text, strings->m_unk_0 + strings->m_unk_4[0xbcc / 4], false);
    FlashManager::GetInstance()->SetTextScaled("txt_title_name", text, false, scale);
    FlashManager::GetInstance()->SetVisible("txt_title_name", true, false);

    float correction = 1.0f;
    if (Application::GetInstance()->m_unk_88 == 3) {
        strings = Application::GetInstance()->m_unk_44;
        GXCharToChar(text, strings->m_unk_0 + strings->m_unk_4[0xbd8 / 4], false);
        correction = -20.0f;
    } else {
        strings = Application::GetInstance()->m_unk_44;
        GXCharToChar(text, strings->m_unk_0 + strings->m_unk_4[0xbd8 / 4], false);
        correction = 1.0f;
    }
    FlashManager::GetInstance()->SetTextWithCorrection("txt_title_level", text, false, correction, scale);
    FlashManager::GetInstance()->SetVisible("txt_title_level", true, false);

    strings = Application::GetInstance()->m_unk_44;
    GXCharToChar(text, strings->m_unk_0 + strings->m_unk_4[0xbdc / 4], false);
    FlashManager::GetInstance()->SetTextScaled("txt_title_kills", text, false, scale);
    FlashManager::GetInstance()->SetVisible("txt_title_kills", true, false);

    strings = Application::GetInstance()->m_unk_44;
    GXCharToChar(text, strings->m_unk_0 + strings->m_unk_4[0xbe0 / 4], false);
    FlashManager::GetInstance()->SetTextScaled("txt_title_deaths", text, false, scale);
    FlashManager::GetInstance()->SetVisible("txt_title_deaths", true, false);

    strings = Application::GetInstance()->m_unk_44;
    GXCharToChar(text, strings->m_unk_0 + strings->m_unk_4[0x97c / 4], false);
    FlashManager::GetInstance()->SetTextScaled("txt_title_kd", text, false, scale);
    FlashManager::GetInstance()->SetVisible("txt_title_kd", true, false);

    strings = Application::GetInstance()->m_unk_44;
    GXCharToChar(text, strings->m_unk_0 + strings->m_unk_4[0xca4 / 4], false);
    FlashManager::GetInstance()->SetTextScaled("txt_title_matches", text, false, scale);
    FlashManager::GetInstance()->SetVisible("txt_title_matches", true, false);

    strings = Application::GetInstance()->m_unk_44;
    GXCharToChar(text, strings->m_unk_0 + strings->m_unk_4[0xbe4 / 4], false);
    FlashManager::GetInstance()->SetTextScaled("txt_title_xp", text, false, scale);
    FlashManager::GetInstance()->SetVisible("txt_title_xp", true, false);
}

__attribute__((optnone)) void LeaderBoardMenu::GotFocus()
{
    MenuState::GotFocus();
    m_flashRankTable->ClearTable(10, 8);

    for (int index = 0; index < static_cast<int>(m_unk_C8.size()); ++index)
        m_unk_C8[index].SetVisible(false);

    LocalizePage();
    m_unk_C1 = false;

    if (m_unk_C4 == 0) {
        if (!XPlayerManager::Singleton)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 201,
                   "../../src/IO/Network/XPlayerManager/XPlayerManager.h");
        static_cast<XPlayerLeaderBoard *>(XPlayerManager::Singleton->m_online->m_unk_4)
            ->SendGetRankingTop(10, 0, 0);
    } else if (m_unk_C4 == 1) {
        if (!XPlayerManager::Singleton)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 201,
                   "../../src/IO/Network/XPlayerManager/XPlayerManager.h");
        static_cast<XPlayerLeaderBoard *>(XPlayerManager::Singleton->m_online->m_unk_4)
            ->SendGetRankingAround(9, 0);
    }

    FlashEventableObject *object = fn_0014df1d()->GetObject(0x1d3);
    object->SetState(1);
    m_unk_D8 = false;

    for (unsigned int index = 0; index < m_unk_5C.size(); ++index) {
        if (m_unk_5C[index]->m_unk_C == 0xd)
            fn_0014df1d()->Remove(m_unk_5C[index]);
        fn_0014df1d()->Add(m_unk_5C[index]);
    }

    fn_0014df1d()->SetHandler(this);
}

__attribute__((optnone)) void LeaderBoardMenu::HandleEvent(const SEventInfo &event)
{
    if (m_eventInfo.m_unk_4 == 0 && event.m_unk_C == 2)
        m_eventInfo = event;

    m_eventInfo.m_unk_4 = 0;

    if (event.m_unk_C != 2)
        return;

    if (event.m_unk_20 == 0x104) {
        glitch::core::vector3df soundPos = {0.0f, 0.0f, 0.0f};
        if (!VoxSoundManager::Singleton)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
                   "../../src/IO/Audio/VoxSoundManager.h");
        VoxSoundManager::Singleton->Play("sfx_menu_back", soundPos, 0, false);
        FLASH_DBG(8, "BACK");
        FlashManager::GetInstance()->PopMenu(false);
        return;
    }

    if (event.m_unk_20 == 0x1d3) {
        glitch::core::vector3df soundPos = {0.0f, 0.0f, 0.0f};
        if (!VoxSoundManager::Singleton)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
                   "../../src/IO/Audio/VoxSoundManager.h");
        VoxSoundManager::Singleton->Play("sfx_menu_confirm", soundPos, 0, false);

        FlashMultiTextButton *button = static_cast<FlashMultiTextButton *>(
            fn_0014df1d()->GetObject(event.m_unk_20));
        button->GoForward();
        button->SetState(1);
        m_unk_D8 = false;
        m_unk_C4 = button->GetContentIndex();

        if (m_unk_C4 == 0) {
            if (!XPlayerManager::Singleton)
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 201,
                       "../../src/IO/Network/XPlayerManager/XPlayerManager.h");
            static_cast<XPlayerLeaderBoard *>(XPlayerManager::Singleton->m_online->m_unk_4)
                ->SendGetRankingTop(10, 0, 0);
        } else if (m_unk_C4 == 1) {
            if (!XPlayerManager::Singleton)
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 201,
                       "../../src/IO/Network/XPlayerManager/XPlayerManager.h");
            static_cast<XPlayerLeaderBoard *>(XPlayerManager::Singleton->m_online->m_unk_4)
                ->SendGetRankingAround(9, 0);
        }

        m_flashRankTable->ClearTable(10, 8);

        for (unsigned int index = 0; index < m_unk_C8.size(); ++index)
            m_unk_C8[index].SetVisible(false);

        FLASH_DBG(8, "MP_ONLINE_MYSTATS ");
    }
}

__attribute__((optnone)) LeaderBoardMenu::LeaderBoardMenu()
    : MenuState("LeaderBoardMenu"), m_unk_C1(false), m_unk_C4(0)
{
    m_unk_90.push_back(11);

    FlashButton *backButton = new FlashButton("btn_back", 0x104, "txt_back", 0x54, false, false);
    m_unk_5C.push_back(backButton);

    FlashRankTable *rankTable = new FlashRankTable("tlb", 0x1a8, 10, true);
    m_flashRankTable = rankTable;
    m_unk_5C.push_back(rankTable);

    std::vector<int> ids;
    ids.push_back(0x4e9);
    ids.push_back(0x326);

    FlashMultiTextButton *statsButton = new FlashMultiTextButton(
        "btn_mystats", 0x1d3, std::string("txt_mystats"), ids, m_unk_C4, true);
    m_unk_5C.push_back(statsButton);

    for (int rank = 1; rank <= 10; ++rank) {
        std::string name = "mc_selection" + m_flashRankTable->IntToString(rank);
        m_unk_C8.push_back(FlashCharacter(name.c_str(), false));
    }

    for (unsigned int index = 0; index < m_unk_C8.size(); ++index)
        m_unk_C8[index].SetVisible(false);
}

}

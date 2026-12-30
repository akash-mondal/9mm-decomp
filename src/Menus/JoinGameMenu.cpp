#include "glitch/ps/PSConstants.h"
#include "Menus/JoinGameMenu.h"
#include "Menus/MainMenuConfirm.h"
#include "game/Application.h"
#include "game/CGameSettings.h"
#include "game/CStrings.h"
#include "game/Comms.h"
#include "game/DeviceDetails.h"
#include "game/FlashButton.h"
#include "game/FlashEventManager.h"
#include "game/FlashJoinGameTable.h"
#include "game/FlashManager.h"
#include "game/GS_Loading.h"
#include "game/GamePacket.h"
#include "game/MpManager.h"
#include "game/VoxSoundManager.h"
#include "game/gxStateStack.h"
#include "glitch/core/vector3d.h"
#include <cstdio>
#include <cstring>

void FLASH_DBG(int, char *, ...);
void GXCharToChar(char *, const char *, bool);
int S_GetTime();
struct SLevelInfoMP
{
    const char *m_mapPath;
    int m_unk_4;
    int m_nameId;
};
const SLevelInfoMP *GetLevelInfoMP(int);
enum
{
    GAMES_PER_PAGE = 6,
    MAX_DEVICES = 30,
    SEARCH_TIME = 4000,
    CONNECT_TIME = 5000,

    EVENT_CLICK = 2,

    BUTTON_BACK = 260,
    BUTTON_REFRESH = 454,
    BUTTON_PAGE_LEFT = 455,
    BUTTON_PAGE_RIGHT = 456,
    TABLE_GAMES = 476,
    BUTTON_JOIN = 478,

    MESSAGE_SERVER_FULL = 2,
    MESSAGE_QUIT = 9,
    MESSAGE_GAME_INFO = 14,
    MESSAGE_PLAYER_INFO = 15,

    STATE_START = 1,
    STATE_SEARCH = 2,
    STATE_CONNECT = 3,
    STATE_WAIT_FOR_GAME = 4,
    STATE_LOAD = 5,
    STATE_FAILED = 6
};
static const char *GetString(int id)
{
    CStrings *strings = Application::GetInstance()->m_unk_44;
    return strings->m_unk_0 + strings->m_unk_4[id];
}
static FlashEventManager *GetFlashEventManager()
{
    return FlashManager::GetInstance()->GetEvManager();
}

namespace Menus {
void JoinGameMenu::HandleEvent(const SEventInfo &event)
{
    if (m_eventInfo.m_unk_4 == 0 && event.m_unk_C == EVENT_CLICK)
        m_eventInfo = event;
    m_eventInfo.m_unk_4 = 0;

    if (event.m_unk_C != EVENT_CLICK)
        return;

    switch (event.m_unk_20)
    {
    case BUTTON_PAGE_LEFT:
        --m_unk_340;
        ShowTablePage();
        FLASH_DBG(8, "MP_ONLINE_ARROW_LEFT SHOW PAGE %d", m_unk_340);
        GetFlashEventManager()->GetObject(event.m_unk_20)->SetState(0);
        break;
    case BUTTON_PAGE_RIGHT:
        ++m_unk_340;
        ShowTablePage();
        FLASH_DBG(8, "MP_ONLINE_ARROW_RIGHT SHOW PAGE %d", m_unk_340);
        GetFlashEventManager()->GetObject(event.m_unk_20)->SetState(0);
        break;
    case TABLE_GAMES:
    {
        FlashJoinGameTable *table = static_cast<FlashJoinGameTable *>(GetFlashEventManager()->GetObject(TABLE_GAMES));
        table->SetTableTouched(event.m_unk_18, event.m_unk_1C);
        m_unk_344 = GetSelectedGame();
        if (m_unk_344 > -1)
            m_unk_5C[m_unk_348]->SetState(0);
        FLASH_DBG(8, "MP_TABLE_JOIN CHOSEN GAME INDEX IS %d", m_unk_344);
        break;
    }
    case BUTTON_REFRESH:
        if ((int)m_unk_D0 > STATE_SEARCH)
            break;
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        if (m_unk_330 + SEARCH_TIME < S_GetTime())
        {
            MpManager::GetInstance()->GetComms()->ClearDevicesList();
            MpManager::GetInstance()->GetComms()->ResetDiscover();
            HandleIncomingMessage(true);
            m_unk_334 = false;
            m_unk_330 = S_GetTime();
        }
        m_flashJoinGameTable->ResetTable();
        FlashManager::GetInstance()->SetVisible("txt_pages", false, false);
        GetFlashEventManager()->GetObject(BUTTON_PAGE_LEFT)->SetState(4);
        GetFlashEventManager()->GetObject(BUTTON_PAGE_RIGHT)->SetState(4);
        m_unk_33C = 0;
        m_unk_340 = 0;
        GetFlashEventManager()->GetObject(event.m_unk_20)->SetState(1);
        FLASH_DBG(8, "MP_REFRESH");
        break;
    case BUTTON_JOIN:
    {
        FlashEventableObject *button = GetFlashEventManager()->GetObject(BUTTON_JOIN);
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm_level", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FLASH_DBG(8, "MP_JOIN_CONF");
        if (m_unk_C4.size() != 0 && GetSelectedGame() != -1)
        {
            button->SetState(1);
            m_unk_D0 = STATE_CONNECT;
        }
        else
        {
            button->SetState(0);
        }
        break;
    }
    case BUTTON_BACK:
        VoxSoundManager::GetInstance()->Play("sfx_menu_back", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        MpManager::GetInstance()->MP_EndCommunication();
        FlashManager::GetInstance()->PopMenu(false);
        FLASH_DBG(8, "BACK");
        break;
    }
}
}

namespace Menus {
void JoinGameMenu::Update()
{
    MenuState::Update();
    if (m_unk_344 == -1)
        m_unk_5C[m_unk_348]->SetState(1);
    UpdateInternalState();
}
}

namespace Menus {
void JoinGameMenu::UpdateInternalState()
{
    switch (m_unk_D0)
    {
    case STATE_START:
        m_unk_334 = false;
        m_unk_335 = false;
        m_unk_336 = false;
        MpManager::GetInstance()->MP_ResetGameDetails();
        MpManager::GetInstance()->MP_StartClient(true);
        m_unk_330 = S_GetTime();
        m_unk_D0 = STATE_SEARCH;
        break;
    case STATE_SEARCH:
        if (m_unk_334)
            break;
        m_flashCharacter.SetVisible(true);
        m_unk_C4.clear();
        for (int i = 0; i < MAX_DEVICES; ++i)
        {
            const DeviceDetails *details = MpManager::GetInstance()->GetComms()->m_unk_5C[i];
            if (details != NULL && details->m_unk_14_text[2] > details->m_unk_14_text[1])
                m_unk_C4.push_back(*details);
        }
        if (m_unk_330 + SEARCH_TIME <= S_GetTime())
        {
            DeterminePageCount();
            ShowTablePage();
            m_unk_334 = true;
            m_flashCharacter.SetVisible(false);
            if (GetFlashEventManager()->GetObject(BUTTON_REFRESH))
                GetFlashEventManager()->GetObject(BUTTON_REFRESH)->SetState(0);
        }
        break;
    case STATE_CONNECT:
    {
        int game = GetRealGameIndex();
        if (game != -1)
        {
            if (!MpManager::GetInstance()->GetComms()->m_unk_5C[game])
                printf("assert %s failed(%d) %s\n", "dd", 0x1af,
                       "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Game/Menu/Multiplayer/JoinGameMenu.cpp");
            if (MpManager::GetInstance()->GetComms()->ConnectToServer_LocalWiFi(game))
            {
                m_unk_D0 = STATE_WAIT_FOR_GAME;
                m_unk_374 = S_GetTime();
                break;
            }
        }
        m_unk_D0 = STATE_FAILED;
        break;
    }
    case STATE_WAIT_FOR_GAME:
        if (m_unk_335 && m_unk_336)
            m_unk_D0 = STATE_LOAD;
        else if (!MpManager::GetInstance()->GetComms() || !MpManager::GetInstance()->GetComms()->m_unk_4 || !MpManager::GetInstance()->GetComms()->IsConnected()
                 || (!(m_unk_335 && m_unk_336) && S_GetTime() - m_unk_374 > CONNECT_TIME))
            m_unk_D0 = STATE_FAILED;
        else
            HandleIncomingMessage(false);
        break;
    case STATE_LOAD:
    {
        MpManager::GetInstance()->GetComms()->m_unk_4 = 3;
        GS_Loading *loading = new GS_Loading();
        loading->m_unk_18 = GetLevelInfoMP(MpManager::GetInstance()->m_unk_8)->m_mapPath;
        Application::GetInstance()->m_gxStateStack.ClearStateStack();
        Application::GetInstance()->m_gxStateStack.PushState(loading);
        break;
    }
    case STATE_FAILED:
        FlashManager::GetInstance()->PushMenu("MainMenuConfirm", false);
        FlashManager::GetInstance()->ConfirmForActionMainMenu()->SetConfirmActionType(20);
        FlashManager::GetInstance()->ConfirmForActionMainMenu()->ShowConfirmText();
        break;
    }
}
}

namespace Menus {
void JoinGameMenu::ShowTablePage()
{
    if (m_unk_33C <= 0)
    {
        m_flashJoinGameTable->ResetTable();
    }
    else
    {
        if (m_unk_340 >= m_unk_33C)
            m_unk_340 = 0;
        else if (m_unk_340 < 0)
            m_unk_340 = m_unk_33C - 1;

        m_flashJoinGameTable->ResetTable();
        int first = m_unk_340 * GAMES_PER_PAGE;
        if (first < m_unk_C4.size())
        {
            for (int i = first; i < first + GAMES_PER_PAGE; ++i)
            {
                if (i >= m_unk_C4.size())
                    break;
                const DeviceDetails &game = m_unk_C4[i];
                PrepParamsForJoinTable(reinterpret_cast<const char *>(&game), game.m_unk_14_text[0], game.m_unk_14_text[1], game.m_unk_14_text[2], game.m_unk_14_text[6]);
            }
        }
    }

    char pageText[128];
    GXCharToChar(pageText, GetString(1039), false);
    char ofText[128];
    GXCharToChar(ofText, GetString(1038), false);
    int page = m_unk_340 + 1;
    int pageCount = m_unk_33C;
    if (pageCount > 0)
    {
        std::string text(pageText);
        text += " ";
        text += m_flashJoinGameTable->IntToString(page);
        text += " ";
        text += ofText;
        text += " ";
        text += m_flashJoinGameTable->IntToString(pageCount);
        FlashManager::GetInstance()->SetText("txt_pages", text.c_str(), false);
        FlashManager::GetInstance()->SetVisible("txt_pages", true, false);
    }
    else
    {
        FlashManager::GetInstance()->SetVisible("txt_pages", false, false);
    }

    m_unk_344 = GetSelectedGame();
}
}

namespace Menus {
void JoinGameMenu::PrepParamsForJoinTable(const char *hostName, int level, int players, int maxPlayers, int gameType)
{
    std::string host;
    std::string map;
    std::string type;
    char text[1024];

    host = hostName;
    GXCharToChar(text, GetString(GetLevelInfoMP(level)->m_nameId), false);
    map = text;
    if (gameType == 1)
    {
        GXCharToChar(text, GetString(606), false);
        type = text;
    }
    else if (gameType == 2)
    {
        GXCharToChar(text, GetString(605), false);
        type = text;
    }
    else
    {
        type = "TMP";
    }
    m_flashJoinGameTable->AddTableVisibleRow(host, map, players, maxPlayers, type);
}
}

namespace Menus {
void JoinGameMenu::HandleIncomingMessage(bool discard)
{
    unsigned int size;
    unsigned char device;
    unsigned char *data;
    while ((data = reinterpret_cast<unsigned char *>(MpManager::GetInstance()->GetComms()->RecvData(size, device))) != NULL)
    {
        GamePacket *packet = new GamePacket(data, size);
        unsigned char message = packet->getByte();
        if (discard)
            return;

        switch (message)
        {
        case MESSAGE_GAME_INFO:
            MpManager::GetInstance()->m_unk_4 = packet->getByte();
            MpManager::GetInstance()->m_unk_8 = packet->getByte();
            MpManager::GetInstance()->m_unk_C = packet->getByte();
            MpManager::GetInstance()->m_unk_18 = packet->getByte();
            MpManager::GetInstance()->m_unk_10 = packet->getByte();
            MpManager::GetInstance()->m_unk_14 = packet->getByte();
            MpManager::GetInstance()->m_unk_1C = packet->getByte();
            MpManager::GetInstance()->m_unk_24 = packet->getByte();
            MpManager::GetInstance()->m_unk_28 = packet->getByte();
            MpManager::GetInstance()->GetComms()->CommsLog(1, "JoinGameMenu::HandleincomingMessage() game info received!\n");
            m_unk_335 = true;
            break;
        case MESSAGE_PLAYER_INFO:
            for (int i = 0; i < 12; ++i)
            {
                MpManager::GetInstance()->m_playerInfos[i].m_unk_0 = packet->getByte();
                MpManager::GetInstance()->m_playerInfos[i].m_unk_15 = packet->getByte();
                MpManager::GetInstance()->m_playerInfos[i].m_unk_17 = packet->getByte();
                MpManager::GetInstance()->m_playerInfos[i].m_unk_18 = 0;
                MpManager::GetInstance()->m_playerInfos[i].m_unk_19 = 0;
                packet->getBytes(MpManager::GetInstance()->m_playerInfos[i].m_name, 20);
            }
            MpManager::GetInstance()->GetComms()->CommsLog(1, "JoinGameMenu::HandleincomingMessage() player info received!\n");
            m_unk_336 = true;
            break;
        case MESSAGE_QUIT:
            MpManager::GetInstance()->GetComms()->CommsLog(1, "JoinGameMenu::HandleincomingMessage() Received QUIT from %d\n", device);
            MpManager::GetInstance()->GetComms()->RemoveDevice(device);
            FlashManager::GetInstance()->PushMenu("MainMenuConfirm", false);
            FlashManager::GetInstance()->ConfirmForActionMainMenu()->SetConfirmActionType(10);
            FlashManager::GetInstance()->ConfirmForActionMainMenu()->ShowConfirmText();
            m_unk_D0 = 1;
            break;
        case MESSAGE_SERVER_FULL:
            MpManager::GetInstance()->GetComms()->CommsLog(1, "JoinGameMenu::HandleincomingMessage() Received SERVER FULL from %d\n", device);
            FlashManager::GetInstance()->PushMenu("MainMenuConfirm", false);
            FlashManager::GetInstance()->ConfirmForActionMainMenu()->SetConfirmActionType(9);
            FlashManager::GetInstance()->ConfirmForActionMainMenu()->ShowConfirmText();
            m_unk_D0 = 1;
            break;
        }
    }
}
}

namespace Menus {
int JoinGameMenu::GetRealGameIndex()
{
    int selectedGame = GetSelectedGame();
    if (selectedGame == -1)
        return -1;

    for (int index = 0; index < MAX_DEVICES; ++index)
    {
        const DeviceDetails *details = MpManager::GetInstance()->GetComms()->m_unk_5C[index];
        if (details != NULL &&
            memcmp(details, &m_unk_C4[selectedGame], sizeof(DeviceDetails)) == 0) {
            return index;
        }
    }

    return -1;
}
}

namespace Menus {
void JoinGameMenu::GotFocus()
{
    MenuState::GotFocus();
    LocalizePage();

    for (int i = 0; i < m_unk_5C.size(); ++i)
    {
        FlashEventableObject *object = m_unk_5C[i];
        bool isArrow;
        if (object->m_unk_8 == BUTTON_PAGE_LEFT)
            isArrow = true;
        else if (object->m_unk_8 == BUTTON_PAGE_RIGHT)
            isArrow = true;
        else
            isArrow = false;
        if (isArrow)
            object->SetState(4);
    }

    FlashManager::GetInstance()->SetVisible("txt_pages", false, false);
    if (m_flashJoinGameTable)
    {
        m_flashJoinGameTable->SetVisible(false);
        m_flashJoinGameTable->ResetTable();
        m_flashJoinGameTable->SetScaleRatio(Application::GetInstance()->m_unk_88 == 9 ? 0.8f : 1.0f);
    }

    m_unk_344 = -1;
    GetFlashEventManager()->SetHandler(this);
    m_unk_D0 = STATE_START;
    CGameSettings::GetInstance()->m_unk_68 = 4;
    if (GetFlashEventManager()->GetObject(BUTTON_REFRESH))
        GetFlashEventManager()->GetObject(BUTTON_REFRESH)->SetState(1);
    CGameSettings::GetInstance()->m_unk_4 = false;
}
}

namespace Menus {
void JoinGameMenu::FocusLeftControl()
{
    int previous = m_unk_A4;
    int index = previous;

    do
    {
        --index;
        if (index < 0)
            index = 2;

        if (index == previous)
            return;
    } while (m_unk_5C[index]->m_unk_4 == 1);

    FocusButton(index);
}
}

namespace Menus {
void JoinGameMenu::FocusRightControl()
{
    int previous = m_unk_A4;
    int index = previous;

    do
    {
        ++index;
        if (index >= 3)
            index = 0;

        if (index == previous)
            return;
    } while (m_unk_5C[index]->m_unk_4 == 1);

    FocusButton(index);
}
}

namespace Menus {
JoinGameMenu::JoinGameMenu()
    : MenuState("JoinGameMenu"),
      m_unk_D0(0),
      m_unk_334(false),
      m_unk_335(false),
      m_unk_336(false),
      m_unk_33C(0),
      m_unk_340(0),
      m_unk_344(-1)
{
    m_unk_90.push_back(10);

    m_unk_5C.push_back(new FlashButton("btn_back", BUTTON_BACK, "txt_back", 764, false, false));
    m_unk_5C.push_back(new FlashButton(
        "btn_refresh", BUTTON_REFRESH, "txt_refresh", 817, false, false));
    m_unk_5C.push_back(new FlashButton("btn_join", BUTTON_JOIN, "txt_join4", 818, false, false));
    m_unk_348 = static_cast<int>(m_unk_5C.size()) - 1;

    m_unk_5C.push_back(new FlashButton(
        "btn_arrow_join_l", BUTTON_PAGE_LEFT, 0, -1, false, false));
    m_unk_5C.push_back(new FlashButton(
        "btn_arrow_join_r", BUTTON_PAGE_RIGHT, 0, -1, false, false));

    m_flashJoinGameTable = new FlashJoinGameTable("tjoin", "mc_tjoin", TABLE_GAMES, 6);
    m_unk_5C.push_back(m_flashJoinGameTable);

    m_flashCharacter = FlashCharacter("loading_animation_join", false);
}
}

namespace Menus {
JoinGameMenu::~JoinGameMenu()
{
}
}

namespace Menus {
void JoinGameMenu::LostFocus()
{
    MenuState::LostFocus();
    GetFlashEventManager()->RemoveAllObjects();
    GetFlashEventManager()->SetHandler(0);
    m_unk_D0 = 0;
}
}

namespace Menus {
void JoinGameMenu::HandleMouseMoveEvent(const SEventInfo &event)
{
    if (event.m_weaponSwitcher->m_unk_C != 0xe &&
        event.m_unk_20 != BUTTON_PAGE_LEFT && event.m_unk_20 != BUTTON_PAGE_RIGHT) {
        MenuState::HandleMouseMoveEvent(event);
    }
}
}

namespace Menus {
int JoinGameMenu::GetSelectedGame()
{
    int selected = m_flashJoinGameTable->GetActiveRow();
    if (selected <= -1)
    {
        selected = -1;
    }
    else
    {
        selected += m_unk_340 * 6;
        if (selected > -1 &&
            static_cast<unsigned int>(selected) < m_unk_C4.size()) {
            return selected;
        }
        selected = -1;
    }

    return selected;
}
}

namespace Menus {
void JoinGameMenu::LocalizePage()
{
    float scale;
    if (Application::GetInstance()->m_unk_88 != 5 && Application::GetInstance()->m_unk_88 == 9)
        scale = 0.8f;
    else
        scale = 1.0f;

    char text[1024];
    GXCharToChar(text, GetString(735), false);
    FlashManager::GetInstance()->SetTextScaled("txt_title_host", text, false, scale);
    FlashManager::GetInstance()->SetVisible("txt_title_host", true, false);

    GXCharToChar(text, GetString(815), false);
    FlashManager::GetInstance()->SetTextScaled("txt_title_map", text, false, scale);
    FlashManager::GetInstance()->SetVisible("txt_title_map", true, false);

    GXCharToChar(text, GetString(740), false);
    FlashManager::GetInstance()->SetTextScaled("txt_title_players", text, false, scale);
    FlashManager::GetInstance()->SetVisible("txt_title_players", true, false);

    GXCharToChar(text, GetString(816), false);
    FlashManager::GetInstance()->SetTextScaled("txt_title_type", text, false, scale);
    FlashManager::GetInstance()->SetVisible("txt_title_type", true, false);

    GXCharToChar(text, GetString(160), false);
    FlashManager::GetInstance()->SetText("txt_jointitle", text, false, scale != 0.0f);
    FlashManager::GetInstance()->SetVisible("title_localjoin", true, false);
}
}

namespace Menus {
void JoinGameMenu::DeterminePageCount()
{
    m_unk_33C = 0;
    int gameCount = (int)m_unk_C4.size();
    if (gameCount > 0)
    {
        int pages = gameCount / GAMES_PER_PAGE;
        if (gameCount % GAMES_PER_PAGE != 0)
            ++pages;
        m_unk_33C = pages;
    }

    if (m_unk_33C > 1)
    {
        for (unsigned int i = 0; i < m_unk_5C.size(); ++i)
        {
            FlashEventableObject *object = m_unk_5C[i];
            if (m_unk_5C[i]->m_unk_8 == BUTTON_PAGE_LEFT || m_unk_5C[i]->m_unk_8 == BUTTON_PAGE_RIGHT)
            {
                m_unk_5C[i]->SetState(1);
                m_unk_5C[i]->SetState(0);
            }
        }
    }
}
}

namespace Menus {
void JoinGameMenu::FocusLowerControl()
{
}
}

namespace Menus {
void JoinGameMenu::FocusUpperControl()
{
}
}

namespace Menus {
bool JoinGameMenu::Notify(const MenuWidget *, int)
{
    return true;
}
}

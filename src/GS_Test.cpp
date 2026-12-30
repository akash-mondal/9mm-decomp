#include "glitch/ps/PSConstants.h"

#include "game/GS_Test.h"

#include "Menus/HudState.h"

#include "game/Application.h"

#include "game/CGameObject.h"

#include "game/CLevel.h"

#include "game/CLobbySkin.h"

#include "game/FlashManager.h"

#include "game/GS_EndMultiplayer.h"

#include "game/GS_InGameConnectionLost.h"

#include "game/MpManager.h"

#include "game/PlayerComponent.h"

#include "game/VoxSoundManager.h"

#include "game/XPlayerManager.h"

#include "game/gxStateStack.h"

#include "glitch/IDevice.h"

#include "glitch/video/CNullDriver.h"

extern glitch::IDevice *g_device;

extern "C" bool MP_IsWLanEnabled();

int S_GetTime();

enum
{
    STATE_END_MULTIPLAYER = 12,

    ERROR_NONE = 0,
    ERROR_NO_WLAN = -2,
    ERROR_40 = 40,
    ERROR_41 = 41,
    ERROR_50 = 50,
    ERROR_4050 = 0x4050,

    MODAL_CONNECTION_LOST = 22,
    MODAL_ERROR_4050 = 23
};

void GS_Test::Pause()
{
}

void GS_Test::Resume()
{
    m_unk_1C = false;
}

void GS_Test::Render()
{
    glitch::video::CNullDriver *driver = g_device->m_nullDriver;
    m_level->Render();
    driver->beginScene2D();
    driver->endScene2D();
}

GS_Test::~GS_Test()
{
}

void GS_Test::Release()
{
    if (m_level != NULL) {
        delete m_level;
        m_level = NULL;
    }
    g_device->m_nullDriver->removeUnused();
}

GS_Test::GS_Test()
{
    m_unk_1C = false;
}

void GS_Test::Update()
{
    if (MpManager::GetInstance()->IsMultiplayerGame()) {
        int error = ERROR_NONE;
        if (MpManager::GetInstance()->IsOnline())
            error = XPlayerManager::GetInstance()->m_unk_4->m_unk_148;
        if ((MpManager::GetInstance()->IsWiFi() || MpManager::GetInstance()->IsOnline()) && !MP_IsWLanEnabled())
            error = ERROR_NO_WLAN;

        if (error == ERROR_4050 || error == ERROR_41 || error == ERROR_40 || error == ERROR_50 || error == ERROR_NO_WLAN) {
            GS_InGameConnectionLost *state = new GS_InGameConnectionLost();
            if (error == ERROR_4050)
                state->SetModalType(MODAL_ERROR_4050);
            else
                state->SetModalType(MODAL_CONNECTION_LOST);
            Application::GetInstance()->m_gxStateStack.PushState(state);
            return;
        }

        int time = Application::GetInstance()->m_unk_74;
        MpManager::GetInstance()->MP_Update321GoTimer(time);
        MpManager::GetInstance()->MP_UpdateMusic(time);
        MpManager::GetInstance()->MP_HandleIncomingMessages();
        if (MpManager::GetInstance()->IsServer()) {
            MpManager::GetInstance()->MP_InitPositionsMessage();
            MpManager::GetInstance()->MP_ServerSyncPlayers();
        }
    }

    if (!MpManager::GetInstance()->IsMultiplayerGame() && !m_unk_1C && m_level->GetPlayerComponent()
        && m_level->GetPlayerComponent()->DeathFinished()) {
        m_unk_1C = true;
        CLevel::GetLevel()->RequestEndLevel(false);
    }

    m_level->Update();

    if (MpManager::GetInstance()->IsMultiplayerGame()) {
        MpManager::GetInstance()->MP_SendCommandsMessage();
        MpManager::GetInstance()->MP_InitCommandsMessage();
        MpManager::GetInstance()->MP_UpdateHealthRegeneration();
        if (MpManager::GetInstance()->IsServer())
            MpManager::GetInstance()->m_unk_34F8 = MpManager::GetInstance()->MP_CheckEndGame();

        int now = S_GetTime();
        if (now - MpManager::GetInstance()->m_unk_3D08 > MpManager::POSITION_SYNC_INTERVAL) {
            MpManager::Singleton->m_unk_3D08 = now;
            if (MpManager::GetInstance()->IsServer())
                MpManager::GetInstance()->MP_ServerSendPositionsMessage();
            else if (!CLevel::GetLevel()->GetPlayer()->IsDead())
                MpManager::GetInstance()->MP_ClientSendPositionsMessage();
        }

        if (MpManager::GetInstance()->m_unk_34F8) {
            if (!Application::GetInstance()->m_gxStateStack.CurrentState()->isKindOf(STATE_END_MULTIPLAYER))
                Application::GetInstance()->m_gxStateStack.PushState(new GS_EndMultiplayer());
            MpManager::GetInstance()->m_unk_34F8 = false;
        } else {
            MpManager::Singleton->MP_UpdatePlayerVisibility();
            MpManager::GetInstance()->UpdateConnectivity();
        }
    } else {
        m_level->ProecessEndLevelRequest();
    }
}

int GS_Test::Create()
{
    VoxSoundManager::GetInstance()->ResumeAllSounds();

    if (!MpManager::GetInstance()->IsMultiplayerGame()) {
        return 0;
    }

    MpManager::GetInstance()->MP_InitCommandsMessage();

    if (MpManager::GetInstance()->IsServer()) {
        MpManager::GetInstance()->MP_InitPositionsMessage();
    } else {
        bool showNotification = true;
        if (MpManager::GetInstance()->IsOnline()) {
            if (XPlayerManager::GetInstance()->m_unk_4->m_unk_190 == 1) {
                showNotification = false;
            }
        }
        if (showNotification) {
            Menus::HudState *hud = static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud());
            hud->AddNotification(0, 0);
        }
    }

    if (MpManager::GetInstance()->IsOnline()) {
        if (XPlayerManager::GetInstance()->m_unk_4->m_unk_4) {
            GS_InGameConnectionLost *lost = new GS_InGameConnectionLost();
            lost->SetModalType(MODAL_CONNECTION_LOST);
            Application::GetInstance()->m_gxStateStack.PushState(lost);
            XPlayerManager::GetInstance()->m_unk_4->m_unk_4 = false;
            return 0;
        }
    }

    FlashManager::GetInstance()->PushMenu("IGMWeaponSelectMenu", false);
    return 0;
}

bool GS_Test::isKindOf(int kind)
{
    return kind == 1;
}

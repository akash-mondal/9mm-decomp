#include "glitch/ps/PSConstants.h"

#include "game/GS_InGameConnectionLost.h"

#include "Menus/ConfrimForActionMenuState.h"

#include "game/CGameProgress.h"

#include "game/CGameSettings.h"

#include "game/CLobbySkin.h"

#include "game/MenuFX.h"

#include "game/MpPlayer.h"

#include "game/MpProfile.h"

#include "game/MyMenuFX.h"

#include "game/TrackingLog.h"

#include "game/XPlayerManager.h"

#include "game/gxGameState.h"

#include "game/FlashManager.h"

#include "game/MpManager.h"

#include "game/VoxSoundManager.h"

#include "glitch/core/vector3d.h"

#include <cstring>

extern "C" void ActivateStatusBar(int);

enum
{
    MODAL_CONNECTION_LOST = 22,
    LAST_MODAL_TYPE = 25,

    TRACK_CONNECTION_LOST = 2613,
    TRACK_REASON = 2618
};

void GS_InGameConnectionLost::Pause()
{
}

void GS_InGameConnectionLost::Resume()
{
}

void GS_InGameConnectionLost::SetModalType(int type)
{
    if (type > 0 && type <= LAST_MODAL_TYPE)
        m_unk_10 = type;
    else
        m_unk_10 = MODAL_CONNECTION_LOST;
}

void GS_InGameConnectionLost::Render()
{
    GetParent(0)->Render();
}

void GS_InGameConnectionLost::Update()
{
    if (m_unk_14 <= 0) {
        gxGameState *a_gxGameState = GetParent(0);
        a_gxGameState->Update();
        m_unk_14 = m_unk_14 + 1;
    }
}

GS_InGameConnectionLost::~GS_InGameConnectionLost()
{
}

GS_InGameConnectionLost::GS_InGameConnectionLost()
{
    m_unk_10 = 0x16;
}

void GS_InGameConnectionLost::Release()
{
    VoxSoundManager::GetInstance()->Play("sfx_dealer_int_wrong_answer", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
    if (!MpManager::GetInstance()->IsMultiplayerGame())
        VoxSoundManager::GetInstance()->ResumeAllSounds();
    if (FlashManager::GetInstance()->GetDepth() > 0)
        FlashManager::GetInstance()->PopMenu(false);
    ActivateStatusBar(0);
}

int GS_InGameConnectionLost::Create()
{
    m_unk_14 = 0;
    if (MpManager::GetInstance()->IsOnline())
    {
        XPlayerManager::GetInstance()->m_unk_4->SetOnlineState(LOBBY_STATE_18, LOBBY_STATE_3);
        XPlayerManager::GetInstance()->m_unk_4->IsHandleEventLeaveRoom();
        MpManager::GetInstance()->m_unk_4D9 = false;
    }

    int score = 0;
    int unused = 0;
    CGameProgress::GetInstance()->m_trophyManager.SaveMp(score, unused);

    int player = MpManager::GetInstance()->m_unk_4;
    int kills = MpManager::GetInstance()->m_unk_4510[player]->m_unk_38;
    int deaths = MpManager::GetInstance()->m_unk_4510[player]->m_unk_3C;
    MpProfile::GetInstance()->m_unk_20 = MpManager::GetInstance()->m_unk_4510[player]->m_unk_34;
    MpProfile::GetInstance()->m_unk_24 += kills;
    MpProfile::GetInstance()->m_unk_28 += deaths;
    MpProfile::GetInstance()->m_unk_38 = score;
    MpProfile::GetInstance()->SaveProfile(false);

    TrackingLog::GetInstance()->AddEntry(TRACK_CONNECTION_LOST, -1, MpManager::GetInstance()->m_unk_8, MpManager::GetInstance()->m_unk_0, CGameProgress::GetInstance()->m_trophyManager.GetLevelStatistics()[0],
                                         MpManager::GetInstance()->MP_GetPlayerLevel(MpManager::GetInstance()->m_unk_4510[MpManager::GetInstance()->m_unk_4]->m_unk_34), -1, -1, -1, -1, -1,
                                         CGameProgress::GetInstance()->m_trophyManager.GetLevelStatistics()[7], TRACK_REASON);
    CGameSettings::GetInstance()->m_unk_68 = 0;
    MpManager::GetInstance()->m_unk_0 = 0;
    VoxSoundManager::GetInstance()->StopAllSounds(100);

    MenuFX::State *state = FlashManager::GetInstance()->m_myMenuFX->GetCurrentState();
    if (state && strstr(reinterpret_cast<const char *>(state->pad_8), "ConfrimForActionMenuState"))
        FlashManager::GetInstance()->PopMenu(false);
    FlashManager::GetInstance()->PushMenu("ConfrimForActionMenuState", false);
    FlashManager::GetInstance()->ConfrimForActionMenu()->SetConfirmActionType(m_unk_10);
    FlashManager::GetInstance()->ConfrimForActionMenu()->ShowConfirmText();
    return 1;
}

bool GS_InGameConnectionLost::isKindOf(int value)
{
    return value == 0x2e;
}

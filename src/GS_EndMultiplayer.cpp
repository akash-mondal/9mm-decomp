#include "glitch/ps/PSConstants.h"

#include "game/GS_EndMultiplayer.h"

#include "Menus/HudState.h"

#include "game/Application.h"

#include "game/CGameProgress.h"

#include "game/CGameSettings.h"

#include "game/CLevel.h"

#include "game/CLobbySkin.h"

#include "game/COnline.h"

#include "game/FlashManager.h"

#include "game/GlobalEventManager.h"

#include "game/IEvent.h"

#include "game/MpManager.h"

#include "game/MpPlayer.h"

#include "game/TrackingLog.h"

#include "game/VoxSoundManager.h"

#include "game/XPlayerLeaderBoard.h"

#include "game/XPlayerManager.h"

#include "glitch/IDevice.h"

#include "glitch/core/rect.h"

#include "glitch/core/vector3d.h"

#include "glitch/video/CNullDriver.h"

#include "glitch/video/SColor.h"

#include <cstdio>

#include "glitch/core/irrMath.h"

extern glitch::IDevice *g_device;

extern int g_ScreenW;

extern int g_ScreenH;

enum
{
    FADE_TIME = 3000,
    ONLINE_WAIT_TIME = 10000,

    RANKING_1 = 1,
    RANKING_3 = 3,

    TRACK_END_MULTIPLAYER = 1950
};

#define GetRankingState() (XPlayerManager::GetInstance(), XPlayerManager::GetInstance()->m_online->m_unk_4->getLeaderboardState())


void GS_EndMultiplayer::onEvent(const IEvent *, const EventManager *)
{
}

int GS_EndMultiplayer::GetTimer()
{
    return m_timer;
}

void GS_EndMultiplayer::Render()
{
    if (GetParent(0))
        GetParent(0)->Render();

    glitch::video::CNullDriver *driver = g_device->m_nullDriver;
    driver->beginScene2D();
    glitch::core::rect<int> screen(0, 0, g_ScreenW, g_ScreenH);
    Application::GetInstance()->DrawRectangle(m_unk_18.getInterpolated(m_unk_14, m_timer / static_cast<float>(FADE_TIME)), screen);
    driver->endScene2D();
}

GS_EndMultiplayer::~GS_EndMultiplayer()
{
}

GS_EndMultiplayer::GS_EndMultiplayer()
{
    m_timer = FADE_TIME;
    m_unk_18.set(0, 0, 0, 0);
    m_unk_14.set(255, 0, 0, 0);
}

void GS_EndMultiplayer::Release()
{
    CGameSettings::GetInstance()->m_unk_E = false;
    GlobalEventManager::GetInstance()->detach(EVENT_TOUCH_MOVE, this);
    GlobalEventManager::GetInstance()->detach(EVENT_TOUCH_PRESS, this);
}

void GS_EndMultiplayer::Update()
{
    if (m_timer <= 0)
        return;

    m_timer -= Application::GetInstance()->m_unk_74;
    if (!MpManager::GetInstance()->IsOnline())
        return;

    if (!m_unk_21) {
        if (!m_unk_20 && (GetRankingState() == RANKING_1 || GetRankingState() == RANKING_3))
            m_unk_20 = true;
        if (m_unk_20 && XPlayerManager::GetInstance()->m_unk_4->GetOnlineState() == LOBBY_STATE_13
            && !XPlayerManager::GetInstance()->m_unk_4->m_unk_14)
            m_unk_21 = true;
    }

    if (m_timer <= 0) {
        XPlayerManager::GetInstance()->m_unk_4->SetOnlineState(LOBBY_STATE_18, LOBBY_STATE_3);
        XPlayerManager::GetInstance()->m_unk_4->IsHandleEventLeaveRoom();
    }
}

int GS_EndMultiplayer::Create()
{
    // the closing music goes on where it was
    const char *music = MpManager::GetInstance()->MP_GetOutroMusic();
    float cursor = VoxSoundManager::GetInstance()->GetPlayCursor(music);
    VoxSoundManager::GetInstance()->StopAllSounds(100);
    VoxSoundManager::GetInstance()->Play(music, glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
    VoxSoundManager::GetInstance()->SetPlayCursor(music, cursor);
    CLevel::GetLevel()->StopPostEffect(false, -1);

    if (MpManager::GetInstance()->IsOnline()) {
        m_timer = ONLINE_WAIT_TIME;
        m_unk_20 = false;
        m_unk_21 = false;
        XPlayerManager::GetInstance()->m_unk_4->OnMPGameOver();
    } else {
        m_timer = FADE_TIME;
    }

    if (FlashManager::GetInstance()->GetHud()) {
        static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->ShowCrosshair(false);
        static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->HideAll();
        static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->HideTextHint();
    }

    MpManager::GetInstance()->MP_UpdatePlayerStatistics();
    TrackingLog::GetInstance()->AddEntry(TRACK_END_MULTIPLAYER, -1, MpManager::GetInstance()->m_unk_8, MpManager::GetInstance()->m_unk_0, CGameProgress::GetInstance()->m_trophyManager.GetLevelStatistics()[0],
                                         MpManager::GetInstance()->MP_GetPlayerLevel(MpManager::GetInstance()->m_unk_4510[MpManager::GetInstance()->m_unk_4]->m_unk_34), -1, -1, -1, -1, -1,
                                         CGameProgress::GetInstance()->m_trophyManager.GetLevelStatistics()[7], -1);

    GlobalEventManager::GetInstance()->attach(EVENT_TOUCH_PRESS, this);
    GlobalEventManager::GetInstance()->attach(EVENT_TOUCH_MOVE, this);

    FlashManager::GetInstance()->PushMenu("MpInGameMenu", false);
    if (MpManager::GetInstance()->m_unk_10 == 0)
        MpManager::GetInstance()->MP_PlayMusic(1);
    CGameSettings::GetInstance()->m_unk_E = true;
    return 1;
}

namespace glitch {
namespace video {
SColor SColor::getInterpolated(const SColor &other, float d) const
{
    const float inv = 1.0f - core::clamp(d, 0.0f, 1.0f);
    return SColor(core::clamp(core::lerp<float>(Alpha, other.Alpha, inv), 0.0f, 255.0f), core::clamp(core::lerp<float>(Red, other.Red, inv), 0.0f, 255.0f), core::clamp(core::lerp<float>(Green, other.Green, inv), 0.0f, 255.0f), core::clamp(core::lerp<float>(Blue, other.Blue, inv), 0.0f, 255.0f));
}
}
}

// place unknown

bool GS_EndMultiplayer::isKindOf(int kind)
{
    return kind == 12;
}

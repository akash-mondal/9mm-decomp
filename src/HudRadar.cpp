#include "glitch/ps/PSConstants.h"

#include "game/HudRadar.h"

#include "game/Application.h"
#include "game/CBulletTime.h"
#include "game/CGameObject.h"
#include "game/CLevel.h"
#include "game/MpManager.h"
#include "game/PlayerComponent.h"
#include "glitch/core/irrMath.h"

#include <cmath>
#include <cstdio>

extern int g_ScreenW;
void FormatNumber(char *, int, int, bool);

enum
{
    ENEMY_COUNT = 10,

    // the radar stays for a while and then disappears within the last second
    FADE_START_TIME = 2000,
    FADE_TIME = 1000,

    LANGUAGE_ENGLISH = 0,
    LANGUAGE_FRENCH = 1,
    LANGUAGE_ITALIAN = 3,
    LANGUAGE_SPANISH = 4,
    LANGUAGE_BRAZILIAN = 8
};

const float FEET_PER_METER = 3.28084f;
const float UNITS_PER_METER = 100.0f;

HudRadar::HudRadar()
    : m_unk_0(0.0f, 0.0f, 0.0f)
    , m_unk_24(FADE_START_TIME)
    , m_alpha(0.75f)
    , m_unk_2C(true)
    , m_unk_2D(true)
    , m_unk_1A4(true)
{
    m_unk_30 = "objective_arrow";
    m_unk_58 = "objective_far";
    m_unk_80 = "objective_near";
    m_unk_A8 = "objective_dot";
    m_unk_D0 = "objective_left";
    m_unk_F8 = "objective_right";
    m_unk_120 = "txt_distance";
    m_unk_148 = "txt_distance_left";
    m_unk_170 = "txt_distance_right";

    char name[16];
    for (int i = 0; i < ENEMY_COUNT; ++i) {
        sprintf(name, "enemy_arrow%d", i + 1);
        m_unk_198.push_back(FlashCharacter(name, false));
    }

    m_unk_2C = false;
    m_unk_2E = false;
}

HudRadar::~HudRadar()
{
}

void HudRadar::ClearTargets()
{
    m_unk_C.clear();
}

void HudRadar::Update()
{
    if (m_unk_1A4) {
        m_unk_1A4 = false;
        return;
    }

    UpdateObjectiveIcon();

    if (m_unk_24 != 0) {
        m_unk_24 -= CBulletTime::GetInstance()->GetTimeDelta();
        if (m_unk_24 < FADE_TIME) {
            m_unk_30.SetAlpha((static_cast<float>(m_unk_24) / 1000.0f) * m_alpha);
            for (int i = 0; i < ENEMY_COUNT; ++i) {
                m_unk_198[i].SetAlpha((static_cast<float>(m_unk_24) / 1000.0f) * m_alpha);
            }
        }
    }
    if (m_unk_24 < 0) {
        m_unk_24 = 0;
    }

    CGameObject *player = CLevel::GetLevel()->GetPlayer();
    __typeof__(m_unk_C.begin()) first_19 = m_unk_C.begin(), last_19 = m_unk_C.end();
    std::set<CGameObject *>::iterator it = m_unk_C.begin();
    for (int i = 0; i < ENEMY_COUNT; ++i) {
        if (it == m_unk_C.end() || !m_unk_2D) {
            m_unk_198[i].SetVisible(false);
        } else {
            CGameObject *target = *it;
            float angle = static_cast<float>(
                glitch::core::RADTODEG *
                atan2(-(target->m_unk_58.X - player->m_unk_58.X),
                      target->m_unk_58.Y - player->m_unk_58.Y))
                - player->m_unk_64.Z;

            while (angle >= 360.0f) {
                angle -= 360.0f;
            }
            while (angle < 0.0f) {
                angle += 360.0f;
            }

            m_unk_198[i].SetVisible(true);
            m_unk_198[i].GotoFrame(static_cast<int>((360.0f - angle) / 10.0f), false);
            ++it;
        }
    }
}


void HudRadar::SetPosition(int x, int y)
{
    m_unk_30.SetPosition(x, y);
    for (int i = 0; i < ENEMY_COUNT; ++i)
        m_unk_198[i].SetPosition(x, y);
}

void HudRadar::FadeIn()
{
    m_unk_24 = 0;
    m_unk_30.SetAlpha(m_alpha);
    for (int i = 0; i < ENEMY_COUNT; ++i)
        m_unk_198[i].SetAlpha(m_alpha);
}

void HudRadar::AddTarget(CGameObject *target)
{
    m_unk_C.insert(target);
}

void HudRadar::RemoveTarget(CGameObject *target)
{
    m_unk_C.erase(target);
}

void HudRadar::UpdateObjectiveIcon()
{
    if (!m_unk_2E || !m_unk_2C || MpManager::GetInstance()->IsMultiplayerGame()
        || CLevel::GetLevel()->GetPlayerComponent()->IsWatchingCinematic()) {
        m_unk_30.SetVisible(false);
        m_unk_58.SetVisible(false);
        m_unk_80.SetVisible(false);
        m_unk_A8.SetVisible(false);
        m_unk_D0.SetVisible(false);
        m_unk_F8.SetVisible(false);
        m_unk_120.SetVisible(false);
        m_unk_148.SetVisible(false);
        m_unk_170.SetVisible(false);
        return;
    }

    m_unk_58.SetVisible(true);
    m_unk_80.SetVisible(true);

    float length = (CLevel::GetLevel()->GetPlayer()->m_unk_58 - m_unk_0).getLength();
    int distance = static_cast<int>((length + 0.5f) / UNITS_PER_METER);

    char number[32];
    char text[16];
    if (Application::GetInstance()->m_unk_88 == LANGUAGE_ENGLISH) {
        FormatNumber(number, static_cast<int>(distance * FEET_PER_METER), 31, true);
        sprintf(text, "%s ft", number);
    } else if (Application::GetInstance()->m_unk_88 == LANGUAGE_FRENCH || Application::GetInstance()->m_unk_88 == LANGUAGE_SPANISH
               || Application::GetInstance()->m_unk_88 == LANGUAGE_BRAZILIAN || Application::GetInstance()->m_unk_88 == LANGUAGE_ITALIAN) {
        FormatNumber(number, distance, 31, true);
        sprintf(text, "%s m", number);
    } else {
        FormatNumber(number, distance, 31, true);
        sprintf(text, "%s m", number);
    }

    int x = -1;
    int y = -1;
    CLevel::GetLevel()->GetScreenCoordinatesFrom3DPosition(m_unk_0 + glitch::core::vector3df(0.0f, 0.0f, 100.0f), x, y);

    if (x >= 0 && x <= g_ScreenW) {
        m_unk_58.SetVisible(true);
        m_unk_80.SetVisible(true);
        m_unk_A8.SetVisible(true);
        m_unk_A8.SetPosition(x, y);
        m_unk_D0.SetVisible(false);
        m_unk_F8.SetVisible(false);
        m_unk_120.SetVisible(true);
        m_unk_120.SetText(text, false);
        m_unk_148.SetVisible(false);
        m_unk_170.SetVisible(false);
    } else if (x < 0) {
        m_unk_58.SetVisible(false);
        m_unk_80.SetVisible(false);
        m_unk_A8.SetVisible(false);
        m_unk_D0.SetVisible(true);
        m_unk_F8.SetVisible(false);
        m_unk_120.SetVisible(false);
        m_unk_148.SetVisible(true);
        m_unk_148.SetText(text, false);
        m_unk_170.SetVisible(false);
    } else {
        m_unk_58.SetVisible(false);
        m_unk_80.SetVisible(false);
        m_unk_A8.SetVisible(false);
        m_unk_D0.SetVisible(false);
        m_unk_F8.SetVisible(true);
        m_unk_120.SetVisible(false);
        m_unk_148.SetVisible(false);
        m_unk_170.SetVisible(true);
        m_unk_170.SetText(text, false);
    }
}

void HudRadar::SetObjective(glitch::core::vector3df &objective)
{
    m_unk_2E = true;
    m_unk_0.X = objective.X;
    m_unk_0.Y = objective.Y;
    m_unk_0.Z = objective.Z;
}

void HudRadar::EnableObjective(bool enabled)
{
    m_unk_2E = enabled;
}

void HudRadar::SetAlpha(float alpha)
{
    m_alpha = alpha;
}

void HudRadar::ShowObjective(bool show)
{
    m_unk_2C = show;
}

void HudRadar::FadeOut()
{
    m_unk_24 = FADE_START_TIME;
}

void HudRadar::HideAll()
{
    m_unk_2C = false;
    m_unk_2D = false;
}

void HudRadar::ShowAll()
{
    if (m_unk_2E)
    {
        m_unk_2C = true;
        m_unk_2D = true;
    }
}

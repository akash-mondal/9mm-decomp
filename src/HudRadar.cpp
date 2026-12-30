#include "game/HudRadar.h"
#include "game/CBulletTime.h"
#include "game/CGameObject.h"
#include "game/CLevel.h"
#include <math.h>
#include <stdio.h>
#include "game/Application.h"
#include "game/MpManager.h"
#include "game/PlayerComponent.h"
#include "functions.h"

extern int *g_005146c8;

HudRadar::HudRadar()
    : m_unk_0(0.0f, 0.0f, 0.0f)
    , m_unk_24(2000)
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
    for (int i = 0; i < 10; ++i) {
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
        if (!CBulletTime::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 16,
                   "../../src/Game/Gameplay/BulletTime.h");
        }
        m_unk_24 -= CBulletTime::Singleton->GetTimeDelta();
        if (m_unk_24 <= 999) {
            m_unk_30.SetAlpha((static_cast<float>(m_unk_24) / 1000.0f) * m_alpha);
            for (int i = 0; i < 10; ++i) {
                m_unk_198[i].SetAlpha((static_cast<float>(m_unk_24) / 1000.0f) * m_alpha);
            }
        }
        if (m_unk_24 < 0) {
            m_unk_24 = 0;
        }
    }

    CGameObject *player = CLevel::GetLevel()->GetPlayer();
    std::set<CGameObject *>::iterator it = m_unk_C.begin();
    for (int i = 0; i < 10; ++i) {
        if (m_unk_C.end() == it || !m_unk_2D) {
            m_unk_198[i].SetVisible(false);
        } else {
            CGameObject *target = *it;
            float angle = static_cast<float>(
                (180.0 / 3.14159265358979323846) *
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
    for (int i = 0; i < 10; ++i)
        m_unk_198[i].SetPosition(x, y);
}

void HudRadar::FadeIn()
{
    m_unk_24 = 0;
    m_unk_30.SetAlpha(m_alpha);
    for (int i = 0; i < 10; ++i)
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

int HudRadar::UpdateObjectiveIcon()
{
    FlashCharacter *frame = &m_unk_58;
    FlashCharacter *arrow = &m_unk_80;

    if (m_unk_2E && m_unk_2C) {
        if (!MpManager::Singleton)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e, "../../src/MultiplayerManager/MpManager.h");
        if (!MpManager::Singleton->IsMultiplayerGame()
            && !CLevel::GetLevel()->GetPlayerComponent()->IsWatchingCinematic()) {
            frame->SetVisible(true);
            arrow->SetVisible(true);

            CGameObject *player = CLevel::GetLevel()->GetPlayer();
            float diffX = player->m_unk_58.X - m_unk_0.X;
            float diffY = player->m_unk_58.Y - m_unk_0.Y;
            float diffZ = player->m_unk_58.Z - m_unk_0.Z;
            int distance = (int)((__builtin_sqrtf(diffX * diffX + diffY * diffY + diffZ * diffZ) + 0.5f) / 100.0f);

            char number[32];
            const char *format;
            if (Application::GetInstance()->m_unk_88 == 0) {
                FormatNumber(number, (int)(distance * 3.28084f), 31, true);
                format = "%s ft";
            } else if (Application::GetInstance()->m_unk_88 == 1
                       || Application::GetInstance()->m_unk_88 == 4
                       || Application::GetInstance()->m_unk_88 == 8) {
                FormatNumber(number, distance, 31, true);
                format = "%s m";
            } else {
                Application::GetInstance();
                FormatNumber(number, distance, 31, true);
                format = "%s m";
            }

            char text[16];
            sprintf(text, format, number);

            int screenX = -1;
            int screenY = -1;
            glitch::core::vector3df position(m_unk_0.X, m_unk_0.Y, m_unk_0.Z + 100.0f);
            CLevel::GetLevel()->GetScreenCoordinatesFrom3DPosition(position, screenX, screenY);

            if (screenX >= 0 && *g_005146c8 < screenX) {
                frame->SetVisible(false);
                arrow->SetVisible(false);
                m_unk_A8.SetVisible(false);
                m_unk_D0.SetVisible(false);
                m_unk_F8.SetVisible(true);
                m_unk_120.SetVisible(false);
                m_unk_148.SetVisible(false);
                m_unk_170.SetVisible(true);
                m_unk_170.SetText(text, false);
                return 0;
            }
            if (screenX >= 0) {
                frame->SetVisible(true);
                arrow->SetVisible(true);
                m_unk_A8.SetVisible(true);
                m_unk_A8.SetPosition(screenX, screenY);
                m_unk_D0.SetVisible(false);
                m_unk_F8.SetVisible(false);
                m_unk_120.SetVisible(true);
                m_unk_120.SetText(text, false);
                m_unk_148.SetVisible(false);
            } else {
                frame->SetVisible(false);
                arrow->SetVisible(false);
                m_unk_A8.SetVisible(false);
                m_unk_D0.SetVisible(true);
                m_unk_F8.SetVisible(false);
                m_unk_120.SetVisible(false);
                m_unk_148.SetVisible(true);
                m_unk_148.SetText(text, false);
            }
            m_unk_170.SetVisible(false);
            return 0;
        }
    }

    m_unk_30.SetVisible(false);
    frame->SetVisible(false);
    arrow->SetVisible(false);
    m_unk_A8.SetVisible(false);
    m_unk_D0.SetVisible(false);
    m_unk_F8.SetVisible(false);
    m_unk_120.SetVisible(false);
    m_unk_148.SetVisible(false);
    m_unk_170.SetVisible(false);
    return 0;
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
    m_unk_24 = 2000;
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

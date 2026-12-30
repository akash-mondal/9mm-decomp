#include "game/HudRadar.h"
#include "game/CBulletTime.h"
#include "game/CGameObject.h"
#include "game/CLevel.h"
#include <math.h>
#include <stdio.h>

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

HudRadar::~HudRadar()
{
}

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

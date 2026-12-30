// HudRadar_h1.cpp
#include "game/HudRadar.h"
#include "game/Application.h"
#include "game/CLevel.h"
#include "game/CGameObject.h"
#include "game/MpManager.h"
#include "game/PlayerComponent.h"
#include "functions.h"
#include <math.h>

extern int *g_005146c8;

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

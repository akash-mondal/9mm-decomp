#include "game/FlashManager.h"
#include "game/Application.h"
#include "game/CMinigameControls.h"

int FlashManager::DrawMouseCursor()
{
    if (Application::GetInstance()->m_unk_98 || Application::GetInstance()->m_unk_99) {
        m_unk_80.SetVisible(false);
        return 0;
    }

    if (GetCurrentMenuName().compare("MainMenuFlashScreen") == 0) {
        return 0;
    }

    if (m_unk_BC == 1) {
        bool showTarget = false;
        if (Application::GetInstance()->m_unk_AE && GetCurrentMenuName().compare("Hud") == 0) {
            showTarget = true;
        } else {
            if (!CMinigameControls::Singleton) {
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 18, "../../src/Game/Gameplay/MinigameControls.h");
            }
            if (CMinigameControls::Singleton->started()) {
                if (!CMinigameControls::Singleton) {
                    printf("assert %s failed(%d) %s\n", "0 != Singleton", 18, "../../src/Game/Gameplay/MinigameControls.h");
                }
                int mode = CMinigameControls::Singleton->m_unk_4C;
                if (mode == 0 || mode == 1) {
                    showTarget = true;
                }
            }
        }

        if (showTarget) {
            m_unk_80.GotoFrame(Application::GetInstance()->m_unk_AC ? "Target_IG_on" : "Target_IG_off", true);
            int y = *reinterpret_cast<int*>(&Application::GetInstance()->m_cguiModalScreen);
            int x = *reinterpret_cast<int*>(&Application::GetInstance()->m_iguiElement);
            m_unk_80.SetPosition(x, y);
            m_unk_80.SetVisible(true);
        } else {
            m_unk_80.SetVisible(false);
        }

        m_unk_30 = FlashCharacter("Cursor_IG", false);
        const char* frame = Application::GetInstance()->m_unk_AC ? "Cursor_IG_on" : "Cursor_IG_off";
        m_unk_30.GotoFrame(frame, true);
        int y = *reinterpret_cast<int*>(&Application::GetInstance()->m_cguiModalScreen);
        int x = *reinterpret_cast<int*>(&Application::GetInstance()->m_iguiElement);
        m_unk_30.SetPosition(x, y);
        m_unk_30.SetVisible(true);
    } else if (m_unk_BC == 0) {
        const char* frame = Application::GetInstance()->m_unk_AC ? "Cursor_MM_on" : "Cursor_MM_off";
        m_unk_8.GotoFrame(frame, true);
        int y = *reinterpret_cast<int*>(&Application::GetInstance()->m_cguiModalScreen);
        int x = *reinterpret_cast<int*>(&Application::GetInstance()->m_iguiElement);
        m_unk_8.SetPosition(x, y);
        m_unk_8.SetVisible(true);
    } else {
        m_unk_80.SetVisible(false);
    }

    return 0;
}

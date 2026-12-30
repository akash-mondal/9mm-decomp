#include "Menus/HudState.h"
#include "functions.h"
#include "globals.h"
#include "game/MpManager.h"

void Menus::HudState::ToggleCrouching()
{
    SetCrouching(static_cast<bool>(m_isCrouching ^ 1), 1);
}

void Menus::HudState::ShowKillerInfo()
{
    MpManager **mpManager = static_cast<MpManager **>(&MpManager::Singleton);
    if (!MpManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e, "../../src/MultiplayerManager/MpManager.h");
    }
    MpManager *mpManager2 = *mpManager;
    if (mpManager2->IsMultiplayerGame()) {
        m_mpNotifier.ShowKillerInfo();
    }
}

void Menus::HudState::OnAchievementEarned(int value)
{
    if (value <= 0x25) {
        m_unk_6B8.push_back(value);
        if (((reinterpret_cast<int>(&*m_unk_6B8.end()) - reinterpret_cast<int>(&*m_unk_6B8.begin())) >> 2) == 1) {
            m_unk_5E4.SetVisible(1);
            m_unk_60C.SetVisible(1);
            m_unk_634.SetVisible(1);
            m_unk_65C.SetVisible(1);
            m_unk_684.GotoFrame("fade_in", 1);
            m_unk_6C4 = 5000;
            SetAchievementIndicatorValues();
        }
    }
}

#include "game/FlashDeathMatchTable.h"
#include "game/CGameSettings.h"
#include "game/FlashManager.h"
#include "game/MpManager.h"
#include <cstdio>

extern unsigned int S_GetTime();

void FlashDeathMatchTable::UpdateTimeLeft()
{
    if (!CGameSettings::Singleton) {
        std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x35, "../../src/GameSettings.h");
    }
    bool unlimited = CGameSettings::Singleton->m_unk_E;
    FlashManager *flash = FlashManager::GetInstance();

    if (!MpManager::Singleton) {
        std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e, "../../src/MultiplayerManager/MpManager.h");
    }
    MpManager *mp = MpManager::Singleton;

    if (mp->m_unk_10 >= 1 && !unlimited) {
        int startTime = mp->m_unk_4C;
        int timeLimitMs = mp->m_unk_10 * 60000;
        int pauseAccum = mp->m_unk_4D4;
        int now = S_GetTime();

        if (!MpManager::Singleton) {
            std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e, "../../src/MultiplayerManager/MpManager.h");
        }
        int remainingMs = timeLimitMs;
        if (MpManager::Singleton->m_unk_4D4 > 0) {
            remainingMs = (pauseAccum + startTime + timeLimitMs) - now;
            if (remainingMs < 1) {
                if (m_mode == 1) {
                    flash->SetText("txt_title_dmtime", "00:00", false);
                    flash->SetVisible("txt_title_dmtime", true, false);
                } else if (m_mode == 2) {
                    flash->SetText("txt_title_tdmtime", "00:00", false);
                    flash->SetVisible("txt_title_tdmtime", true, false);
                }
                return;
            }
        }

        int seconds = (remainingMs / 1000) % 60;
        std::string timeStr = IntToString(remainingMs / 60000);
        timeStr.append(seconds >= 10 ? ":" : ":0");
        timeStr.append(IntToString(seconds));

        if (m_mode == 1) {
            flash->SetText("txt_title_dmtime", timeStr.c_str(), false);
            flash->SetVisible("txt_title_dmtime", true, false);
        } else if (m_mode == 2) {
            flash->SetText("txt_title_tdmtime", timeStr.c_str(), false);
            flash->SetVisible("txt_title_tdmtime", true, false);
        }
    } else {
        if (m_mode == 1) {
            flash->SetVisible("txt_title_dmtimelimit", true, false);
            flash->SetText("txt_title_dmtime", "00:00", false);
            flash->SetVisible("txt_title_dmtime", true, false);
        } else if (m_mode == 2) {
            flash->SetVisible("txt_title_tdmtimelimit", true, false);
            flash->SetText("txt_title_tdmtime", "00:00", false);
            flash->SetVisible("txt_title_tdmtime", true, false);
        }
    }
}

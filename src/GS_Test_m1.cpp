#include "game/GS_Test.h"
#include "game/Application.h"
#include "game/CLobbySkin.h"
#include "game/FlashManager.h"
#include "game/GS_InGameConnectionLost.h"
#include "game/MpManager.h"
#include "game/VoxSoundManager.h"
#include "game/XPlayerManager.h"
#include "Menus/HudState.h"
#include <stdio.h>

bool GS_Test::Create()
{
    if (!VoxSoundManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
            "../../src/IO/Audio/VoxSoundManager.h");
    }
    VoxSoundManager::Singleton->ResumeAllSounds();

    if (!MpManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 110,
            "../../src/MultiplayerManager/MpManager.h");
    }
    if (!MpManager::Singleton->IsMultiplayerGame()) {
        return false;
    }

    if (!MpManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 110,
            "../../src/MultiplayerManager/MpManager.h");
    }
    MpManager::Singleton->MP_InitCommandsMessage();

    if (!MpManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 110,
            "../../src/MultiplayerManager/MpManager.h");
    }
    if (MpManager::Singleton->IsServer()) {
        if (!MpManager::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 110,
                "../../src/MultiplayerManager/MpManager.h");
        }
        MpManager::Singleton->MP_InitPositionsMessage();
    } else {
        if (!MpManager::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 110,
                "../../src/MultiplayerManager/MpManager.h");
        }
        bool showNotification = true;
        if (MpManager::Singleton->IsOnline()) {
            if (!XPlayerManager::Singleton) {
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 201,
                    "../../src/IO/Network/XPlayerManager/XPlayerManager.h");
            }
            if (XPlayerManager::Singleton->m_unk_4->m_unk_190 == 1) {
                showNotification = false;
            }
        }
        if (showNotification) {
            Menus::HudState *hud = static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud());
            hud->AddNotification(0, 0);
        }
    }

    if (!MpManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 110,
            "../../src/MultiplayerManager/MpManager.h");
    }
    if (MpManager::Singleton->IsOnline()) {
        if (!XPlayerManager::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 201,
                "../../src/IO/Network/XPlayerManager/XPlayerManager.h");
        }
        if (XPlayerManager::Singleton->m_unk_4->m_unk_4) {
            GS_InGameConnectionLost *lost = new GS_InGameConnectionLost();
            lost->SetModalType(0x16);
            Application::GetInstance()->m_gxStateStack.PushState(lost);
            if (!XPlayerManager::Singleton) {
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 201,
                    "../../src/IO/Network/XPlayerManager/XPlayerManager.h");
            }
            XPlayerManager::Singleton->m_unk_4->m_unk_4 = false;
            return false;
        }
    }

    FlashManager::GetInstance()->PushMenu("IGMWeaponSelectMenu", false);
    return false;
}

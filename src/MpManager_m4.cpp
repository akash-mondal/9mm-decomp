#include "game/CArmorManager.h"
#include "game/CDamage.h"
#include "game/CGameObject.h"
#include "game/CGameProgress.h"
#include "game/Comms.h"
#include "game/EnemySoundsManager.h"
#include "game/FlashManager.h"
#include "game/GenericDataPacket.h"
#include "game/MpManager.h"
#include "game/MpPlayer.h"
#include "game/MpProfile.h"
#include "game/PlayerPosition.h"
#include "game/UDPPacket.h"
#include "Menus/HudState.h"
#include "glitch/core/vector3d.h"

extern CGameProgress **g_005146a0;
extern MpProfile **g_005146ac;

namespace {

struct PositionVectorLayout
{
    PlayerPosition *start;
    PlayerPosition *finish;
};

}

void MpManager::MP_UpdatePlayerActiveSkill()
{
    if (!*g_005146ac) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 17,
            "../../src/MultiplayerManager/MpProfile.h");
    }

    int skill = (*g_005146ac)->m_unk_1C;
    unsigned int armorType = static_cast<unsigned int>(skill - 0x10);
    if (armorType <= 2) {
        int playerIndex = this->m_unk_4;
        if (!MpManager::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 110,
                "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/MultiplayerManager/MpManager.h");
        }
        MpManager::Singleton->m_unk_4510[playerIndex]->m_unk_8 = skill;

        if (!*g_005146a0) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 27,
                "../../src/GameProgress.h");
        }
        CArmorManager *armor = (*g_005146a0)->m_upgradesManager.m_armorManager;
        if (armor->GetArmorCount(armorType) <= 0)
            return;

        if (!*g_005146a0) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 27,
                "../../src/GameProgress.h");
        }
        (*g_005146a0)->m_upgradesManager.m_armorManager->ActivateSpecificArmor(armorType, true);
        if (this->m_comms->m_unk_3C) {
            this->m_unk_4510[this->m_unk_4]->m_armorManager->ActivateSpecificArmor(armorType, false);
        }

        playerIndex = this->m_unk_4;
        if (!MpManager::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 110,
                "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/MultiplayerManager/MpManager.h");
        }
        MpManager::Singleton->MP_AddActivateArmorMessage(playerIndex, armorType);
        return;
    }

    if (!*g_005146a0) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 27,
            "../../src/GameProgress.h");
    }
    if ((*g_005146a0)->m_upgradesManager.m_armorManager->IsArmorActive()) {
        if (!*g_005146a0) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 27,
                "../../src/GameProgress.h");
        }
        (*g_005146a0)->m_upgradesManager.m_armorManager->DeactivateArmor();
    }

    int playerIndex = this->m_unk_4;
    if (!MpManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 110,
            "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/MultiplayerManager/MpManager.h");
    }
    if (MpManager::Singleton->m_unk_4510[playerIndex]->m_unk_8 != skill) {
        MpManager::Singleton->m_unk_4510[this->m_unk_4]->m_unk_8 = skill;
        playerIndex = this->m_unk_4;
        if (!MpManager::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 110,
                "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/MultiplayerManager/MpManager.h");
        }
        MpManager::Singleton->MP_AddActivatePerkMessage(playerIndex, skill);
    }
}

void MpManager::MP_ServerAddChangeTeam(int playerIndex, int team)
{
    this->m_unk_3504->addByte(0x24);
    this->m_unk_3504->addByte(static_cast<unsigned char>(playerIndex));
    this->m_unk_3504->addByte(static_cast<unsigned char>(team));

    if (!MpManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 110,
            "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/MultiplayerManager/MpManager.h");
    }
    MpManager::Singleton->m_unk_4510[playerIndex]->m_unk_20 = NULL;

    if (!MpManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 110,
            "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/MultiplayerManager/MpManager.h");
    }
    MpManager::Singleton->m_unk_4510[playerIndex]->m_unk_24 = NULL;

    if (!MpManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 110,
            "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/MultiplayerManager/MpManager.h");
    }
    MpManager::Singleton->m_unk_4510[playerIndex]->m_unk_28 = 0;

    if (!MpManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 110,
            "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/MultiplayerManager/MpManager.h");
    }
    MpManager::Singleton->m_unk_4510[playerIndex]->m_unk_44 = 0;

    if (FlashManager::GetInstance()->GetHud()) {
        static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())
            ->AddNotification(playerIndex, 4);
    }
    FlashManager::GetInstance()->UpdateScoreBoard();
}

void MpManager::MP_ServerAddDeadMessage(CGameObject *killerObject,
    CGameObject *victimObject, int weaponId, int xp, int flags)
{
    if (!MpManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 110,
            "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/MultiplayerManager/MpManager.h");
    }
    MpPlayer *killer = MpManager::Singleton->GetMpPlayer(killerObject);
    if (!killer)
        return;

    int killerId = killer->m_unk_C;
    this->m_unk_3504->addByte(0x1b);
    this->m_unk_3504->addByte(static_cast<unsigned char>(killerId));

    if (!MpManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 110,
            "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/MultiplayerManager/MpManager.h");
    }
    MpPlayer *victim = MpManager::Singleton->GetMpPlayer(victimObject);
    int victimId = -1;
    if (victim)
        victimId = victim->m_unk_C;

    this->m_unk_3504->addByte(static_cast<unsigned char>(victimId));
    this->m_unk_3504->addShort(static_cast<unsigned short>(weaponId));
    this->m_unk_3504->addByte(static_cast<unsigned char>(xp));
    this->m_unk_3504->addByte(static_cast<unsigned char>(flags));

    if (!FlashManager::GetInstance()->GetHud()) {
        FlashManager::GetInstance()->UpdateScoreBoard();
        return;
    }

    if (victimId == this->m_unk_4) {
        if (victimId != killerId) {
            static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())
                ->AddXPNotification(xp, flags);
        }
    }

    if (victimId == killerId) {
        int notification = (victimId != this->m_unk_4) ? 6 : 5;
        static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())
            ->AddNotification(victimId, notification);
    } else {
        static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())
            ->AddKillNotification(victimId, killerId, weaponId, (flags & 1) != 0);
    }

    EnemySoundsManager::GetInstance()->StopCurrentTalkSound(killerId);
    FlashManager::GetInstance()->UpdateScoreBoard();
}

void MpManager::MP_ChangePlayerTeam(int playerIndex)
{
    if (this->m_unk_4510[playerIndex]->m_unk_1C)
        return;

    int team1Count = 0;
    int team2Count = 0;
    MP_GetNumberOfPlayersPerTeam(team1Count, team2Count);

    int currentTeam = this->m_unk_4510[playerIndex]->m_unk_18;
    int newTeam;
    if (currentTeam == 1) {
        if (team1Count <= 1)
            return;
        newTeam = 2;
        if (team2Count > 5)
            return;
    } else if (currentTeam == 2) {
        if (team2Count <= 1)
            return;
        newTeam = 1;
        if (team1Count > 5)
            return;
    } else {
        return;
    }

    CDamage damage;
    damage.m_unk_0 = 1000.0f;
    damage.m_unk_4 = 0;
    damage.m_unk_8 = -1;
    damage.m_unk_C = 0;
    damage.m_unk_10 = glitch::core::vector3df(0.0f, 0.0f, 0.0f);
    damage.m_unk_1C = 0;
    damage.m_unk_20 = -1;
    damage.m_unk_24 = 1;
    damage.m_gameObject = NULL;
    damage.m_unk_2C = false;
    damage.m_unk_2D = false;
    damage.m_unk_2E = false;
    damage.m_gameObject = this->m_unk_4510[playerIndex]->m_gameObject;
    this->m_unk_4510[playerIndex]->m_gameObject->ReceiveDamage(damage);
    this->m_unk_4510[playerIndex]->m_unk_1C = true;

    CGameObject *gameObject = this->m_unk_4510[playerIndex]->m_gameObject;
    MP_ServerAddDeadMessage(gameObject, gameObject, -1, 0, 0);
    this->m_unk_4510[playerIndex]->m_unk_18 = newTeam;
    unsigned char *details = MP_GetPlayerDetailsForPlayerId(playerIndex);
    details[0x18] = static_cast<unsigned char>(newTeam);
    MP_ServerAddChangeTeam(playerIndex, newTeam);
}

void MpManager::MP_AddLaunchBulletMessage(const glitch::core::vector3df &position,
    const glitch::core::vector3df &direction, bool flag, int value, void *object)
{
    if (!MpManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 110,
            "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/MultiplayerManager/MpManager.h");
    }
    MpPlayer *player = MpManager::Singleton->GetMpPlayer(
        static_cast<CGameObject *>(object));
    if (!player)
        return;

    PositionVectorLayout *positions =
        reinterpret_cast<PositionVectorLayout *>(&player->m_unk_5C);
    int positionCount = static_cast<int>(
        reinterpret_cast<int>(positions->finish) -
        reinterpret_cast<int>(positions->start)) >> 4;
    if (positionCount <= 0)
        return;

    int lastPositionTime = player->m_unk_5C[positionCount - 1].m_unk_C;
    this->m_unk_3504->addByte(0x18);
    this->m_unk_3504->addInt(lastPositionTime);
    this->m_unk_3504->addByte(static_cast<unsigned char>(player->m_unk_C));
    this->m_unk_3504->addFloat16(position.X);
    this->m_unk_3504->addFloat16(position.Y);
    this->m_unk_3504->addFloat16(position.Z);
    this->m_unk_3504->addFloat16(direction.X);
    this->m_unk_3504->addFloat16(direction.Y);
    this->m_unk_3504->addFloat16(direction.Z);
    this->m_unk_3504->addByte(static_cast<unsigned char>((flag ? 0x80 : 0) | value));
}

void MpManager::MP_ServerAddDamageMessage(CGameObject *object, CDamage damage)
{
    if (!MpManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 110,
            "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/MultiplayerManager/MpManager.h");
    }
    MpPlayer *player = MpManager::Singleton->GetMpPlayer(object);
    if (!player)
        return;

    CArmorManager *armor;
    if (player->m_unk_C == this->m_unk_4) {
        if (!*g_005146a0) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 27,
                "../../src/GameProgress.h");
        }
        armor = (*g_005146a0)->m_upgradesManager.m_armorManager;
    } else {
        armor = this->m_unk_4510[player->m_unk_C]->m_armorManager;
    }

    float health;
    if (armor->IsArmorActive())
        health = player->m_armorManager->GetArmorAmount();
    else
        health = player->m_gameObject->GetHealth();

    this->m_unk_3504->addByte(0x16);
    this->m_unk_3504->addByte(static_cast<unsigned char>(player->m_unk_C));
    this->m_unk_3504->addFloat16(health);
    this->m_unk_3504->addFloat16(damage.m_unk_10.X);
    this->m_unk_3504->addFloat16(damage.m_unk_10.Y);
    this->m_unk_3504->addFloat16(damage.m_unk_10.Z);
    this->m_unk_3504->addByte(static_cast<unsigned char>(damage.m_unk_1C));
}

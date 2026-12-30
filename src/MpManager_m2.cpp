#include "game/CGameObject.h"
#include "game/CLevel.h"
#include "game/Comms.h"
#include "game/CZone.h"
#include "game/CZonesManager.h"
#include "game/FlashManager.h"
#include "game/MpManager.h"
#include "game/MpPlayer.h"
#include "game/PlayerPosition.h"
#include "game/PlayerComponent.h"
#include "game/UDPPacket.h"
#include "game/VoxSoundManager.h"
#include "Menus/HudState.h"
#include "glitch/core/vector3d.h"

extern VoxSoundManager **g_00514678;

namespace {

struct MpPlayerSlot
{
    unsigned char m_unk_0;
    unsigned char m_unk_1[20];
    unsigned char m_unk_15;
    unsigned char m_unk_16;
    unsigned char m_unk_17;
    char m_unk_18;
    unsigned char m_unk_19;
};

struct MpPlayerTimeSlot
{
    int m_unk_0;
    int m_unk_4;
    int m_unk_8;
    int m_unk_C;
    int m_unk_10;
    int m_unk_14;
    int m_unk_18;
};

}

void MpManager::MP_ClientSendPositionsMessage()
{
    UDPPacket *packet = new UDPPacket(0x1c);
    MpPlayer *player = this->m_unk_4510[this->m_unk_4];
    int positionCount = static_cast<int>(player->m_unk_5C.size());
    if (positionCount <= 0)
        return;

    PlayerComponent *playerComponent = static_cast<PlayerComponent *>(
        player->m_gameObject->GetComponent(0x21));
    int heading = static_cast<int>(
        this->m_unk_4510[this->m_unk_4]->m_gameObject->m_unk_64.Z / 359.0f * 255.0f);
    float aimPitch = playerComponent->GetAimPitch();
    int zoneId = this->m_unk_4510[this->m_unk_4]->m_gameObject->m_unk_CC->m_unk_44;
    int zoneIndex = CLevel::GetLevel()->GetZonesManager()->FindZoneIndex(zoneId);

    packet->addByte(0x15);
    int lastIndex = positionCount - 1;
    packet->addInt(player->m_unk_5C[lastIndex].m_unk_C);
    packet->addByte(static_cast<unsigned char>((zoneIndex << 4) | this->m_unk_4));
    packet->addByte(this->m_unk_4510[this->m_unk_4]->m_unk_94);
    packet->addFloat16(player->m_unk_5C[lastIndex].m_unk_0.X);
    packet->addFloat16(player->m_unk_5C[lastIndex].m_unk_0.Y);
    packet->addFloat16(player->m_unk_5C[lastIndex].m_unk_0.Z);
    packet->addByte(static_cast<unsigned char>(heading));
    packet->addByte(static_cast<unsigned char>(
        (static_cast<int>(aimPitch * 0.5f) + 0x2d) | ((zoneIndex >> 4) << 7)));
    packet->packMessage();
    if (packet->isPacketError()) {
        this->m_comms->CommsLog(3,
            "MP_ClientSendPositionsMessage: sendPosRot memory overflow\n");
    }

    unsigned int messageLen = static_cast<unsigned int>(packet->getMessageLen());
    unsigned char *messageBody = packet->m_messageBody;
    Comms *comms = this->m_comms;
    if (comms->PutMessageInQueue(messageBody, messageLen, 0, false, false, false) < 0) {
        this->m_comms->CommsLog(3,
            "MP_ClientSendPositionsMessage: sendPosRot message failed\n");
    }
    delete packet;
}

void MpManager::MP_ServerSendPings(int targetDevice)
{
    UDPPacket *packet = new UDPPacket(0x27);
    packet->addByte(0xc);
    unsigned char connectedDevices = static_cast<unsigned char>(
        this->m_comms->GetConnectedDevicesNo());
    packet->addByte(connectedDevices);

    MpPlayerSlot *slots = reinterpret_cast<MpPlayerSlot *>(&this->m_unk_398);
    for (int deviceId = 0; deviceId < 30; ++deviceId) {
        if (!this->m_comms->IsDeviceConnected(deviceId))
            continue;

        packet->addByte(static_cast<unsigned char>(deviceId));
        unsigned char pingByte = static_cast<unsigned char>(
            this->m_comms->m_unk_14C[deviceId]);
        packet->addByte(pingByte);
        int pingValue = this->m_comms->m_unk_14C[deviceId];
        for (int slotIndex = 0; slotIndex < 12; ++slotIndex) {
            if (static_cast<signed char>(slots[slotIndex].m_unk_15) == deviceId)
                slots[slotIndex].m_unk_16 = static_cast<unsigned char>(pingValue);
        }
    }

    packet->packMessage();
    if (packet->isPacketError()) {
        this->m_comms->CommsLog(3,
            "MP_ServerSendPings: playersPings memory overflow\n");
    }

    unsigned char *messageBody = packet->m_messageBody;
    Comms *comms = this->m_comms;
    if (comms->PutMessageInQueue(messageBody, 0x27,
            static_cast<unsigned char>(targetDevice), false, false, false) < 0) {
        this->m_comms->CommsLog(3,
            "MP_ServerSendPings: playersPings message failed\n");
    }
    delete packet;
}

void MpManager::MP_ResetGameDetails()
{
    this->m_unk_4 = -1;
    this->m_unk_8 = -1;
    this->m_unk_C = 0;
    this->m_unk_10 = 0;
    this->m_unk_14 = 0;
    this->m_unk_18 = -1;
    this->m_unk_1C = 1;
    this->m_unk_20 = 0;
    this->m_unk_24 = 0;
    this->m_unk_34F8 = false;
    this->m_unk_2C = 0;
    this->m_unk_30 = 0;
    this->m_unk_36 = true;
    this->m_unk_38 = 0;
    this->m_unk_3C = 0;
    this->m_unk_40 = 0;
    this->m_unk_44 = -1;
    this->m_unk_48 = 0;
    this->m_unk_34 = false;
    this->m_unk_4529 = false;
    this->m_unk_4524 = -1;
    this->m_unk_34FC = -1;

    for (int i = 0; i < 30; ++i)
        this->m_unk_4FE[i] = false;

    this->m_unk_3500 = false;
    this->m_unk_451C = false;
    this->m_unk_51C = 0;
    this->m_unk_4C = 0;
    this->m_unk_4D4 = 0;

    for (int i = 0; i < 30; ++i) {
        this->m_unk_4E0[i] = false;
        this->m_unk_3408[i] = -1;
        this->m_unk_3480[i] = 0;
    }

    MpPlayerSlot *slots = reinterpret_cast<MpPlayerSlot *>(&this->m_unk_398);
    for (int i = 0; i < 12; ++i) {
        slots[i].m_unk_0 = 0;
        for (int byte = 0; byte < 20; ++byte)
            slots[i].m_unk_1[byte] = 0;
        slots[i].m_unk_15 = 0xff;
        slots[i].m_unk_16 = 0xff;
        slots[i].m_unk_17 = 0xff;
        slots[i].m_unk_18 = static_cast<char>(0xff);
        slots[i].m_unk_19 = 0xff;
    }

    MpPlayerTimeSlot *timeSlots = reinterpret_cast<MpPlayerTimeSlot *>(&this->m_unk_50);
    for (int i = 0; i < 30; ++i) {
        timeSlots[i].m_unk_0 = 0;
        timeSlots[i].m_unk_4 = 0;
        timeSlots[i].m_unk_8 = 0;
        timeSlots[i].m_unk_C = 0;
        timeSlots[i].m_unk_10 = 0;
        timeSlots[i].m_unk_14 = -1;
        timeSlots[i].m_unk_18 = 0;
    }
}

void MpManager::MP_GetClosestEnemyAndFriendDistTo(int team,
    const glitch::core::vector3df &position, float &friendDist, float &enemyDist)
{
    enemyDist = 3.4028235e+38f;
    friendDist = 3.4028235e+38f;

    if (this->m_unk_C == 2) {
        int enemyTeam = (team == 1) ? 2 : 1;
        for (int playerId = 0; playerId < 12; ++playerId) {
            if (this->MP_GetPlayerDetailsForPlayerId(playerId)[0x15] == 0xff)
                continue;

            MpPlayer *player = this->m_unk_4510[playerId];
            CGameObject *gameObject = player->m_gameObject;
            if (!gameObject->m_unk_13C || player->m_unk_1C)
                continue;

            float deltaX = position.X - gameObject->m_unk_58.X;
            float deltaY = position.Y - gameObject->m_unk_58.Y;
            float deltaZ = position.Z - gameObject->m_unk_58.Z;
            float distance = __builtin_sqrtf(
                deltaX * deltaX + deltaY * deltaY + deltaZ * deltaZ);
            int playerTeam = player->m_unk_18;
            if (playerTeam == enemyTeam) {
                if (distance < enemyDist)
                    enemyDist = distance;
            } else if (playerTeam == team) {
                if (distance < friendDist)
                    friendDist = distance;
            }
        }
        return;
    }

    for (int playerId = 0; playerId < 12; ++playerId) {
        if (this->MP_GetPlayerDetailsForPlayerId(playerId)[0x15] == 0xff)
            continue;

        MpPlayer *player = this->m_unk_4510[playerId];
        CGameObject *gameObject = player->m_gameObject;
        if (!gameObject->m_unk_13C || player->m_unk_1C)
            continue;

        float deltaX = position.X - gameObject->m_unk_58.X;
        float deltaY = position.Y - gameObject->m_unk_58.Y;
        float deltaZ = position.Z - gameObject->m_unk_58.Z;
        float distance = __builtin_sqrtf(
            deltaX * deltaX + deltaY * deltaY + deltaZ * deltaZ);
        if (distance < enemyDist)
            enemyDist = distance;
    }
}

void MpManager::MP_ModifyPlayerDetailsWithDevice(char *name, int deviceId)
{
    int defaultTeam = this->MP_GetPlayerDefaultTeam(-1);
    MpPlayerSlot *slots = reinterpret_cast<MpPlayerSlot *>(&this->m_unk_398);

    for (int i = 0; i < 12; ++i) {
        if (static_cast<signed char>(slots[i].m_unk_15) == deviceId) {
            if (name != NULL) {
                for (int byte = 0; byte < 20; ++byte)
                    slots[i].m_unk_1[byte] = static_cast<unsigned char>(name[byte]);
            }
            this->m_comms->CommsLog(1,
                "MpManager: added allready %s, device %d, player %d\n",
                name, deviceId,
                static_cast<int>(static_cast<signed char>(slots[i].m_unk_17)));
            return;
        }
    }

    for (int i = 0; i < 12; ++i) {
        if (slots[i].m_unk_0 == 1 && slots[i].m_unk_15 == 0xff &&
            static_cast<signed char>(slots[i].m_unk_18) == defaultTeam) {
            slots[i].m_unk_15 = static_cast<unsigned char>(deviceId);
            if (name != NULL) {
                for (int byte = 0; byte < 20; ++byte)
                    slots[i].m_unk_1[byte] = static_cast<unsigned char>(name[byte]);
            }
            this->m_comms->CommsLog(1,
                "MpManager: MP_AddPlayerDetails %s, device %d, player %d, team &d\n",
                name, deviceId,
                static_cast<int>(static_cast<signed char>(slots[i].m_unk_17)),
                static_cast<int>(static_cast<signed char>(slots[i].m_unk_18)));
            return;
        }
    }

    for (int i = 0; i < 12; ++i) {
        if (slots[i].m_unk_0 == 1 && slots[i].m_unk_15 == 0xff) {
            slots[i].m_unk_15 = static_cast<unsigned char>(deviceId);
            if (name != NULL) {
                for (int byte = 0; byte < 20; ++byte)
                    slots[i].m_unk_1[byte] = static_cast<unsigned char>(name[byte]);
            }
            this->m_comms->CommsLog(1,
                "MpManager: MP_AddPlayerDetails %s, device %d, player %d\n",
                name, deviceId,
                static_cast<int>(static_cast<signed char>(slots[i].m_unk_17)),
                static_cast<int>(static_cast<signed char>(slots[i].m_unk_18)));
            return;
        }
    }

    this->m_comms->CommsLog(3,
        "MpManager: MP_AddPlayerDetails failed - no empty slot for %s!\n",
        name);
}

void MpManager::MP_Update321GoTimer(int deltaTime)
{
    int timer = this->m_unk_38;
    if (timer <= 0) {
        if (timer != -1)
            return;

        InitPostEffect();
        Menus::HudState *hud = static_cast<Menus::HudState *>(
            FlashManager::GetInstance()->GetHud());
        hud->ShowWaitingText(true, false);
        return;
    }

    if (timer > 0x157c) {
        if (this->m_unk_3C == 5) {
            Menus::HudState *hud = static_cast<Menus::HudState *>(
                FlashManager::GetInstance()->GetHud());
            hud->ShowWaitingText(false, false);
            this->m_unk_3C = 4;
            timer = this->m_unk_38;
        }
    } else if (timer > 0xfa0) {
        if (this->m_unk_3C == 4) {
            Menus::HudState *hud = static_cast<Menus::HudState *>(
                FlashManager::GetInstance()->GetHud());
            hud->ShowWaitingText(false, true);
            Menus::HudState *hud321 = static_cast<Menus::HudState *>(
                FlashManager::GetInstance()->GetHud());
            hud321->Show321(true, "3");
            glitch::core::vector3df position(0.0f, 0.0f, 0.0f);
            if (!*g_00514678) {
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d,
                    "../../src/IO/Audio/VoxSoundManager.h");
            }
            (*g_00514678)->Play("sfx_counter_321", position, 0, false);
            this->m_unk_3C = 3;
            timer = this->m_unk_38;
        }
    } else if (timer > 0x9c4) {
        if (this->m_unk_3C == 3) {
            Menus::HudState *hud = static_cast<Menus::HudState *>(
                FlashManager::GetInstance()->GetHud());
            hud->Show321(true, "2");
            glitch::core::vector3df position(0.0f, 0.0f, 0.0f);
            if (!*g_00514678) {
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d,
                    "../../src/IO/Audio/VoxSoundManager.h");
            }
            (*g_00514678)->Play("sfx_counter_321", position, 0, false);
            this->m_unk_3C = 2;
            timer = this->m_unk_38;
        }
    } else if (timer > 0x3e8) {
        if (this->m_unk_3C == 2) {
            Menus::HudState *hud = static_cast<Menus::HudState *>(
                FlashManager::GetInstance()->GetHud());
            hud->Show321(true, "1");
            glitch::core::vector3df position(0.0f, 0.0f, 0.0f);
            if (!*g_00514678) {
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d,
                    "../../src/IO/Audio/VoxSoundManager.h");
            }
            (*g_00514678)->Play("sfx_counter_321", position, 0, false);
            this->m_unk_3C = 1;
            timer = this->m_unk_38;
        }
    } else {
        if (this->m_unk_3C == 1) {
            Menus::HudState *hud = static_cast<Menus::HudState *>(
                FlashManager::GetInstance()->GetHud());
            hud->Show321(true, NULL);
            glitch::core::vector3df position(0.0f, 0.0f, 0.0f);
            if (!*g_00514678) {
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d,
                    "../../src/IO/Audio/VoxSoundManager.h");
            }
            (*g_00514678)->Play("sfx_counter_start", position, 0, false);
            this->m_unk_3C = 0;
            timer = this->m_unk_38;
        }
    }

    this->m_unk_38 = timer - deltaTime;
    if (this->m_unk_38 < 0) {
        Menus::HudState *hud = static_cast<Menus::HudState *>(
            FlashManager::GetInstance()->GetHud());
        hud->Show321(false, "");
        this->m_unk_38 = 0;
    }
}

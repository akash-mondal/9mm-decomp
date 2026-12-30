#include "game/COnline.h"
#include "game/Comms.h"
#include "game/MpManager.h"
#include "game/MpPlayer.h"
#include "game/MpProfile.h"
#include "game/UDPPacket.h"
#include "game/VoxSoundManager.h"
#include "game/XPlayerLeaderBoard.h"
#include "game/XPlayerManager.h"
#include "glitch/core/vector3d.h"

extern int S_GetTime();
extern int random(int, int);
extern VoxSoundManager **g_00514678;
extern unsigned int *g_00514560;
extern MpProfile **g_005146ac;
extern XPlayerManager **g_00514654;

namespace {

extern const char *MP_MUSIC[40];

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

}

void MpManager::MP_PlayMusic(int musicState)
{
    if (musicState == 1) {
        this->m_unk_44 = 0;
        glitch::core::vector3df position(0.0f, 0.0f, 0.0f);
        const char *music = MP_MUSIC[this->m_unk_8 * 10];
        if (!*g_00514678) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d,
                "../../src/IO/Audio/VoxSoundManager.h");
        }
        (*g_00514678)->Play(music, position, 0, false);
    } else if (musicState == 2) {
        if (this->m_unk_44 >= 0) {
            const char *oldMusic = MP_MUSIC[this->m_unk_8 * 10 + this->m_unk_44];
            if (oldMusic) {
                if (!*g_00514678) {
                    printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d,
                        "../../src/IO/Audio/VoxSoundManager.h");
                }
                (*g_00514678)->Stop(oldMusic, 800);
            }
        }
        this->m_unk_44 = 9;
        glitch::core::vector3df position(0.0f, 0.0f, 0.0f);
        const char *music = MP_MUSIC[this->m_unk_8 * 10 + 9];
        if (!*g_00514678) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d,
                "../../src/IO/Audio/VoxSoundManager.h");
        }
        (*g_00514678)->Play(music, position, 0, false);
    }
}

void MpManager::MP_UpdateMusic(int deltaTime)
{
    if (this->m_unk_40 == 4)
        return;

    int matchTimeMinutes = this->m_unk_10;
    int now = S_GetTime();
    int startTime = this->m_unk_4C;
    int timeOffset = this->m_unk_4D4;
    int state = this->m_unk_40;

    if (state == 2)
        return;

    if (timeOffset > 0 &&
        matchTimeMinutes * 60000 - (now - startTime - timeOffset) <= 29999) {
        MP_PlayMusic(2);
        this->m_unk_40 = 2;
        return;
    }

    if (state == 0) {
        MP_PlayMusic(1);
        this->m_unk_40 = 1;
        this->m_unk_48 = 35000;
        this->m_unk_48 -= deltaTime;
        return;
    }

    if (this->m_unk_48 > 0) {
        this->m_unk_48 -= deltaTime;
        return;
    }

    const char *currentMusic = MP_MUSIC[this->m_unk_8 * 10 + this->m_unk_44];
    if (!currentMusic)
        return;
    if (!*g_00514678) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d,
            "../../src/IO/Audio/VoxSoundManager.h");
    }
    if ((*g_00514678)->IsPlaying(currentMusic))
        return;

    this->m_unk_48 = random(30000, 45000);
    this->m_unk_44 = random(1, 8);
    glitch::core::vector3df position(0.0f, 0.0f, 0.0f);
    const char *nextMusic = MP_MUSIC[this->m_unk_8 * 10 + this->m_unk_44];
    if (!*g_00514678) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d,
            "../../src/IO/Audio/VoxSoundManager.h");
    }
    (*g_00514678)->Play(nextMusic, position, 0, false);
}

void MpManager::MP_ServerSendStartGame(int deviceId)
{
    UDPPacket *packet = new UDPPacket(0x1a);
    packet->addByte(0x13);
    packet->addInt(*g_00514560);

    MpPlayerSlot *slots = reinterpret_cast<MpPlayerSlot *>(&this->m_unk_398);
    int playerIndex = -1;
    for (int i = 0; i < 12; ++i) {
        if (deviceId == static_cast<signed char>(slots[i].m_unk_15)) {
            playerIndex = slots[i].m_unk_17;
            break;
        }
    }
    if (playerIndex < 0) {
        this->m_comms->CommsLog(3,
            "MpManager: MP_GetPlayerIndexForDevice no playerId for device %d!\n", deviceId);
        playerIndex = 0xff;
    }

    packet->addInt(this->m_unk_4510[playerIndex]->m_unk_4C);
    packet->addInt(this->m_unk_4D4);
    packet->packMessage();
    if (packet->isPacketError()) {
        this->m_comms->CommsLog(3,
            "MP_ServerSendStartGame: sendStart memory overflow\n");
    }

    unsigned int messageLen = packet->getMessageLen();
    unsigned char *messageBody = packet->m_messageBody;
    if (this->m_comms->PutMessageInQueue(messageBody, messageLen,
            static_cast<unsigned char>(deviceId), false, false, false) < 0) {
        this->m_comms->CommsLog(3,
            "MP_ServerSendStartGame: sendStart message failed\n");
    }

    delete packet;
}

void MpManager::MP_ServerSendPlayerInfo(int deviceId, bool skipPlayerRefresh)
{
    UDPPacket *packet = new UDPPacket(0x122);
    packet->addByte(0xf);

    MpPlayerSlot *slots = reinterpret_cast<MpPlayerSlot *>(&this->m_unk_398);
    if (!skipPlayerRefresh) {
        int playerIndex = -1;
        for (int i = 0; i < 12; ++i) {
            if (deviceId == static_cast<signed char>(slots[i].m_unk_15)) {
                playerIndex = slots[i].m_unk_17;
                break;
            }
        }
        if (playerIndex < 0) {
            this->m_comms->CommsLog(3,
                "MpManager: MP_GetPlayerIndexForDevice no playerId for device %d!\n", deviceId);
            playerIndex = 0xff;
        }

        unsigned char *details = MP_GetPlayerDetailsForPlayerId(playerIndex);
        this->m_unk_4510[playerIndex]->m_unk_18 = static_cast<signed char>(details[0x18]);
    }

    for (int i = 0; i < 12; ++i) {
        packet->addByte(slots[i].m_unk_0);
        packet->addByte(slots[i].m_unk_15);
        packet->addByte(slots[i].m_unk_17);
        packet->addBytes(slots[i].m_unk_1, 0x14);
    }

    packet->packMessage();
    if (packet->isPacketError()) {
        this->m_comms->CommsLog(3,
            "MP_ServerSendPlayerInfo: playerInfo memory overflow\n");
    }

    if (this->m_comms->PutMessageInQueue(packet->m_messageBody, 0x122,
            static_cast<unsigned char>(deviceId), true, false, false) < 0) {
        this->m_comms->CommsLog(3,
            "MP_ServerSendPlayerInfo: playerInfo message failed\n");
    }

    delete packet;
}

void MpManager::MP_ServerSendGameInfo(int deviceId)
{
    UDPPacket *packet = new UDPPacket(0x17);
    packet->addByte(0xe);

    MpPlayerSlot *slots = reinterpret_cast<MpPlayerSlot *>(&this->m_unk_398);
    int playerIndex = -1;
    for (int i = 0; i < 12; ++i) {
        if (deviceId == static_cast<signed char>(slots[i].m_unk_15)) {
            playerIndex = slots[i].m_unk_17;
            break;
        }
    }
    if (playerIndex < 0) {
        this->m_comms->CommsLog(3,
            "MpManager: MP_GetPlayerIndexForDevice no playerId for device %d!\n", deviceId);
        playerIndex = 0xff;
    }

    packet->addByte(static_cast<unsigned char>(playerIndex));
    packet->addByte(static_cast<unsigned char>(this->m_unk_8));
    packet->addByte(static_cast<unsigned char>(this->m_unk_C));
    packet->addByte(static_cast<unsigned char>(this->m_unk_18));
    packet->addByte(static_cast<unsigned char>(this->m_unk_10));
    packet->addByte(static_cast<unsigned char>(this->m_unk_14));
    packet->addByte(static_cast<unsigned char>(this->m_unk_1C));
    packet->addByte(static_cast<unsigned char>(this->m_unk_24));
    packet->addByte(static_cast<unsigned char>(this->m_unk_28));

    packet->packMessage();
    if (packet->isPacketError()) {
        this->m_comms->CommsLog(3,
            "MP_ServerSendGameInfo: gameInfo memory overflow\n");
    }

    if (this->m_comms->PutMessageInQueue(packet->m_messageBody, 0x17,
            static_cast<unsigned char>(deviceId), true, false, false) < 0) {
        this->m_comms->CommsLog(3,
            "MP_ServerSendGameInfo: gameInfo message failed\n");
    }

    delete packet;
}

void MpManager::MP_SendPlayerState(int playerIndex)
{
    UDPPacket *packet = new UDPPacket(0x13);
    packet->addByte(0x11);
    packet->addByte(static_cast<unsigned char>(playerIndex));

    if (this->m_unk_4 == playerIndex) {
        MpPlayer *player = this->m_unk_4510[playerIndex];
        int playerXp;
        if (this->m_comms->IsLocal()) {
            if (!*g_005146ac) {
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x11,
                    "../../src/MultiplayerManager/MpProfile.h");
            }
            playerXp = (*g_005146ac)->m_unk_20;
        } else {
            if (!*g_00514654) {
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xc9,
                    "../../src/IO/Network/XplayerManager/XplayerManager.h");
            }
            XPlayerLeaderBoard *leaderboard = static_cast<XPlayerLeaderBoard *>(
                (*g_00514654)->m_online->m_unk_4);
            playerXp = leaderboard->getCurrentPlayerLeaderboardXP();
        }
        player->m_unk_34 = playerXp;
    }

    packet->addInt(this->m_unk_4510[playerIndex]->m_unk_34);
    packet->packMessage();
    if (packet->isPacketError()) {
        this->m_comms->CommsLog(3,
            "MP_SendPlayerState: finishLoad memory overflow\n");
    }

    unsigned int messageLen = packet->getMessageLen();
    unsigned char *messageBody = packet->m_messageBody;
    if (this->m_comms->PutMessageInQueue(messageBody, messageLen, 0xff, true, false, false) < 0) {
        this->m_comms->CommsLog(3,
            "MP_SendPlayerState: clientData message failed\n");
    }

    delete packet;
}

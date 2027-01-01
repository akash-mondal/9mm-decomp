// The original file was compiled with its absolute path, which only reaches the header next to it.
#define SOURCE_ROOT "/Developer/Gameloft/9mm/trunk/prj/MacOsx/"

#include "game/MpManager.h"
#undef SOURCE_ROOT
#define SOURCE_ROOT ""
#define XPLAYER_MANAGER_H "../../src/IO/Network/XplayerManager/XplayerManager.h"
#include "Menus/ConfrimForActionMenuState.h"
#include "Menus/HudState.h"
#include "functions.h"
#include "game/Application.h"
#include "game/CArmorManager.h"
#include "game/CBulletComponent.h"
#include "game/CBulletsManager.h"
#include "game/CDamage.h"
#include "game/CEffectComponent.h"
#include "game/CGLLive.h"
#include "game/CGameCamera.h"
#include "game/CGameObject.h"
#include "game/CGameProgress.h"
#include "game/CLevel.h"
#include "game/COnline.h"
#include "game/C9mmSceneManager.h"
#include "game/CPickableComponent.h"
#include "game/CPlayerBaseComponent.h"
#include "game/CWeaponComponent.h"
#include "game/CWeaponManager.h"
#include "game/CZone.h"
#include "game/CZonesManager.h"
#include "game/Comms.h"
#include "game/EnemySoundsManager.h"
#include "game/FlashManager.h"
#include "game/GS_InGameConnectionLost.h"
#include "game/GamePacket.h"
#include "game/MenuFX.h"
#include "game/MpPlayer.h"
#include "game/MpProfile.h"
#include "game/MyMenuFX.h"
#include "game/PlayerComponent.h"
#include "game/PlayerPosition.h"
#include "game/RemotePlayerComponent.h"
#include "game/ReplicatedObject.h"
#include "game/UDPPacket.h"
#include "game/VoxSoundManager.h"
#include "game/XPlayerLeaderBoard.h"
#include "game/XPlayerManager.h"
#include "glitch/IDevice.h"
#include "glitch/core/line3d.h"
#include "glitch/core/triangle3d.h"
#include "glitch/video/CNullDriver.h"
#include "globals.h"
#include <cmath>
#include <cstring>
#include <deque>
#include <vector>
#include "game/CComponentWeapon.h"

#define MP_ASSERT(condition, line)                                                 \
    if (!(condition))                                                              \
    printf("assert %s failed(%d) %s\n", #condition, line,                          \
        "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/MultiplayerManager/MpManager.cpp")

extern "C" bool MP_IsWLanEnabled();

enum
{
    MP_MAX_PLAYERS = 12,
    MP_MAX_DEVICES = 30,
    MP_NAME_LENGTH = 20,
    MP_ALL_DEVICES = 0xff,
    MP_EMPTY_MESSAGE_LENGTH = 13,
    MP_BUFFER_SIZE = 0x800,
    MP_MAX_LEVEL = 72,
    MP_CLOCK_SAMPLES = 50
};

enum MpConnectionType
{
    MP_CONNECTION_ONLINE = 1,
    MP_CONNECTION_WIFI = 2,
    MP_CONNECTION_BLUETOOTH = 3
};

enum MpGameMode
{
    MP_MODE_DEATHMATCH = 1,
    MP_MODE_TEAM = 2
};

enum MpMusicState
{
    MP_MUSIC_NONE,
    MP_MUSIC_PLAYING,
    MP_MUSIC_OUTRO,
    MP_MUSIC_RESUMED,
    MP_MUSIC_STOPPED
};

enum MpComponent
{
    COMPONENT_BULLET = 0x1a,
    COMPONENT_PLAYER = 0x21,
    COMPONENT_REMOTE_PLAYER = 0x22,
    COMPONENT_PICKABLE = 0x36,
    COMPONENT_EFFECT = 0x47
};

enum MpNotification
{
    NOTIFICATION_JOINED = 1,
    NOTIFICATION_LEFT = 2,
    NOTIFICATION_CHANGED_TEAM = 4,
    NOTIFICATION_SUICIDE = 5,
    NOTIFICATION_PLAYER_SUICIDE = 6
};

enum MpMessage
{
    MP_MESSAGE_TIMESYNC = 4,
    MP_MESSAGE_REQ_CLOCK = 5,
    MP_MESSAGE_CLOCK = 6,
    MP_MESSAGE_QUIT = 9,
    MP_MESSAGE_PLAYER_HAS_QUIT = 10,
    MP_MESSAGE_PINGS = 12,
    MP_MESSAGE_GAME_INFO = 14,
    MP_MESSAGE_PLAYER_INFO = 15,
    MP_MESSAGE_GAME_STATE = 16,
    MP_MESSAGE_PLAYER_STATE = 17,
    MP_MESSAGE_PLAYER_STATISTICS = 18,
    MP_MESSAGE_START_GAME = 19,
    MP_MESSAGE_NEW_PLAYER = 20,
    MP_MESSAGE_POSITION = 21,
    MP_MESSAGE_DAMAGE = 22,
    MP_MESSAGE_HELP_TAUNT = 23,
    MP_MESSAGE_LAUNCH_BULLET = 24,
    MP_MESSAGE_BULLET_EFFECT = 25,
    MP_MESSAGE_START_JUMP = 26,
    MP_MESSAGE_DEAD = 27,
    MP_MESSAGE_RESPAWN = 28,
    MP_MESSAGE_REQUEST_RESPAWN = 29,
    MP_MESSAGE_RELOAD_WEAPON = 30,
    MP_MESSAGE_CHANGE_WEAPON = 31,
    MP_MESSAGE_SWAP_WEAPON = 32,
    MP_MESSAGE_PICK_UP_ITEM = 33,
    MP_MESSAGE_CREATE_OBJECT = 34,
    MP_MESSAGE_REQUEST_CHANGE_TEAM = 35,
    MP_MESSAGE_CHANGE_TEAM = 36,
    MP_MESSAGE_START_MATCH = 37,
    MP_MESSAGE_ACTIVATE_PERK = 38,
    MP_MESSAGE_ACTIVATE_ARMOR = 39,
    MP_MESSAGE_DESTROY_ARMOR = 40,
    MP_MESSAGE_END_GAME = 41,
    MP_MESSAGE_TIME_OFFSET = 42,
    MP_MESSAGE_ENABLE_PLAYER = 43
};

static inline int GetPlayerVoice(RemotePlayerComponent *remotePlayer)
{
    int index = remotePlayer->m_unk_7C;
    return CLevel::GetLevel()->m_unk_E0[index];
}

namespace {

const int PLAYER_LEVEL_REQUIREMENT[MP_MAX_LEVEL] = {
    80, 200, 400, 600, 800, 1100, 1400, 1700, 2000, 2400,
    2800, 3200, 3600, 4000, 5600, 7200, 9200, 11200, 11800, 12400,
    13400, 14400, 15800, 17200, 19000, 20800, 23400, 26000, 27200, 28400,
    30000, 31600, 33600, 35600, 38400, 41200, 44400, 47600, 49400, 51200,
    53400, 55600, 58200, 60800, 64200, 67600, 71800, 76000, 78600, 81200,
    85000, 88800, 93800, 98800, 105200, 111600, 124400, 137200, 150000, 169200,
    188400, 198000, 226800, 255600, 298800, 342000, 363600, 428400, 493200, 558000,
    655200, 0
};

// intro, eight pieces while the match runs, outro for every map
extern const char *const MP_MUSIC[40] = {
    "m_mp_suburbs_intro", "m_mp_ambiant_1", "m_mp_ambiant_2", "m_mp_ambiant_3", "m_mp_ambiant_4",
    "m_mp_ambiant_5", "m_mp_ambiant_6", "m_mp_ambiant_7", "m_mp_ambiant_8", "m_mp_suburbs_outro",
    "m_mp_train_depot_intro", "m_mp_ambiant_1", "m_mp_ambiant_2", "m_mp_ambiant_3", "m_mp_ambiant_4",
    "m_mp_ambiant_5", "m_mp_ambiant_6", "m_mp_ambiant_7", "m_mp_ambiant_8", "m_mp_train_depot_outro",
    "m_mp_latin_barrio_intro", "m_mp_ambiant_1", "m_mp_ambiant_2", "m_mp_ambiant_3", "m_mp_ambiant_4",
    "m_mp_ambiant_5", "m_mp_ambiant_6", "m_mp_ambiant_7", "m_mp_ambiant_8", "m_mp_latin_barrio_outro",
    "m_mp_jail_intro", "m_mp_ambiant_1", "m_mp_ambiant_2", "m_mp_ambiant_3", "m_mp_ambiant_4",
    "m_mp_ambiant_5", "m_mp_ambiant_6", "m_mp_ambiant_7", "m_mp_ambiant_8", "m_mp_jail_outro"
};

}

MpManager *MpManager::Singleton;

static inline bool IsInactive(MpPlayer *player)
{
    return !player->m_gameObject->m_unk_13C || player->m_unk_1C;
}

const char *MpManager::MP_GetOutroMusic() const
{
    return MP_MUSIC[m_unk_8 * 10 + 9];
}

bool MpManager::MP_ClientSync()
{
    MP_HandleIncomingMessages();
    if (m_unk_51C)
        return m_unk_51C == 2;

    MP_SendPlayerState(m_unk_4);
    m_unk_51C = 1;
    return false;
}

void MpManager::MP_HandleIncomingMessages()
{
    unsigned int size;
    unsigned char device;
    int *data;
    while ((data = m_comms->RecvData(size, device)) != 0) {
        GamePacket *packet = new GamePacket(reinterpret_cast<unsigned char *>(data), size);
        int message = packet->getByte();
        bool noPlayers = m_unk_4510.empty();
        bool started = m_unk_51C == 2;

        switch (static_cast<unsigned char>(message)) {
        case MP_MESSAGE_PLAYER_STATE: {
            if (noPlayers)
                return;
            int playerId = packet->getByte();
            int experience = packet->getInt();
            if (m_unk_4 != playerId) {
                m_unk_4510[playerId]->ResetStatistics();
                m_unk_4510[playerId]->m_unk_34 = experience;
            }
            if (m_comms->m_unk_3C) {
                m_unk_3408[device] = 0;
                m_unk_4510[playerId]->m_unk_74 = S_GetTime() - GetInstance()->m_unk_4C;
                MP_SendPlayerState(playerId);
                MP_ServerSyncReplicatedObjects(device);
                m_comms->CommsLog(1, "MP_HandleIncomingMessages received client %d data\n", playerId);
            }
            FlashManager::GetInstance()->UpdateScoreBoard();
            break;
        }

        case MP_MESSAGE_GAME_STATE: {
            m_unk_2C[0] = packet->getByte();
            m_unk_2C[1] = packet->getByte();
            for (int i = 0; i < MP_MAX_PLAYERS; ++i) {
                int used = packet->getByte();
                int playerId = packet->getByte();
                int team = packet->getByte();
                int playerDevice = packet->getByte();
                int weapon = packet->getShort();
                m_unk_4510[playerId]->m_unk_18 = team;
                m_unk_4510[playerId]->m_unk_8 = packet->getByte();
                m_unk_4510[playerId]->m_unk_34 = packet->getInt();
                m_unk_4510[playerId]->m_unk_38 = packet->getShort();
                m_unk_4510[playerId]->m_unk_3C = packet->getShort();
                if (used == 1) {
                    m_playerInfos[i].m_unk_0 = 1;
                    m_playerInfos[i].m_unk_18 = team;
                    m_playerInfos[i].m_unk_15 = playerDevice;
                    if (m_unk_4 != playerId) {
                        if (GetInstance()->MP_IsPlayerAssigned(playerId))
                            GetInstance()->m_unk_4510[playerId]->m_gameObject->Enable(true);
                        else
                            MP_RemoveGamePlayer(playerId);
                        m_unk_4510[playerId]->GetRemotePlayerComponent()->SwapWeapon(weapon);
                    }
                }
            }
            FlashManager::GetInstance()->UpdateScoreBoard();
            break;
        }

        case MP_MESSAGE_REQ_CLOCK:
            MP_SendClock(packet->getByte(), S_GetTime());
            break;

        case MP_MESSAGE_CLOCK: {
            int sample = packet->getByte();
            int remoteTime = packet->getInt();
            int elapsed = S_GetTime() - m_unk_4C;
            m_unk_1C98[device][sample] = (elapsed - m_unk_528[device][sample]) / 2 - remoteTime;
            m_unk_528[device][sample] += elapsed;
            break;
        }

        case MP_MESSAGE_TIMESYNC:
            if (!m_comms->m_unk_3C) {
                m_comms->InitRtt(0, packet->getInt());
                m_unk_4C = -packet->getInt();
            } else {
                m_comms->CommsLog(2, "MP_HandleIncomingMessages server received MP_MESSAGE_TIMESYNC\n");
            }
            break;

        case MP_MESSAGE_PINGS: {
            int count = packet->getByte();
            for (int i = 0; i != count; ++i) {
                int ping = packet->getByte();
                int pingDevice = packet->getByte();
                for (int j = 0; j < MP_MAX_PLAYERS; ++j) {
                    int playerDevice = m_playerInfos[j].m_unk_15;
                    if (pingDevice == playerDevice)
                        m_playerInfos[j].m_unk_16 = ping;
                }
            }
            int serverPing = m_comms->m_unk_14C[0];
            for (int i = 0; i < MP_MAX_PLAYERS; ++i) {
                if (m_playerInfos[i].m_unk_15 == 0)
                    m_playerInfos[i].m_unk_16 = serverPing;
            }
            break;
        }

        case MP_MESSAGE_QUIT: {
            const char *name = MP_GetPlayerNameForDevice(device);
            if (name)
                AddNewConnectionMsg(name, 2);
            MP_RemovePlayer(device);
            m_comms->CommsLog(1, "MpManager: Received MP_MESSAGE_QUIT\n");
            break;
        }

        case MP_MESSAGE_PLAYER_HAS_QUIT: {
            int playerId = packet->getByte();
            AddNewConnectionMsg(reinterpret_cast<char *>(m_playerInfos[playerId].m_name), 2);
            if (m_unk_4 != playerId && FlashManager::GetInstance()->GetHud())
                static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->AddNotification(playerId, NOTIFICATION_LEFT);
            MP_RemoveGamePlayer(playerId);
            m_comms->CommsLog(1, "MpManager: Received MP_MESSAGE_PLAYER_HAS_QUIT\n");
            break;
        }

        case MP_MESSAGE_START_GAME:
            m_unk_51C = 2;
            g_nRandomSeed = packet->getInt();
            m_unk_4510[m_unk_4]->m_unk_4C = packet->getInt();
            m_unk_4D4 = packet->getInt();
            for (int i = 0; i < MP_MAX_PLAYERS; ++i) {
                MpManager *manager = GetInstance();
                if (!manager->m_comms->m_unk_3C && manager->MP_IsPlayerAssigned(i))
                    GetInstance()->m_unk_4510[i]->m_unk_4C = m_unk_4510[m_unk_4]->m_unk_4C;
            }
            break;

        case MP_MESSAGE_POSITION: {
            int time = packet->getInt();
            unsigned int playerId = packet->getByte();
            int stance = packet->getByte();
            int zone = playerId >> 4;
            playerId &= 0xf;
            glitch::core::vector3df position;
            position.X = packet->getFloat16();
            position.Y = packet->getFloat16();
            position.Z = packet->getFloat16();
            int heading = packet->getByte();
            int pitch = packet->getByte();
            zone |= (pitch >> 7) << 4;
            pitch &= 0x7f;
            if (m_comms->m_unk_3C || (!noPlayers && m_unk_4 != playerId)) {
                PlayerPosition received;
                received.m_unk_0 = position;
                received.m_unk_C = time;
                insertSorted(m_unk_4510[playerId]->m_unk_50, received, 64);
                glitch::core::vector3df rotation(0.0f, 0.0f, 0.0f);
                rotation.Z = heading / 255.0f * 359.0f;
                m_unk_4510[playerId]->m_gameObject->SetRotation(rotation);
                m_unk_4510[playerId]->m_unk_90 = pitch * 2 - 90;
                m_unk_4510[playerId]->m_unk_94 = stance;
                m_unk_4510[playerId]->m_gameObject->ChangeZone(CLevel::GetLevel()->GetZonesManager()->GetZoneFromIndex(zone));
            }
            break;
        }

        case MP_MESSAGE_DAMAGE: {
            if (noPlayers)
                return;
            int playerId = packet->getByte();
            float remainingHealth = packet->getFloat16();
            glitch::core::vector3df direction;
            direction.X = packet->getFloat16();
            direction.Y = packet->getFloat16();
            direction.Z = packet->getFloat16();
            unsigned char shooterId = packet->getByte();

            CArmorManager *armor = m_unk_4 == playerId ? CGameProgress::GetInstance()->m_upgradesManager.m_armorManager
                                                       : m_unk_4510[playerId]->m_armorManager;
            float amount;
            if (armor->IsArmorActive())
                amount = armor->GetArmorAmount() - remainingHealth;
            else
                amount = m_unk_4510[playerId]->m_gameObject->GetHealth() - remainingHealth;
            CDamage damage(amount, 15, 0, 0, direction, shooterId);
            damage.m_gameObject = m_unk_4510[shooterId]->m_gameObject;
            m_unk_4510[playerId]->m_gameObject->ReceiveDamage(damage);

            if (damage.m_unk_1C == m_unk_4)
                CGameProgress::GetInstance()->m_trophyManager.OnHit();
            if (m_unk_4 == playerId) {
                CGameObject *shooter = damage.m_gameObject;
                static_cast<CPlayerBaseComponent *>(CLevel::GetLevel()->GetPlayerBaseComponent())->ShowHurtDirection(shooter);
            }
            break;
        }

        case MP_MESSAGE_HELP_TAUNT: {
            if (!started)
                return;
            int playerId = packet->getByte();
            int taunt = packet->getByte();
            RemotePlayerComponent *remotePlayer = m_unk_4510[playerId]->GetRemotePlayerComponent();
            if (remotePlayer) {
                int voice = GetPlayerVoice(remotePlayer);
                if (m_unk_4 != playerId)
                    EnemySoundsManager::GetInstance()->PlayHelpSound(voice, taunt, m_unk_4510[playerId]->m_gameObject->m_unk_58);
                if (m_comms->m_unk_3C)
                    MP_ClientSendHelpTauntMessage(playerId, voice, taunt);
            }
            break;
        }

        case MP_MESSAGE_LAUNCH_BULLET: {
            if (noPlayers)
                return;
            int time = packet->getInt();
            int playerId = packet->getByte();
            glitch::core::vector3df start(0.0f, 0.0f, 0.0f);
            start.X = packet->getFloat16();
            start.Y = packet->getFloat16();
            start.Z = packet->getFloat16();
            glitch::core::vector3df end(0.0f, 0.0f, 0.0f);
            end.X = packet->getFloat16();
            end.Y = packet->getFloat16();
            end.Z = packet->getFloat16();
            int flags = packet->getByte();
            if (m_unk_4 == playerId)
                break;

            int weapon = flags & 0x1f;
            bool explosive = (flags & 0x80) != 0;
            if (m_comms->m_unk_3C)
                MP_AddLaunchBulletMessage(start, end, explosive, weapon, m_unk_4510[playerId]->m_gameObject);

            RemotePlayerComponent *remotePlayer = m_unk_4510[playerId]->GetRemotePlayerComponent();
            if (!remotePlayer)
                return;
            CWeaponComponent *weaponComponent = remotePlayer->GetWeaponComponent();
            int damageType = weaponComponent->GetWeaponID() == 0x23a1 ? 13 : 15;
            int bulletCount = weaponComponent->m_componentWeapon->m_unk_44;
            if (bulletCount > 1) {
                glitch::core::line3df trajectory(start, end);
                int distance = static_cast<int>(trajectory.getLength());
                for (int i = 0; i < bulletCount; ++i) {
                    glitch::core::line3df ray = trajectory;
                    if (random(0, 100) >= weaponComponent->m_componentWeapon->m_unk_50) {
                        float spread = getRand(-weaponComponent->m_componentWeapon->m_unk_54, weaponComponent->m_componentWeapon->m_unk_54);
                        float radius = sin(spread * glitch::core::DEGTORAD) * distance;
                        glitch::core::vector3df offset(getRand(-1.0f, 1.0f), getRand(-1.0f, 1.0f), getRand(-1.0f, 1.0f));
                        offset.normalize();
                        offset *= radius;
                        ray.end += offset;
                    }
                    glitch::core::vector3df hitPoint;
                    glitch::core::triangle3df hitTriangle;
                    ECollisionTypes collisionType;
                    CLevel::GetLevel()->RayCollision(ray.start, ray.end, hitPoint, hitTriangle, collisionType, true, true);
                    weaponComponent->m_gameObject = m_unk_4510[playerId]->m_gameObject;
                    weaponComponent->LaunchBullet(hitPoint, hitTriangle, collisionType, ray, time, explosive, true);
                }
                remotePlayer->Shoot();
            } else {
                int bulletId = weaponComponent->m_componentWeapon->m_unk_4C;
                CGameObject *bulletObject = CLevel::GetLevel()->GetElementById(bulletId, true, false);
                CBulletComponent *bullet = static_cast<CBulletComponent *>(bulletObject->GetComponent(COMPONENT_BULLET));
                if (bullet) {
                    float damage = weaponComponent->GetWeaponDamage();
                    if (explosive) {
                        damage *= CGameProgress::GetInstance()->m_upgradesManager.m_bulletsManager->GetExplosiveDamageMultiplier(
                            weaponComponent->m_componentWeapon->m_unk_48);
                        damageType = 3;
                    }
                    bullet->m_unk_78 = weapon;
                    bullet->Launch(start, end, false, damageType, m_unk_4510[playerId]->m_gameObject, glitch::core::vector3df(0.0f, 0.0f, 0.0f), time,
                        damage, true, 0, true);
                    remotePlayer->Shoot();
                }
            }
            break;
        }

        case MP_MESSAGE_BULLET_EFFECT: {
            if (noPlayers)
                return;
            int effectId = packet->getShort();
            glitch::core::vector3df position(0.0f, 0.0f, 0.0f);
            position.X = packet->getFloat16();
            position.Y = packet->getFloat16();
            position.Z = packet->getFloat16();
            CGameObject *effectObject = CLevel::GetLevel()->GetElementById(effectId, true, false);
            CEffectComponent *effect = static_cast<CEffectComponent *>(effectObject->GetComponent(COMPONENT_EFFECT));
            if (effect) {
                CGlobalRootSceneNode *root = g_sceneManager->m_globalRootSceneNode;
                root->addChild(effectObject->GetSceneNode());
                effectObject->SetPosition(position);
                effect->SetVisible(true);
                effect->Restart(false);
                const char *sounds[4] = { "sfx_grenade_explosion_1", "sfx_grenade_explosion_2", "sfx_grenade_explosion_3",
                    "sfx_grenade_explosion_4" };
                const char *sound = sounds[random(0, 3)];
                VoxSoundManager::GetInstance()->Play(sound, position, 0, false);
            }
            break;
        }

        case MP_MESSAGE_START_JUMP: {
            if (noPlayers)
                return;
            int playerId = packet->getByte();
            glitch::core::vector2df direction(0.0f, 0.0f);
            direction.X = packet->getFloat16();
            direction.Y = packet->getFloat16();
            if (m_comms->m_unk_3C)
                MP_AddStartJumpMessage(direction, playerId);
            if (m_unk_4 != playerId) {
                RemotePlayerComponent *remotePlayer = m_unk_4510[playerId]->GetRemotePlayerComponent();
                if (remotePlayer)
                    remotePlayer->StartJumpShoot(direction);
            }
            break;
        }

        case MP_MESSAGE_DEAD: {
            if (noPlayers)
                return;
            int victimId = packet->getByte();
            int killerId = packet->getByte();
            int weapon = packet->getShort();
            int experience = packet->getByte();
            int bonus = packet->getByte();
            int deathType = bonus >> 4;
            bonus &= 0xf;

            m_unk_4510[victimId]->m_unk_1C = true;
            m_unk_4510[victimId]->m_gameObject->SetHealth(0.0f);
            m_unk_4510[killerId]->OnKill(m_unk_4510[victimId], experience, bonus);
            m_unk_4510[victimId]->OnDeath(m_unk_4510[killerId], deathType);
            EnemySoundsManager::GetInstance()->StopCurrentTalkSound(victimId);

            if (m_unk_4 == victimId) {
                if (CLevel::GetLevel()->m_unk_71) {
                    static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->SniperZoomOut();
                    static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->EnableSniperMode(false);
                }
                CGameObject *killer = m_unk_4510[killerId]->m_gameObject;
                CLevel::GetLevel()->m_gameCamera->StartKillCamera(killer, killerId == victimId);

                if (started) {
                    if (m_unk_C == MP_MODE_TEAM && random(1) == 0) {
                        bool firstTeam = m_unk_4510[m_unk_4]->m_unk_18 == 1;
                        int team1 = 0;
                        int team2 = 0;
                        MP_GetNumberOfPlayersPerTeam(team1, team2);
                        int teamSize = firstTeam ? team1 : team2;
                        if (teamSize > 1) {
                            int chosen = random(teamSize);
                            int count = m_unk_4510.size();
                            int index = 0;
                            for (int i = 0; i != count; ++i) {
                                MpPlayer *player = m_unk_4510[i];
                                if (player->m_unk_18 != (firstTeam ? 1 : 2))
                                    continue;
                                if (index == chosen) {
                                    if (player->m_unk_C != m_unk_4)
                                        EnemySoundsManager::GetInstance()->PlaySorrowSound(
                                            GetPlayerVoice(m_unk_4510[i]->GetRemotePlayerComponent()), m_unk_4510[killerId]->m_gameObject->m_unk_58);
                                    break;
                                }
                                ++index;
                            }
                        }
                    }
                }

                RemotePlayerComponent *remotePlayer = m_unk_4510[killerId]->GetRemotePlayerComponent();
                if (started && remotePlayer)
                    EnemySoundsManager::GetInstance()->PlayKillSound(
                        GetPlayerVoice(remotePlayer), m_unk_4510[killerId]->m_gameObject->m_unk_58, killerId);
            }

            if (killerId != victimId && m_unk_4 == killerId && FlashManager::GetInstance()->GetHud())
                static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->AddXPNotification(experience, bonus);

            if (FlashManager::GetInstance()->GetHud()) {
                if (victimId == killerId) {
                    int notification = victimId != m_unk_4 ? NOTIFICATION_PLAYER_SUICIDE : NOTIFICATION_SUICIDE;
                    static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->AddNotification(killerId, notification);
                } else {
                    static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->AddKillNotification(killerId, victimId, weapon, bonus & 1);
                }
            }
            FlashManager::GetInstance()->UpdateScoreBoard();
            GetInstance()->m_unk_4510[killerId]->GetPlayerLevel();
            break;
        }

        case MP_MESSAGE_RESPAWN: {
            if (noPlayers)
                return;
            int time = packet->getInt();
            int playerId = packet->getByte();
            int spawnPoint = packet->getInt();
            m_unk_4510[playerId]->m_unk_74 = time;
            m_unk_4510[playerId]->m_gameObject->Enable(true);
            if (m_unk_4 == playerId) {
                PlayerComponent *player = static_cast<PlayerComponent *>(m_unk_4510[playerId]->m_gameObject->GetComponent(COMPONENT_PLAYER));
                if (player) {
                    player->m_unk_1D0 = spawnPoint;
                    player->Respawn();
                } else {
                    CLevel::GetLevel()->m_gameCamera->SwitchToPlayerCamera();
                }
            } else {
                RemotePlayerComponent *remotePlayer = m_unk_4510[playerId]->GetRemotePlayerComponent();
                if (remotePlayer) {
                    remotePlayer->m_unk_30 = spawnPoint;
                    remotePlayer->Respawn();
                }
            }
            break;
        }

        case MP_MESSAGE_REQUEST_RESPAWN: {
            if (noPlayers)
                return;
            packet->getInt();
            int playerId = packet->getByte();
            if (m_comms->m_unk_3C) {
                int team = m_unk_4510[playerId]->m_unk_18;
                int spawnPoint = CLevel::GetLevel()->GetRandomSpawnPoint(team, false);
                MP_ServerAddRespawnMessage(m_unk_4510[playerId]->m_gameObject, spawnPoint);
            }
            break;
        }

        case MP_MESSAGE_NEW_PLAYER: {
            if (noPlayers)
                return;
            int playerId = packet->getByte();
            int used = packet->getByte();
            int playerDevice = packet->getByte();
            int team = packet->getByte();
            int level = packet->getByte();
            char name[MP_NAME_LENGTH] = { 0 };
            packet->getBytes(reinterpret_cast<unsigned char *>(name), MP_NAME_LENGTH);
            if (m_unk_4 != playerId) {
                MpPlayerInfo *info = MP_GetPlayerDetailsForPlayerId(playerId);
                info->m_unk_17 = playerId;
                info->m_unk_0 = used;
                info->m_unk_15 = playerDevice;
                info->m_unk_18 = team;
                info->m_unk_19 = level;
                memcpy(info->m_name, name, MP_NAME_LENGTH);
            }
            m_unk_4510[playerId]->m_unk_18 = team;
            m_unk_4510[playerId]->m_unk_4C = m_unk_4510[m_unk_4]->m_unk_4C;
            if (m_unk_4 != playerId && FlashManager::GetInstance()->GetHud())
                static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->AddNotification(playerId, NOTIFICATION_JOINED);
            FlashManager::GetInstance()->UpdateScoreBoard();
            break;
        }

        case MP_MESSAGE_ENABLE_PLAYER: {
            int playerId = packet->getByte();
            std::vector<MpPlayer *> &players = GetInstance()->m_unk_4510;
            if (playerId < players.size())
                players[playerId]->m_gameObject->Enable(true);
            if (m_comms->m_unk_3C)
                MP_AddEnablePlayer(playerId);
            break;
        }

        case MP_MESSAGE_RELOAD_WEAPON: {
            if (noPlayers)
                return;
            int playerId = packet->getByte();
            if (m_comms->m_unk_3C)
                MP_AddReloadWeaponMessage(playerId);
            if (m_unk_4 != playerId) {
                RemotePlayerComponent *remotePlayer = m_unk_4510[playerId]->GetRemotePlayerComponent();
                if (remotePlayer)
                    remotePlayer->ReloadWeapon();
            }
            break;
        }

        case MP_MESSAGE_CHANGE_WEAPON: {
            if (noPlayers)
                return;
            int playerId = packet->getByte();
            if (m_comms->m_unk_3C)
                MP_AddChangeWeaponMessage(playerId);
            if (m_unk_4 != playerId) {
                RemotePlayerComponent *remotePlayer = m_unk_4510[playerId]->GetRemotePlayerComponent();
                if (remotePlayer)
                    remotePlayer->ChangeWeapon();
            }
            break;
        }

        case MP_MESSAGE_SWAP_WEAPON: {
            if (noPlayers)
                return;
            int playerId = packet->getByte();
            int weapon = packet->getShort();
            if (m_comms->m_unk_3C)
                MP_AddSwapWeaponMessage(playerId, weapon);
            if (m_unk_4 != playerId) {
                RemotePlayerComponent *remotePlayer = m_unk_4510[playerId]->GetRemotePlayerComponent();
                if (remotePlayer)
                    remotePlayer->SwapWeapon(weapon);
            }
            break;
        }

        case MP_MESSAGE_PLAYER_STATISTICS: {
            if (noPlayers)
                return;
            int playerId = packet->getByte();
            int experience = packet->getInt();
            int kills = packet->getShort();
            int deaths = packet->getShort();
            int wins = packet->getByte();
            m_unk_4510[playerId]->m_unk_34 = experience;
            m_unk_4510[playerId]->m_unk_38 = kills;
            m_unk_4510[playerId]->m_unk_3C = deaths;
            m_unk_4510[playerId]->m_unk_44 = wins;
            break;
        }

        case MP_MESSAGE_PICK_UP_ITEM: {
            int playerId = packet->getByte();
            int itemId = static_cast<short>(packet->getShort());
            CGameObject *item = CLevel::GetLevel()->FindObject(itemId);
            if (!item)
                return;
            CPickableComponent *pickable = static_cast<CPickableComponent *>(item->GetComponent(COMPONENT_PICKABLE));
            if (!pickable)
                return;
            if (m_comms->m_unk_3C)
                MP_AddPickUpItemMessage(playerId, itemId);
            if (m_unk_4 == playerId)
                pickable->ForcePickupAsWeapon();
            else
                pickable->Remove();
            break;
        }

        case MP_MESSAGE_CREATE_OBJECT: {
            if (noPlayers)
                return;
            int type = packet->getShort();
            int objectId = static_cast<short>(packet->getShort());
            int zone = packet->getByte();
            glitch::core::vector3df position;
            position.X = packet->getFloat16();
            position.Y = packet->getFloat16();
            position.Z = packet->getFloat16();
            if (CLevel::GetLevel()->GetZonesManager()->GetZoneFromIndex(zone)) {
                if (m_comms->m_unk_3C) {
                    MP_AddCreateObjectMessage(type, objectId, zone, position);
                } else {
                    CGameObject *object = CLevel::GetLevel()->GetElementById(type, true, false);
                    if (object) {
                        object->Init(0);
                        object->m_unk_54 = objectId;
                        object->SetPosition(position);
                        object->ChangeZone(CLevel::GetLevel()->GetZonesManager()->GetZoneFromIndex(zone));
                        object->m_unk_CC->UpdateAddRemoveLists();
                    }
                }
            }
            break;
        }

        case MP_MESSAGE_START_MATCH: {
            bool matchStarted = packet->getByte() != 0;
            if (m_comms->m_unk_3C) {
                MP_UpdateAloneStatus();
            } else if (m_unk_4510.size() != 0) {
                if (matchStarted) {
                    CLevel::GetLevel()->StopPostEffect(true, -1);
                    PlayStartMatchSound();
                    m_unk_38 = 6000;
                    m_unk_3C = 5;
                } else {
                    InitPostEffect();
                    static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->ShowWaitingText(true, false);
                    m_unk_38 = 0;
                    m_unk_3C = 0;
                }
                m_unk_36 = matchStarted;
            }
            break;
        }

        case MP_MESSAGE_REQUEST_CHANGE_TEAM:
            MP_ChangePlayerTeam(packet->getByte());
            break;

        case MP_MESSAGE_CHANGE_TEAM: {
            if (noPlayers)
                return;
            int playerId = packet->getByte();
            int team = packet->getByte();
            m_unk_4510[playerId]->m_unk_18 = team;
            MP_GetPlayerDetailsForPlayerId(playerId)->m_unk_18 = team;
            if (m_unk_4 != playerId) {
                m_unk_4510[playerId]->GetRemotePlayerComponent();
                if (FlashManager::GetInstance()->GetHud())
                    static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->AddNotification(playerId, NOTIFICATION_CHANGED_TEAM);
            } else {
                m_unk_4510[playerId]->m_gameObject->GetComponent(COMPONENT_PLAYER);
            }
            FlashManager::GetInstance()->UpdateScoreBoard();
            GetInstance()->m_unk_4510[playerId]->m_unk_20 = 0;
            GetInstance()->m_unk_4510[playerId]->m_unk_24 = 0;
            GetInstance()->m_unk_4510[playerId]->m_unk_28 = 0;
            GetInstance()->m_unk_4510[playerId]->m_unk_44 = 0;
            break;
        }

        case MP_MESSAGE_ACTIVATE_PERK: {
            if (noPlayers)
                return;
            int playerId = packet->getByte();
            int perk = packet->getByte();
            if (m_comms->m_unk_3C)
                MP_AddActivatePerkMessage(playerId, perk);
            if (m_unk_4 != playerId)
                m_unk_4510[playerId]->m_unk_8 = perk;
            break;
        }

        case MP_MESSAGE_ACTIVATE_ARMOR: {
            if (noPlayers)
                return;
            int playerId = packet->getByte();
            int armor = packet->getByte();
            if (m_comms->m_unk_3C)
                MP_AddActivateArmorMessage(playerId, armor);
            if (m_unk_4 != playerId)
                m_unk_4510[playerId]->m_armorManager->ActivateSpecificArmor(armor, false);
            break;
        }

        case MP_MESSAGE_DESTROY_ARMOR: {
            if (noPlayers)
                return;
            int playerId = packet->getByte();
            if (m_unk_4 == playerId)
                CGameProgress::GetInstance()->m_upgradesManager.m_armorManager->DestroyArmor();
            else
                m_unk_4510[playerId]->m_armorManager->DestroyArmor();
            break;
        }

        case MP_MESSAGE_END_GAME:
            m_unk_34F8 = true;
            if (m_unk_10 > 0)
                m_unk_10 = 0;
            break;

        case MP_MESSAGE_PLAYER_INFO:
            for (int i = 0; i < MP_MAX_PLAYERS; ++i) {
                GetInstance()->m_playerInfos[i].m_unk_0 = packet->getByte();
                GetInstance()->m_playerInfos[i].m_unk_15 = packet->getByte();
                GetInstance()->m_playerInfos[i].m_unk_17 = packet->getByte();
                packet->getBytes(GetInstance()->m_playerInfos[i].m_name, MP_NAME_LENGTH);
            }
            break;

        case MP_MESSAGE_TIME_OFFSET:
            if (m_unk_4D4 == 0)
                m_unk_4D4 = packet->getInt();
            break;
        }

        delete packet;
    }
}

void MpManager::MP_ServerSyncPlayers()
{
    if (m_unk_4C == 0)
        m_unk_4C = S_GetTime();

    for (unsigned int device = 0; device < MP_MAX_DEVICES; ++device) {
        int sample = m_unk_3408[device];
        if (sample < 0)
            continue;

        if (sample < MP_CLOCK_SAMPLES) {
            if (S_GetTime() - m_unk_3480[device] > POSITION_SYNC_INTERVAL) {
                int elapsed = S_GetTime() - m_unk_4C;
                m_unk_528[device][sample] = -elapsed;
                MP_SendReqClock(sample, device);
                m_unk_3408[device]++;
                m_unk_3480[device] = S_GetTime();
            }
        } else if (sample < 70) {
            m_unk_3408[device] = sample + 1;
        } else {
            int bestRtt = 0x7fffffff;
            int best = -1;
            for (int i = 0; i < MP_CLOCK_SAMPLES; ++i) {
                int rtt = m_unk_528[device][i];
                if (rtt > 0 && rtt < bestRtt) {
                    bestRtt = rtt;
                    best = i;
                }
            }
            if (best >= 0) {
                m_comms->InitRtt(device, bestRtt);
                m_comms->SendTimeSynctoClient(device, m_unk_1C98[device][best]);
                MP_SetRenderDelay(device, bestRtt);
                m_unk_3408[device] = -1;
                m_unk_4E0[device] = true;
                m_comms->CommsLog(1, "MpManager: Client %d ready to start. Rtt %d\n", device, m_comms->m_unk_240[device + 0x21e]);

                for (int i = 0; i < MP_MAX_DEVICES; ++i)
                    m_comms->IsDeviceConnected(i);

                if (m_unk_4D4 == 0)
                    m_unk_4D4 = S_GetTime() - m_unk_4C;

                MP_ServerSendStartGame(device);
                MP_ServerSendNewPlayerMessage(MP_GetPlayerIndexForDevice(device));
                MP_ServerSendGameState(device);
                MP_ServerSendPlayerInfo(device, true);
                m_unk_4FE[device] = true;
                m_unk_520 = S_GetTime();
            } else {
                MP_RemovePlayer(device);
            }
        }
    }
}

void MpManager::UpdateConnectivity()
{
    ComputeConnectivityState();
    HandleConnectivityState();
}

void MpManager::HandleConnectivityState()
{
    if (m_comms && (m_comms->m_unk_8 == MP_CONNECTION_ONLINE || m_comms->m_unk_8 == MP_CONNECTION_BLUETOOTH)) {
        if (!MP_IsWLanEnabled()) {
            GS_InGameConnectionLost *connectionLost = new GS_InGameConnectionLost();
            connectionLost->SetModalType(22);
            Application::GetInstance()->m_gxStateStack.PushState(connectionLost);
            return;
        }
    }

    if (m_comms && m_comms->m_unk_8 == MP_CONNECTION_WIFI) {
        if (!GetInstance()->m_comms->IsConnected()) {
            MenuFX::State *state = FlashManager::GetInstance()->m_myMenuFX->GetCurrentState();
            if (state && !strstr(state->pad_8, "ConfrimForActionMenuState")) {
                FlashManager::GetInstance()->PushMenu("ConfrimForActionMenuState", false);
                FlashManager::GetInstance()->ConfrimForActionMenu()->SetConfirmActionType(24);
                FlashManager::GetInstance()->ConfrimForActionMenu()->ShowConfirmText();
            }
            return;
        }
    }

    if (m_comms->m_unk_3C) {
        for (int i = 0; i < MP_MAX_PLAYERS; ++i) {
            if (!MP_IsPlayerAssigned(i) || m_unk_4 == i)
                continue;
            if (m_unk_4510[i]->m_unk_88 != 0 && static_cast<unsigned int>(S_GetTime() - m_unk_4510[i]->m_unk_88) > 8000) {
                AddNewConnectionMsg(reinterpret_cast<char *>(m_playerInfos[i].m_name), 2);
                MP_RemovePlayer(m_playerInfos[i].m_unk_15);
                m_comms->CommsLog(1, "Server KICK player: %d\n", i);
            }
        }
    } else {
        for (int i = 0; i < MP_MAX_PLAYERS; ++i) {
            if (!MP_IsPlayerAssigned(i) || m_unk_4 == i)
                continue;
            if (m_unk_4510[i]->m_unk_84 == 1) {
                m_comms->CommsLog(1, "Low connectivity detected!! with: %d\n", i);
                m_unk_4528 = true;
            } else if (m_unk_4510[i]->m_unk_84 == 2) {
                m_unk_4529 = true;
                if (m_unk_4524 == -1) {
                    m_comms->CommsLog(1, "Bad connectivity detected!! with: %d\n", i);
                    m_unk_4524 = 8;
                    m_unk_4520 = S_GetTime();
                    static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->ShowConnectivityProblem(true);
                }
            } else {
                m_unk_4528 = false;
                m_unk_4529 = false;
                m_unk_4524 = -1;
                static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->ShowConnectivityProblem(false);
            }
            break;
        }

        if (m_unk_4524 == 0) {
            m_unk_4529 = false;
            m_unk_4524 = -1;
            m_comms->CommsLog(1, "Client: quit game because of bad connectivity\n");
            GS_InGameConnectionLost *connectionLost = new GS_InGameConnectionLost();
            connectionLost->SetModalType(22);
            Application::GetInstance()->m_gxStateStack.PushState(connectionLost);
            return;
        }
    }

    Comms *comms = GetInstance()->m_comms;
    if (!comms || (!comms->m_unk_3C && !comms->IsConnected())) {
        m_comms->CommsLog(1, "Client: quit game because i am not longer connected!\n");
        GS_InGameConnectionLost *connectionLost = new GS_InGameConnectionLost();
        if (m_unk_3500) {
            connectionLost->SetModalType(25);
            m_unk_3500 = false;
        } else {
            connectionLost->SetModalType(22);
        }
        Application::GetInstance()->m_gxStateStack.PushState(connectionLost);
    }
}

void MpManager::MP_RemovePlayer(int device)
{
    m_unk_4E0[device] = false;
    m_unk_3408[device] = -1;
    m_unk_4FE[device] = false;
    m_unk_3480[device] = 0;

    if (m_comms->m_unk_3C) {
        MP_ServerSendPlayerQuit(MP_GetPlayerIndexForDevice(device));
        m_comms->RemoveDevice(device);
        MP_RemoveGamePlayer(MP_GetPlayerIndexForDevice(device));
    } else if (device == 0) {
        m_comms->RemoveDevice(0);
        if (m_comms->IsLocal()) {
            m_unk_3500 = true;
            if (m_unk_4510.size() != 0)
                MP_RemoveGamePlayer(MP_GetPlayerIndexForDevice(0));
        }
    } else {
        MP_RemoveGamePlayer(MP_GetPlayerIndexForDevice(device));
    }
}

void MpManager::MP_RemoveGamePlayer(int playerId)
{
    if (playerId < GetInstance()->m_unk_4510.size() && playerId >= 0) {
        for (int i = 0; i < MP_MAX_PLAYERS; ++i) {
            int index = m_playerInfos[i].m_unk_17;
            if (playerId == index) {
                m_playerInfos[i].m_unk_0 = 1;
                m_playerInfos[i].m_unk_15 = -1;
                m_playerInfos[i].m_unk_16 = -1;
                m_playerInfos[i].m_unk_19 = -1;
                memset(m_playerInfos[i].m_name, 0, MP_NAME_LENGTH);
            }
        }

        GetInstance()->m_unk_4510[playerId]->Reset();
        GetInstance()->m_unk_4510[playerId]->m_gameObject->Enable(false);
        RemotePlayerComponent *remotePlayer = GetInstance()->m_unk_4510[playerId]->GetRemotePlayerComponent();
        if (remotePlayer && remotePlayer->GetWeaponComponent())
            remotePlayer->GetWeaponComponent()->StopPlayingShootSound(false);

        if (m_comms->m_unk_3C)
            MP_UpdateAloneStatus();
        FlashManager::GetInstance()->UpdateScoreBoard();
    }
}

void MpManager::MP_ServerSendPlayerQuit(int playerId)
{
    m_unk_3504->addByte(MP_MESSAGE_PLAYER_HAS_QUIT);
    m_unk_3504->addByte(playerId);
    if (m_unk_4 != playerId && FlashManager::GetInstance()->GetHud() && !GetInstance()->MP_CheckEndGame())
        static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->AddNotification(playerId, NOTIFICATION_LEFT);
}

glitch::core::vector3df MpManager::GetNextRenderPosition(int playerId)
{
    glitch::core::vector3df position = m_unk_4510[playerId]->m_gameObject->m_unk_58;
    std::vector<PlayerPosition> &received = m_unk_4510[playerId]->m_unk_50;
    int count = received.size();
    int renderTime = S_GetTime() - m_unk_4C - m_unk_4510[playerId]->m_unk_4C;
    if (count < 3 || renderTime <= 0)
        return position;

    m_unk_4538 += received[count - 1].m_unk_C - renderTime;
    m_unk_453C++;

    if (renderTime < received[count - 1].m_unk_C) {
        int index = m_unk_4510[playerId]->GetIndexOfPositionInTime(received, renderTime);
        if (index == -1) {
            GetInstance()->m_comms->CommsLog(1, "GetNextRender position OUT of Sync! last recv %d, first recv %d, curr time %d, sizeRecv %d\n",
                received[count - 1].m_unk_C, received[0].m_unk_C, renderTime, count);
            return position;
        }

        if (static_cast<unsigned int>(renderTime) < m_unk_4510[playerId]->m_unk_74) {
            position = m_unk_4510[playerId]->m_unk_68;
            m_comms->CommsLog(1, "GetNextRender Respawn detected - renderTime: %d, respawn time: %d !!!\n", renderTime, m_unk_4510[playerId]->m_unk_74);
            return position;
        }

        if (static_cast<unsigned int>(received[index].m_unk_C) < m_unk_4510[playerId]->m_unk_74) {
            position = m_unk_4510[playerId]->m_unk_68;
            m_comms->CommsLog(1, "GetNextRender Respawn detected messages SCRAMBLED !!! - renderTime: %d, respawn time: %d !!!\n", renderTime,
                m_unk_4510[playerId]->m_unk_74);
            return position;
        }

        if (m_unk_4510[playerId]->m_unk_68.getLength() > 0.0f)
            m_unk_4510[playerId]->m_unk_68 = glitch::core::vector3df(0.0f, 0.0f, 0.0f);

        int distance = static_cast<int>((received[index + 1].m_unk_0 - received[index].m_unk_0).getLength());
        if (distance > 400) {
            m_comms->CommsLog(1, "GetNextRender Respawn detected! _sizePosRecv: %d\n", count);
            position = received[index + 1].m_unk_0;
            return position;
        }

        position = (received[index].m_unk_0 * (received[index + 1].m_unk_C - renderTime)
                       + received[index + 1].m_unk_0 * (renderTime - received[index].m_unk_C))
            / (received[index + 1].m_unk_C - received[index].m_unk_C);
        distance = static_cast<int>((position - m_unk_4510[playerId]->m_gameObject->m_unk_58).getLength());
        if (distance > 400)
            m_comms->CommsLog(1, "GetNextRender Respawn detected(a skiped one)! _sizePosRecv: %d\n", count);
    } else {
        int delta = renderTime - received[count - 1].m_unk_C;
        if (delta < 60) {
            m_comms->CommsLog(1, "GetNextRender Extrapolation needed - will cause snap delta time: %d\n", delta);
            m_unk_4510[playerId]->m_unk_78++;
            glitch::core::vector3df velocity = MP_GetVelocity(playerId, renderTime);
            if (velocity.getLength() == 0.0f)
                position = received[count - 1].m_unk_0;
            else
                position = position + velocity;
        } else if (!m_unk_4510[playerId]->m_gameObject->IsDead()) {
            m_unk_4510[playerId]->m_unk_7C++;
            m_comms->CommsLog(1, "GetNextRender Disconnect needed - delta: %d %d\n", renderTime - received[count - 1].m_unk_C, playerId);
        }
    }
    return position;
}

void MpManager::MP_ServerAddDamageMessage(CGameObject *object, CDamage damage)
{
    MpPlayer *player = GetInstance()->GetMpPlayer(object);
    if (!player)
        return;

    CArmorManager *armor = player->m_unk_C == m_unk_4 ? CGameProgress::GetInstance()->m_upgradesManager.m_armorManager
                                                       : m_unk_4510[player->m_unk_C]->m_armorManager;
    float amount;
    if (armor->IsArmorActive())
        amount = player->m_armorManager->GetArmorAmount();
    else
        amount = player->m_gameObject->GetHealth();

    m_unk_3504->addByte(MP_MESSAGE_DAMAGE);
    m_unk_3504->addByte(player->m_unk_C);
    m_unk_3504->addFloat16(amount);
    m_unk_3504->addFloat16(damage.m_unk_10.X);
    m_unk_3504->addFloat16(damage.m_unk_10.Y);
    m_unk_3504->addFloat16(damage.m_unk_10.Z);
    m_unk_3504->addByte(damage.m_unk_1C);
}

void MpManager::MP_AddLaunchBulletMessage(const glitch::core::vector3df &start, const glitch::core::vector3df &end, bool explosive, int weapon, void *shooter)
{
    MpPlayer *player = GetInstance()->GetMpPlayer(static_cast<CGameObject *>(shooter));
    if (!player)
        return;

    int count = player->m_unk_5C.size();
    if (count <= 0)
        return;

    int time = player->m_unk_5C[count - 1].m_unk_C;
    m_unk_3504->addByte(MP_MESSAGE_LAUNCH_BULLET);
    m_unk_3504->addInt(time);
    m_unk_3504->addByte(player->m_unk_C);
    m_unk_3504->addFloat16(start.X);
    m_unk_3504->addFloat16(start.Y);
    m_unk_3504->addFloat16(start.Z);
    m_unk_3504->addFloat16(end.X);
    m_unk_3504->addFloat16(end.Y);
    m_unk_3504->addFloat16(end.Z);
    int flags = explosive ? 0x80 : 0;
    flags |= weapon;
    m_unk_3504->addByte(flags);
}

void MpManager::MP_ChangePlayerTeam(int playerId)
{
    if (m_unk_4510[playerId]->m_unk_1C)
        return;

    int team1 = 0;
    int team2 = 0;
    MP_GetNumberOfPlayersPerTeam(team1, team2);

    int newTeam;
    newTeam = 0;
    if (m_unk_4510[playerId]->m_unk_18 == 1) {
        if (team1 > 1 && team2 <= 5)
            newTeam = 2;
    } else if (m_unk_4510[playerId]->m_unk_18 == 2) {
        if (team2 > 1 && team1 <= 5)
            newTeam = 1;
    }
    if (newTeam == 0)
        return;

    CDamage damage(1000.0f);
    damage.m_gameObject = m_unk_4510[playerId]->m_gameObject;
    m_unk_4510[playerId]->m_gameObject->ReceiveDamage(damage);
    m_unk_4510[playerId]->m_unk_1C = true;
    MP_ServerAddDeadMessage(m_unk_4510[playerId]->m_gameObject, m_unk_4510[playerId]->m_gameObject, -1, 0, 0);
    m_unk_4510[playerId]->m_unk_18 = newTeam;
    MP_GetPlayerDetailsForPlayerId(playerId)->m_unk_18 = newTeam;
    MP_ServerAddChangeTeam(playerId, newTeam);
}

void MpManager::MP_ServerAddDeadMessage(CGameObject *victimObject, CGameObject *killerObject, int weaponId, int xp, int flags)
{
    MpPlayer *victim = GetInstance()->GetMpPlayer(victimObject);
    if (!victim)
        return;

    int victimId = victim->m_unk_C;
    m_unk_3504->addByte(MP_MESSAGE_DEAD);
    m_unk_3504->addByte(victimId);

    int killerId = -1;
    MpPlayer *killer = GetInstance()->GetMpPlayer(killerObject);
    if (killer)
        killerId = killer->m_unk_C;
    m_unk_3504->addByte(killerId);
    m_unk_3504->addShort(weaponId);
    m_unk_3504->addByte(xp);
    m_unk_3504->addByte(flags);

    if (FlashManager::GetInstance()->GetHud()) {
        int localPlayer = m_unk_4;
        if (killerId == localPlayer && killerId != victimId)
            static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->AddXPNotification(xp, flags);

        if (killerId == victimId)
            static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->AddNotification(killerId, killerId == m_unk_4 ? NOTIFICATION_SUICIDE : NOTIFICATION_SUICIDE + 1);
        else
            static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->AddKillNotification(killerId, victimId, weaponId, flags & 1);
        EnemySoundsManager::GetInstance()->StopCurrentTalkSound(victimId);
    }
    FlashManager::GetInstance()->UpdateScoreBoard();
}

void MpManager::MP_ServerAddRespawnMessage(CGameObject *object, int spawnPoint)
{
    MpPlayer *mpPlayer = GetInstance()->GetMpPlayer(object);
    MP_ASSERT(mpPlayer, 3502);

    int time = S_GetTime() - m_unk_4C;
    m_unk_4510[mpPlayer->m_unk_C]->m_unk_74 = time;
    m_unk_4510[mpPlayer->m_unk_C]->m_gameObject->Enable(true);

    RemotePlayerComponent *remotePlayer = mpPlayer->GetRemotePlayerComponent();
    if (remotePlayer) {
        remotePlayer->m_unk_30 = spawnPoint;
        remotePlayer->Respawn();
    }

    m_unk_3504->addByte(MP_MESSAGE_RESPAWN);
    m_unk_3504->addInt(time);
    m_unk_3504->addByte(mpPlayer->m_unk_C);
    m_unk_3504->addInt(spawnPoint);
}

void MpManager::MP_ServerAddChangeTeam(int playerId, int team)
{
    m_unk_3504->addByte(MP_MESSAGE_CHANGE_TEAM);
    m_unk_3504->addByte(playerId);
    m_unk_3504->addByte(team);

    GetInstance()->m_unk_4510[playerId]->m_unk_20 = 0;
    GetInstance()->m_unk_4510[playerId]->m_unk_24 = 0;
    GetInstance()->m_unk_4510[playerId]->m_unk_28 = 0;
    GetInstance()->m_unk_4510[playerId]->m_unk_44 = 0;

    if (FlashManager::GetInstance()->GetHud())
        static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->AddNotification(playerId, NOTIFICATION_CHANGED_TEAM);
    FlashManager::GetInstance()->UpdateScoreBoard();
}

void MpManager::MP_UpdatePlayerActiveSkill()
{
    int skill = MpProfile::GetInstance()->m_unk_1C;
    if (skill >= 16 && skill <= 18) {
        GetInstance()->m_unk_4510[m_unk_4]->m_unk_8 = skill;
        int armor = skill - 16;
        if (CGameProgress::GetInstance()->m_upgradesManager.m_armorManager->GetArmorCount(armor) > 0) {
            CGameProgress::GetInstance()->m_upgradesManager.m_armorManager->ActivateSpecificArmor(armor, true);
            if (m_comms->m_unk_3C)
                m_unk_4510[m_unk_4]->m_armorManager->ActivateSpecificArmor(armor, false);
            GetInstance()->MP_AddActivateArmorMessage(m_unk_4, armor);
        }
    } else {
        if (CGameProgress::GetInstance()->m_upgradesManager.m_armorManager->IsArmorActive())
            CGameProgress::GetInstance()->m_upgradesManager.m_armorManager->DeactivateArmor();
        if (GetInstance()->m_unk_4510[m_unk_4]->m_unk_8 != skill) {
            GetInstance()->m_unk_4510[m_unk_4]->m_unk_8 = skill;
            GetInstance()->MP_AddActivatePerkMessage(m_unk_4, skill);
        }
    }
}

void MpManager::MP_UpdatePlayerStatistics()
{
    bool won = false;
    if (GetInstance()->m_unk_34F8) {
        if (m_unk_C == MP_MODE_TEAM) {
            if (m_unk_4510[m_unk_4]->m_unk_18 == 1)
                won = m_unk_2C[0] > m_unk_2C[1];
            else
                won = m_unk_2C[0] < m_unk_2C[1];
        } else {
            MpPlayer *best = m_unk_4510[0];
            int bestKills = best->m_unk_38;
            for (std::vector<MpPlayer *>::iterator it = m_unk_4510.begin(); it != m_unk_4510.end(); ++it) {
                MpPlayer *player = *it;
                int kills = player->m_unk_38;
                if (bestKills < kills) {
                    best = player;
                    bestKills = kills;
                } else if (player->m_unk_C == m_unk_4 && bestKills == kills) {
                    best = player;
                }
            }
            won = best->m_unk_C == m_unk_4;
        }
    }

    CGameProgress::GetInstance()->m_trophyManager.OnMpMatchEnded(won, m_unk_C);
    const int victory = won ? 1 : 0;
    int totalHeadshots = 0;
    int bestStreak = 0;
    CGameProgress::GetInstance()->m_trophyManager.SaveMp(totalHeadshots, bestStreak);

    if (m_unk_0 == MP_CONNECTION_ONLINE) {
        int self = m_unk_4;
        int xp = m_unk_4510[self]->m_unk_34;
        int matches = GetInstance()->m_unk_34F8;
        int kills = m_unk_4510[self]->m_unk_38;
        int deaths = m_unk_4510[self]->m_unk_3C;
        totalHeadshots -= XPlayerManager::GetInstance()->m_online->m_unk_4->getCurrentPlayerLeaderboardHeadshots();

        int wins, headshots, streak, money, level;
        int armors[3];
        int upgrades[12];
        XPlayerManager::GetInstance()->m_online->m_unk_4->getCurrentPlayerLeaderboardProgress(wins, headshots, streak, money, level,
            armors[0], armors[1], armors[2], upgrades[0], upgrades[1], upgrades[2], upgrades[3], upgrades[4], upgrades[5], upgrades[6],
            upgrades[7], upgrades[8], upgrades[9], upgrades[10], upgrades[11]);
        bool progressChanged = CGameProgress::GetInstance()->SyncValues(&XPlayerManager::GetInstance()->m_cglLive->m_unk_28, money, level,
            armors[0], armors[1], armors[2], upgrades[0], upgrades[1], upgrades[2], upgrades[3], upgrades[4], upgrades[5], upgrades[6],
            upgrades[7], upgrades[8], upgrades[9], upgrades[10], upgrades[11]);
        CGameProgress::GetInstance()->SetUid(&XPlayerManager::GetInstance()->m_cglLive->m_unk_48);

        if (progressChanged)
            XPlayerManager::GetInstance()->m_online->m_unk_4->UploadAll(xp, matches, kills, deaths, victory, headshots, streak, money, level,
                armors[0], armors[1], armors[2], upgrades[0], upgrades[1], upgrades[2], upgrades[3], upgrades[4], upgrades[5], upgrades[6],
                upgrades[7], upgrades[8], upgrades[9], upgrades[10], upgrades[11], 0);
        else
            XPlayerManager::GetInstance()->m_online->m_unk_4->UploadScore(xp, matches, kills, deaths, victory, headshots, streak, 0);

        MpProfile::GetInstance()->m_unk_20 = xp;
        MpProfile::GetInstance()->m_unk_2C = XPlayerManager::GetInstance()->m_online->m_unk_4->getCurrentPlayerLeaderboardMatches() + matches;
        MpProfile::GetInstance()->m_unk_24 = XPlayerManager::GetInstance()->m_online->m_unk_4->getCurrentPlayerLeaderboardKills() + kills;
        MpProfile::GetInstance()->m_unk_28 = XPlayerManager::GetInstance()->m_online->m_unk_4->getCurrentPlayerLeaderboardDeaths() + deaths;
        MpProfile::GetInstance()->m_unk_30 = wins + victory;
        MpProfile::GetInstance()->m_unk_38 = XPlayerManager::GetInstance()->m_online->m_unk_4->getCurrentPlayerLeaderboardHeadshots() + headshots;
        MpProfile::GetInstance()->m_unk_34 = streak;
        MpProfile::GetInstance()->SaveProfile(false);

        MpProfile *profile = MpProfile::GetInstance();
        CGameProgress::GetInstance()->m_trophyManager.LoadMp(profile->m_unk_30, profile->m_unk_38, profile->m_unk_34, profile->m_unk_2C,
            profile->m_unk_24);
    } else {
        MpPlayer *player = m_unk_4510[m_unk_4];
        MpProfile::GetInstance()->m_unk_20 = player->m_unk_34;
        MpProfile::GetInstance()->m_unk_2C += GetInstance()->m_unk_34F8;
        MpProfile::GetInstance()->m_unk_24 += player->m_unk_38;
        MpProfile::GetInstance()->m_unk_28 += player->m_unk_3C;
        MpProfile::GetInstance()->m_unk_30 += victory;
        MpProfile::GetInstance()->m_unk_34 = bestStreak;
        MpProfile::GetInstance()->m_unk_38 = totalHeadshots;
        MpProfile::GetInstance()->SaveProfile(false);
    }
    m_unk_34 = true;
}

void MpManager::MP_StartServer(bool local)
{
    MP_BeginCommunication();
    m_comms->StartServer_WiFi(local);

    Comms *comms = m_comms;
    comms->m_unk_24 = m_unk_8;
    comms->m_unk_25 = m_comms->GetConnectedDevicesNo() + 1;
    comms->m_unk_26 = m_unk_18;
    comms->m_unk_2A = m_unk_C;
}

void MpManager::MP_StartClient(bool local)
{
    MP_BeginCommunication();
    m_comms->StartClient_WiFi(local);

    Comms *comms = m_comms;
    comms->m_unk_24 = m_unk_8;
    comms->m_unk_25 = m_comms->GetConnectedDevicesNo() + 1;
    comms->m_unk_26 = m_unk_18;
    comms->m_unk_2A = m_unk_C;
}

void MpManager::MP_BeginCommunication()
{
    if (m_comms) {
        delete m_comms;
        m_comms = 0;
    }

    m_comms = new Comms();
    m_comms->ResetQueue();
    if (m_unk_0 == MP_CONNECTION_ONLINE)
        m_comms->GetLocalDeviceName();
    else
        m_comms->SetLocalDeviceName(MpProfile::GetInstance()->pad_0);
}

bool MpManager::SyncProgress()
{
    int wins, headshots, streak, money, level;
    int matches, totalWins, xp, kills, deaths;
    int armors[3];
    int upgrades[12];
    XPlayerManager::GetInstance()->m_online->m_unk_4->getCurrentPlayerLeaderboardProgress(wins, headshots, streak, money, level,
        armors[0], armors[1], armors[2], upgrades[0], upgrades[1], upgrades[2], upgrades[3], upgrades[4], upgrades[5], upgrades[6],
        upgrades[7], upgrades[8], upgrades[9], upgrades[10], upgrades[11]);
    bool progressChanged = CGameProgress::GetInstance()->SyncValues(&XPlayerManager::GetInstance()->m_cglLive->m_unk_28, money, level,
        armors[0], armors[1], armors[2], upgrades[0], upgrades[1], upgrades[2], upgrades[3], upgrades[4], upgrades[5], upgrades[6],
        upgrades[7], upgrades[8], upgrades[9], upgrades[10], upgrades[11]);
    CGameProgress::GetInstance()->SetUid(&XPlayerManager::GetInstance()->m_cglLive->m_unk_48);

    matches = XPlayerManager::GetInstance()->m_online->m_unk_4->getCurrentPlayerLeaderboardMatches();
    totalWins = wins;
    xp = XPlayerManager::GetInstance()->m_online->m_unk_4->getCurrentPlayerLeaderboardXP();
    kills = XPlayerManager::GetInstance()->m_online->m_unk_4->getCurrentPlayerLeaderboardKills();
    deaths = XPlayerManager::GetInstance()->m_online->m_unk_4->getCurrentPlayerLeaderboardDeaths();
    bool profileChanged = MpProfile::GetInstance()->SyncProfile(progressChanged, xp, matches, kills, deaths, totalWins, headshots, streak);

    matches -= XPlayerManager::GetInstance()->m_online->m_unk_4->getCurrentPlayerLeaderboardMatches();
    kills -= XPlayerManager::GetInstance()->m_online->m_unk_4->getCurrentPlayerLeaderboardKills();
    deaths -= XPlayerManager::GetInstance()->m_online->m_unk_4->getCurrentPlayerLeaderboardDeaths();
    totalWins -= wins;
    headshots -= XPlayerManager::GetInstance()->m_online->m_unk_4->getCurrentPlayerLeaderboardHeadshots();

    MpProfile *profile = MpProfile::GetInstance();
    CGameProgress::GetInstance()->m_trophyManager.LoadMp(profile->m_unk_30, profile->m_unk_38, profile->m_unk_34, profile->m_unk_2C,
        profile->m_unk_24);

    bool uploaded = true;
    if (progressChanged && profileChanged) {
        XPlayerManager::GetInstance()->m_online->m_unk_4->UploadAll(xp, matches, kills, deaths, totalWins, headshots, streak, money, level,
            armors[0], armors[1], armors[2], upgrades[0], upgrades[1], upgrades[2], upgrades[3], upgrades[4], upgrades[5], upgrades[6],
            upgrades[7], upgrades[8], upgrades[9], upgrades[10], upgrades[11], 0);
    } else if (progressChanged) {
        XPlayerManager::GetInstance()->m_online->m_unk_4->UploadProgress(money, level, armors[0], armors[1], armors[2], upgrades[0],
            upgrades[1], upgrades[2], upgrades[3], upgrades[4], upgrades[5], upgrades[6], upgrades[7], upgrades[8], upgrades[9],
            upgrades[10], upgrades[11], 0);
    } else if (profileChanged) {
        XPlayerManager::GetInstance()->m_online->m_unk_4->UploadScore(xp, matches, kills, deaths, totalWins, headshots, streak, 0);
    } else {
        uploaded = false;
    }
    return uploaded;
}

void MpManager::MP_SendPlayerState(int playerId)
{
    UDPPacket *packet = new UDPPacket(19);
    packet->addByte(MP_MESSAGE_PLAYER_STATE);
    packet->addByte(playerId);

    if (m_unk_4 == playerId)
        m_unk_4510[playerId]->m_unk_34 = m_comms->IsLocal()
            ? MpProfile::GetInstance()->m_unk_20
            : XPlayerManager::GetInstance()->m_online->m_unk_4->getCurrentPlayerLeaderboardXP();
    packet->addInt(m_unk_4510[playerId]->m_unk_34);

    packet->packMessage();
    if (packet->isPacketError())
        m_comms->CommsLog(3, "MP_SendPlayerState: finishLoad memory overflow\n");
    if (m_comms->PutMessageInQueue(packet->m_messageBody, packet->getMessageLen(), MP_ALL_DEVICES, true, false, false) < 0)
        m_comms->CommsLog(3, "MP_SendPlayerState: clientData message failed\n");
    delete packet;
}

void MpManager::MP_ServerSendGameInfo(int device)
{
    UDPPacket *packet = new UDPPacket(23);
    packet->addByte(MP_MESSAGE_GAME_INFO);
    packet->addByte(MP_GetPlayerIndexForDevice(device));
    packet->addByte(m_unk_8);
    packet->addByte(m_unk_C);
    packet->addByte(m_unk_18);
    packet->addByte(m_unk_10);
    packet->addByte(m_unk_14);
    packet->addByte(m_unk_1C);
    packet->addByte(m_unk_24);
    packet->addByte(m_unk_28);

    packet->packMessage();
    if (packet->isPacketError())
        m_comms->CommsLog(3, "MP_ServerSendGameInfo: gameInfo memory overflow\n");
    if (m_comms->PutMessageInQueue(packet->m_messageBody, 23, device, true, false, false) < 0)
        m_comms->CommsLog(3, "MP_ServerSendGameInfo: gameInfo message failed\n");
    delete packet;
}

void MpManager::MP_ServerSendPlayerInfo(int device, bool inGame)
{
    UDPPacket *packet = new UDPPacket(290);
    packet->addByte(MP_MESSAGE_PLAYER_INFO);

    if (!inGame) {
        int playerId = MP_GetPlayerIndexForDevice(device);
        int team = MP_GetPlayerDetailsForPlayerId(playerId)->m_unk_18;
        m_unk_4510[playerId]->m_unk_18 = team;
    }

    for (int i = 0; i < MP_MAX_PLAYERS; ++i) {
        packet->addByte(m_playerInfos[i].m_unk_0);
        packet->addByte(m_playerInfos[i].m_unk_15);
        packet->addByte(m_playerInfos[i].m_unk_17);
        packet->addBytes(m_playerInfos[i].m_name, MP_NAME_LENGTH);
    }

    packet->packMessage();
    if (packet->isPacketError())
        m_comms->CommsLog(3, "MP_ServerSendPlayerInfo: playerInfo memory overflow\n");
    if (m_comms->PutMessageInQueue(packet->m_messageBody, 290, device, true, false, false) < 0)
        m_comms->CommsLog(3, "MP_ServerSendPlayerInfo: playerInfo message failed\n");
    delete packet;
}

void MpManager::MP_ServerSendStartGame(int device)
{
    UDPPacket *packet = new UDPPacket(26);
    packet->addByte(MP_MESSAGE_START_GAME);
    packet->addInt(g_nRandomSeed);
    packet->addInt(m_unk_4510[MP_GetPlayerIndexForDevice(device)]->m_unk_4C);
    packet->addInt(m_unk_4D4);

    packet->packMessage();
    if (packet->isPacketError())
        m_comms->CommsLog(3, "MP_ServerSendStartGame: sendStart memory overflow\n");
    if (m_comms->PutMessageInQueue(packet->m_messageBody, packet->getMessageLen(), device, false, false, false) < 0)
        m_comms->CommsLog(3, "MP_ServerSendStartGame: sendStart message failed\n");
    delete packet;
}

void MpManager::MP_SetRenderDelay(int device, unsigned int roundTripTime)
{
    int playerId = m_comms->m_unk_3C ? MP_GetPlayerIndexForDevice(device) : m_unk_4;
    MpPlayer *player = m_unk_4510[playerId];
    player->m_unk_4C = (roundTripTime + 100) / 2 + 75;
    player->m_unk_4C = player->m_unk_4C > 310 ? 310 : player->m_unk_4C;
    m_comms->CommsLog(1, "Render delay for player %d is %d\n", playerId, m_unk_4510[playerId]->m_unk_4C);
}

void MpManager::MP_StartClientBT()
{
    m_comms->StartClient_BT();

    Comms *comms = m_comms;
    comms->m_unk_24 = m_unk_8;
    comms->m_unk_25 = m_comms->GetConnectedDevicesNo() + 1;
    comms->m_unk_26 = m_unk_18;
    comms->m_unk_2A = m_unk_C;
}

void MpManager::MP_StartServerBT()
{
    m_comms->StartServer_BT();

    Comms *comms = m_comms;
    comms->m_unk_24 = m_unk_8;
    comms->m_unk_25 = m_comms->GetConnectedDevicesNo() + 1;
    comms->m_unk_26 = m_unk_18;
    comms->m_unk_2A = m_unk_C;
}

void MpManager::MP_ServerAddDestroyArmorMessage(int playerId)
{
    m_unk_3504->addByte(MP_MESSAGE_DESTROY_ARMOR);
    m_unk_3504->addByte(playerId);
    if (m_unk_4 == playerId)
        CGameProgress::GetInstance()->m_upgradesManager.m_armorManager->DestroyArmor();
}

void MpManager::MP_UpdateAloneStatus()
{
    bool alone;
    if (m_unk_C == MP_MODE_TEAM) {
        int team1 = 0;
        int team2 = 0;
        MP_GetNumberOfPlayersPerTeam(team1, team2);
        if (team1 + team2 > 1) {
            CLevel::GetLevel()->StopPostEffect(true, -1);
            alone = false;
        } else {
            InitPostEffect();
            static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->ShowWaitingText(true, false);
            alone = true;
        }
    } else {
        int players = 0;
        for (int i = 0; i < m_unk_4510.size(); ++i) {
            if (MP_IsPlayerAssigned(i) && m_unk_4510[i]->m_gameObject->m_unk_13C)
                ++players;
        }
        if (players > 1) {
            CLevel::GetLevel()->StopPostEffect(true, -1);
            alone = false;
        } else {
            InitPostEffect();
            static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->ShowWaitingText(true, false);
            alone = true;
        }
    }

    if (m_unk_36 && !alone) {
        PlayStartMatchSound();
        m_unk_38 = 6000;
        m_unk_3C = 5;
        MP_AddStartMatchMessage(true);
    } else if (alone) {
        m_unk_38 = 0;
        m_unk_3C = 0;
        MP_AddStartMatchMessage(false);
    }
    m_unk_36 = alone;
}

void MpManager::PlayStartMatchSound()
{
    int character = CLevel::GetLevel()->GetPlayerComponent()->m_unk_480;
    bool isKannon = false;
 if (character == 0 || character == 3 || character == 5 || character == 7 || character == 9 || character == 11)
isKannon = true;
if (isKannon)
        VoxSoundManager::GetInstance()->Play("vfx_misc_kannon_51", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
    else
        VoxSoundManager::GetInstance()->Play("vfx_misc_eldiablo_117", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
}

void MpManager::MP_UpdateMusic(int deltaTime)
{
    if (m_unk_40 == MP_MUSIC_STOPPED)
        return;

    int timeLeft = m_unk_10 * 60000 - (S_GetTime() - m_unk_4C - m_unk_4D4);
    if (m_unk_40 == MP_MUSIC_OUTRO)
        return;

    if (m_unk_4D4 > 0 && timeLeft < 30000) {
        MP_PlayMusic(2);
        m_unk_40 = MP_MUSIC_OUTRO;
        return;
    }

    if (m_unk_40 == MP_MUSIC_NONE) {
        MP_PlayMusic(1);
        m_unk_40 = MP_MUSIC_PLAYING;
        m_unk_48 = 35000;
    }

    if (m_unk_48 > 0) {
        m_unk_48 -= deltaTime;
    } else if (MP_MUSIC[m_unk_8 * 10 + m_unk_44]) {
        if (!VoxSoundManager::GetInstance()->IsPlaying(MP_MUSIC[m_unk_8 * 10 + m_unk_44])) {
            m_unk_48 = random(30000, 45000);
            m_unk_44 = random(1, 8);
            VoxSoundManager::GetInstance()->Play(MP_MUSIC[m_unk_8 * 10 + m_unk_44], glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        }
    }
}

void MpManager::MP_PlayMusic(int music)
{
    if (music == 1) {
        m_unk_44 = 0;
        VoxSoundManager::GetInstance()->Play(MP_MUSIC[m_unk_8 * 10 + m_unk_44], glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
    } else if (music == 2) {
        if (m_unk_44 >= 0 && MP_MUSIC[m_unk_8 * 10 + m_unk_44])
            VoxSoundManager::GetInstance()->Stop(MP_MUSIC[m_unk_8 * 10 + m_unk_44], 800);
        m_unk_44 = 9;
        VoxSoundManager::GetInstance()->Play(MP_MUSIC[m_unk_8 * 10 + m_unk_44], glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
    }
}

void MpManager::MP_StopMusic()
{
    m_unk_48 = 0;
    m_unk_40 = MP_MUSIC_STOPPED;
    if (MP_MUSIC[m_unk_8 * 10 + m_unk_44])
        VoxSoundManager::GetInstance()->Stop(MP_MUSIC[m_unk_8 * 10 + m_unk_44], 800);
}

void MpManager::MP_Update321GoTimer(int deltaTime)
{
    if (m_unk_38 > 0) {
        if (m_unk_38 > 5500) {
            if (m_unk_3C == 5) {
                static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->ShowWaitingText(false, false);
                m_unk_3C = 4;
            }
        } else if (m_unk_38 > 4000) {
            if (m_unk_3C == 4) {
                static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->ShowWaitingText(false, true);
                static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->Show321(true, "3");
                VoxSoundManager::GetInstance()->Play("sfx_counter_321", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
                m_unk_3C = 3;
            }
        } else if (m_unk_38 > 2500) {
            if (m_unk_3C == 3) {
                static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->Show321(true, "2");
                VoxSoundManager::GetInstance()->Play("sfx_counter_321", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
                m_unk_3C = 2;
            }
        } else if (m_unk_38 > 1000) {
            if (m_unk_3C == 2) {
                static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->Show321(true, "1");
                VoxSoundManager::GetInstance()->Play("sfx_counter_321", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
                m_unk_3C = 1;
            }
        } else if (m_unk_3C == 1) {
            static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->Show321(true, 0);
            VoxSoundManager::GetInstance()->Play("sfx_counter_start", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            m_unk_3C = 0;
        }

        m_unk_38 -= deltaTime;
        if (m_unk_38 < 0) {
            static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->Show321(false, "");
            m_unk_38 = 0;
        }
    } else if (m_unk_38 == -1) {
        InitPostEffect();
        static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->ShowWaitingText(true, false);
    }
}

void MpManager::MP_ServerSendPositionsMessage()
{
    MpPlayer *player = m_unk_4510[m_unk_4];
    player->m_unk_90 = static_cast<PlayerComponent *>(player->m_gameObject->GetComponent(COMPONENT_PLAYER))->GetAimPitch();

    for (int i = 0; i < MP_MAX_PLAYERS; ++i) {
        if (MP_IsPlayerAssigned(i))
            MP_AddToPositionsMessage(i);
    }

    if (m_unk_3D0C) {
        m_unk_3D0C->packMessage();
        if (m_unk_3D0C->getMessageLen() > MP_EMPTY_MESSAGE_LENGTH) {
            if (m_unk_3D0C->isPacketError())
                m_comms->CommsLog(3, "MP_ServerSendPositionsMessage: m_playerPositions memory overflow\n");
            for (int i = 0; i < MP_MAX_DEVICES; ++i) {
                if (m_unk_4FE[i]) {
                    if (m_comms->PutMessageInQueue(m_unk_3D0C->m_messageBody, m_unk_3D0C->getMessageLen(), i, false, false, false) < 0)
                        m_comms->CommsLog(3, "MP_ServerSendPositionsMessage: m_playerPositions message failed\n");
                }
            }
        }
    }
}

void MpManager::ComputeConnectivityState()
{
    if (m_unk_4524 > 0 && static_cast<unsigned int>(S_GetTime() - m_unk_4520) > 950) {
        m_unk_4524--;
        m_unk_4520 = S_GetTime();
    }

    for (int i = 0; i < MP_MAX_PLAYERS; ++i) {
        if (!MP_IsPlayerAssigned(i) || m_unk_4 == i)
            continue;
        if (static_cast<unsigned int>(S_GetTime() - m_unk_4510[i]->m_unk_80) > 2000) {
            m_unk_4510[i]->m_unk_84 = 0;
            int fps = g_device->m_nullDriver->getFPS();
            if (m_unk_4510[i]->m_unk_78 > fps * 2 >> 1)
                m_unk_4510[i]->m_unk_84 = 1;
            if (m_unk_4510[i]->m_unk_7C > fps * 2 >> 1) {
                m_unk_4510[i]->m_unk_84 = 2;
                if (m_unk_4510[i]->m_unk_88 == 0)
                    m_unk_4510[i]->m_unk_88 = S_GetTime();
            } else {
                m_unk_4510[i]->m_unk_88 = 0;
            }
            m_unk_4510[i]->m_unk_80 = S_GetTime();
            m_unk_4510[i]->m_unk_78 = 0;
            m_unk_4510[i]->m_unk_7C = 0;
        }
    }
}

void MpManager::MP_ModifyPlayerDetailsWithDevice(char *name, int device)
{
    int team = MP_GetPlayerDefaultTeam(-1);

    for (int i = 0; i < MP_MAX_PLAYERS; ++i) {
        if (m_playerInfos[i].m_unk_15 == device) {
            if (name)
                memcpy(m_playerInfos[i].m_name, name, MP_NAME_LENGTH);
            m_comms->CommsLog(1, "MpManager: added allready %s, device %d, player %d\n", name, device, m_playerInfos[i].m_unk_17);
            return;
        }
    }

    for (int i = 0; i < MP_MAX_PLAYERS; ++i) {
        if (m_playerInfos[i].m_unk_0 == 1 && m_playerInfos[i].m_unk_15 == -1 && team == m_playerInfos[i].m_unk_18) {
            m_playerInfos[i].m_unk_15 = device;
            if (name)
                memcpy(m_playerInfos[i].m_name, name, MP_NAME_LENGTH);
            m_comms->CommsLog(1, "MpManager: MP_AddPlayerDetails %s, device %d, player %d, team &d\n", name, device, m_playerInfos[i].m_unk_17,
                m_playerInfos[i].m_unk_18);
            return;
        }
    }

    for (int i = 0; i < MP_MAX_PLAYERS; ++i) {
        if (m_playerInfos[i].m_unk_0 == 1 && m_playerInfos[i].m_unk_15 == -1) {
            m_playerInfos[i].m_unk_15 = device;
            if (name)
                memcpy(m_playerInfos[i].m_name, name, MP_NAME_LENGTH);
            m_comms->CommsLog(1, "MpManager: MP_AddPlayerDetails %s, device %d, player %d\n", name, device, m_playerInfos[i].m_unk_17,
                m_playerInfos[i].m_unk_18);
            return;
        }
    }

    m_comms->CommsLog(3, "MpManager: MP_AddPlayerDetails failed - no empty slot for %s!\n", name);
}

int MpManager::MP_GetPlayerDefaultTeam(int playerId)
{
    int team1 = 0;
    int team2 = 0;
    unsigned int defaultTeam = 0;
    if (m_unk_C == MP_MODE_TEAM) {
        MP_GetNumberOfPlayersPerTeam(team1, team2);
        if (playerId > 0) {
            if (m_unk_4510[playerId]->m_unk_18 == 1)
                team1--;
            else if (m_unk_4510[playerId]->m_unk_18 == 2)
                team2--;
        }

        if (team1 > team2)
            defaultTeam = 2;
        else if (team1 < team2)
            defaultTeam = 1;
        else
            defaultTeam = m_unk_2C[1] > m_unk_2C[0] ? 1 : 2;
    }
    return defaultTeam;
}

bool MpManager::MP_CheckEndGame()
{
    bool finished = m_unk_10 > 0 && m_unk_4D4 > 0 && m_unk_10 * 60000 < S_GetTime() - m_unk_4C - m_unk_4D4;

    if (m_unk_14 > 0) {
        for (int i = 0; i < m_unk_4510.size(); ++i) {
            if (m_unk_C == MP_MODE_DEATHMATCH) {
                if (m_unk_4510[i]->m_unk_38 >= m_unk_14)
                    finished = true;
            } else if (m_unk_C == MP_MODE_TEAM) {
                if (m_unk_2C[0] >= m_unk_14 || m_unk_2C[1] >= m_unk_14)
                    finished = true;
            }
        }
    }

    if (m_unk_C == MP_MODE_TEAM && m_unk_4D4 > 0) {
        int team1 = 0;
        int team2 = 0;
        MP_GetNumberOfPlayersPerTeam(team1, team2);
        if (team1 == 0 || team2 == 0) {
            finished = true;
            if (m_unk_10 > 0)
                m_unk_10 = 0;
        }
    }

    if (finished) {
        m_unk_34FC++;
        if (m_unk_34FC == 0)
            m_unk_3504->addByte(MP_MESSAGE_END_GAME);
        finished = m_unk_34FC > 4;
    }
    return finished;
}

void MpManager::MP_GetNumberOfPlayersPerTeam(int &team1, int &team2)
{
    team1 = 0;
    team2 = 0;
    if (m_unk_C == MP_MODE_TEAM) {
        for (int i = 0; i < MP_MAX_PLAYERS; ++i) {
            if (MP_IsPlayerAssigned(i)) {
                if (m_unk_4510[i]->m_unk_18 == 1)
                    team1++;
                else if (m_unk_4510[i]->m_unk_18 == 2)
                    team2++;
            }
        }
    }
}

template<typename T, typename U> inline bool hIsEqual(T a, U b) { return a == b; }

void MpManager::MP_GetClosestEnemyAndFriendDistTo(int team, const glitch::core::vector3df &position, float &friendDistance, float &enemyDistance)
{
    enemyDistance = 3.4028235e+38f;
    friendDistance = 3.4028235e+38f;

    int i;
    if (hIsEqual(m_unk_C, MP_MODE_TEAM)) {
        int enemyTeam = team == 1 ? 2 : 1;
        for (i = 0; i < MP_MAX_PLAYERS; ++i) {
            if (!MP_IsPlayerAssigned(i))
                continue;
            MpPlayer *player = m_unk_4510[i];
            if (!IsInactive(player)) {
                float distance = position.getDistanceFrom(player->m_gameObject->m_unk_58);
                if (player->m_unk_18 == enemyTeam) {
                    if (distance < enemyDistance)
                        enemyDistance = distance;
                } else if (player->m_unk_18 == team) {
                    if (distance < friendDistance)
                        friendDistance = distance;
                }
            }
        }
    } else {
        for (i = 0; i < MP_MAX_PLAYERS; ++i) {
            if (!MP_IsPlayerAssigned(i))
                continue;
            MpPlayer *player = m_unk_4510[i];
            if (!IsInactive(player)) {
                float distance = position.getDistanceFrom(player->m_gameObject->m_unk_58);
                if (distance < enemyDistance)
                    enemyDistance = distance;
            }
        }
    }
}

glitch::core::vector3df MpManager::MP_GetVelocity(int playerId, unsigned int time)
{
    MpPlayer *player = m_unk_4510[playerId];
    int lastTime = player->m_unk_48;
    glitch::core::vector3df velocity;
    int count = player->m_unk_50.size();
    if (count > 1 && lastTime != 0) {
        PlayerPosition last = player->m_unk_50[count - 1];
        PlayerPosition previous = player->m_unk_50[count - 2];
        glitch::core::vector3df delta = last.m_unk_0 - previous.m_unk_0;
        if (delta.getLength() > 400.0f)
            return velocity;
        unsigned int interval = last.m_unk_C - previous.m_unk_C;
        if (interval != 0)
            velocity = delta * (time - m_unk_4510[playerId]->m_unk_48) / interval;
    }
    return velocity;
}

void MpManager::MP_ResetGameDetails()
{
    m_unk_4 = -1;
    m_unk_8 = -1;
    m_unk_C = 0;
    m_unk_10 = 0;
    m_unk_14 = 0;
    m_unk_18 = -1;
    m_unk_1C = 1;
    m_unk_20 = 0;
    m_unk_24 = 0;
    m_unk_34F8 = false;
    m_unk_2C[0] = 0;
    m_unk_2C[1] = 0;
    m_unk_36 = true;
    m_unk_38 = 0;
    m_unk_3C = 0;
    m_unk_40 = MP_MUSIC_NONE;
    m_unk_44 = -1;
    m_unk_48 = 0;
    m_unk_34 = false;
    m_unk_4529 = false;
    m_unk_4524 = -1;
    m_unk_34FC = -1;
    for (int i = 0; i < MP_MAX_DEVICES; ++i)
        m_unk_4FE[i] = false;
    m_unk_3500 = false;
    m_unk_451C = false;
    m_unk_51C = 0;
    m_unk_4C = 0;
    m_unk_4D4 = 0;

    for (int i = 0; i < MP_MAX_DEVICES; ++i) {
        m_unk_4E0[i] = false;
        m_unk_3408[i] = -1;
        m_unk_3480[i] = 0;
    }

    for (int i = 0; i < MP_MAX_PLAYERS; ++i) {
        m_playerInfos[i].m_unk_0 = 0;
        m_playerInfos[i].m_unk_15 = -1;
        m_playerInfos[i].m_unk_16 = -1;
        m_playerInfos[i].m_unk_17 = -1;
        m_playerInfos[i].m_unk_18 = -1;
        m_playerInfos[i].m_unk_19 = -1;
        memset(m_playerInfos[i].m_name, 0, MP_NAME_LENGTH);
    }

    for (int i = 0; i < MP_MAX_DEVICES; ++i) {
        memset(m_unk_50[i].m_name, 0, MP_NAME_LENGTH);
        m_unk_50[i].m_unk_14 = -1;
        m_unk_50[i].m_unk_18 = 0;
    }
}

void MpManager::MP_ServerSendPings(int device)
{
    UDPPacket *packet = new UDPPacket(39);
    packet->addByte(MP_MESSAGE_PINGS);
    packet->addByte(m_comms->GetConnectedDevicesNo());

    for (int i = 0; i < MP_MAX_DEVICES; ++i) {
        if (m_comms->IsDeviceConnected(i)) {
            packet->addByte(i);
            packet->addByte(m_comms->m_unk_14C[i]);
            int ping = m_comms->m_unk_14C[i];
            for (int j = 0; j < MP_MAX_PLAYERS; ++j) {
                int playerDevice = m_playerInfos[j].m_unk_15;
                if (i == playerDevice)
                    m_playerInfos[j].m_unk_16 = ping;
            }
        }
    }

    packet->packMessage();
    if (packet->isPacketError())
        m_comms->CommsLog(3, "MP_ServerSendPings: playersPings memory overflow\n");
    if (m_comms->PutMessageInQueue(packet->m_messageBody, 39, device, false, false, false) < 0)
        m_comms->CommsLog(3, "MP_ServerSendPings: playersPings message failed\n");
    delete packet;
}

int MpManager::insertSorted(std::vector<PlayerPosition> &positions, PlayerPosition position, int maxSize)
{
    int index = -1;
    if (positions.size() == 0 || positions[0].m_unk_C < position.m_unk_C) {
        positions.insert(positions.end(), position);
        index = 0;
    } else {
        int time = 0;
        int i = 1;
        for (std::vector<PlayerPosition>::iterator it = positions.begin(); it < positions.end(); ++it, ++i) {
            time = it->m_unk_C;
            if (position.m_unk_C < (it + 1)->m_unk_C && position.m_unk_C > time) {
                positions.insert(it + 1, position);
                index = i;
                break;
            }
        }
    }

    while (positions.size() >= maxSize)
        positions.erase(positions.begin());
    return index;
}

void MpManager::MP_ClientSendPositionsMessage()
{
    UDPPacket *packet = new UDPPacket(28);
    MpPlayer *player = m_unk_4510[m_unk_4];
    int count = player->m_unk_5C.size();
    if (count <= 0)
        return;

    PlayerComponent *playerComponent = static_cast<PlayerComponent *>(player->m_gameObject->GetComponent(COMPONENT_PLAYER));
    int heading = static_cast<int>(m_unk_4510[m_unk_4]->m_gameObject->m_unk_64.Z / 359.0f * 255.0f);
    float aimPitch = playerComponent->GetAimPitch();
    int zone = CLevel::GetLevel()->GetZonesManager()->FindZoneIndex(m_unk_4510[m_unk_4]->m_gameObject->m_unk_CC->m_unk_44);

    packet->addByte(MP_MESSAGE_POSITION);
    packet->addInt(player->m_unk_5C[count - 1].m_unk_C);
    packet->addByte((static_cast<unsigned char>(zone) << 4) | m_unk_4);
    packet->addByte(m_unk_4510[m_unk_4]->m_unk_94);
    packet->addFloat16(player->m_unk_5C[count - 1].m_unk_0.X);
    packet->addFloat16(player->m_unk_5C[count - 1].m_unk_0.Y);
    packet->addFloat16(player->m_unk_5C[count - 1].m_unk_0.Z);
    packet->addByte(heading);
    packet->addByte((static_cast<int>(aimPitch * 0.5f) + 45) | ((zone >> 4) << 7));

    packet->packMessage();
    if (packet->isPacketError())
        m_comms->CommsLog(3, "MP_ClientSendPositionsMessage: sendPosRot memory overflow\n");
    if (m_comms->PutMessageInQueue(packet->m_messageBody, packet->getMessageLen(), 0, false, false, false) < 0)
        m_comms->CommsLog(3, "MP_ClientSendPositionsMessage: sendPosRot message failed\n");
    delete packet;
}

bool MpManager::MP_CheckLevelUp(int xp, int gainedXp) const
{
    int level = MP_GetPlayerLevel(xp);
    int newLevel = MP_GetPlayerLevel(xp + gainedXp);
    return level < newLevel;
}

void MpManager::MP_GetLevelCap(int xp, int &lower, int &upper)
{
    int level = MP_GetPlayerLevel(xp);
    if (level == 1) {
        lower = 0;
        upper = 80;
    } else if (level > 1) {
        lower = PLAYER_LEVEL_REQUIREMENT[level - 2];
        upper = PLAYER_LEVEL_REQUIREMENT[level - 1];
    }
}

void MpManager::MP_SendCommandsMessage()
{
    m_unk_3504->packMessage();
    if (m_unk_3504->getMessageLen() <= MP_EMPTY_MESSAGE_LENGTH)
        return;

    if (m_unk_3504->isPacketError())
        m_comms->CommsLog(3, "MP_SendCommandsMessage: m_playerCommands memory overflow\n");

    if (m_comms->m_unk_3C) {
        for (int i = 0; i < MP_MAX_DEVICES; ++i) {
            if (m_unk_4FE[i]) {
                if (m_comms->PutMessageInQueue(m_unk_3504->m_messageBody, m_unk_3504->getMessageLen(), i, true, false, false) < 0)
                    m_comms->CommsLog(3, "MP_SendCommandsMessage: m_playerCommands message failed\n");
            }
        }
    } else {
        if (m_comms->PutMessageInQueue(m_unk_3504->m_messageBody, m_unk_3504->getMessageLen(), MP_ALL_DEVICES, true, false, false) < 0)
            m_comms->CommsLog(3, "MP_SendCommandsMessage: m_playerCommands message failed\n");
    }
}

void MpManager::MP_AddPlayerDetails(char *name, int device, int playerId, int team, int level)
{
    for (int i = 0; i < MP_MAX_PLAYERS; ++i) {
        if (m_playerInfos[i].m_unk_0 <= 0) {
            m_playerInfos[i].m_unk_0 = 1;
            m_playerInfos[i].m_unk_15 = device;
            m_playerInfos[i].m_unk_17 = playerId;
            m_playerInfos[i].m_unk_18 = team;
            m_playerInfos[i].m_unk_19 = level;
            if (name) {
                int length = strlen(name);
                strncpy(reinterpret_cast<char *>(m_playerInfos[i].m_name), name, std::max<int>(length, MP_NAME_LENGTH));
            }
            m_comms->CommsLog(1, "MpManager: MP_AddPlayerDetails %s, device %d, player %d\n", name, device, playerId);
            return;
        }
    }
    m_comms->CommsLog(3, "MpManager: MP_AddPlayerDetails failed - no empty slot for %s!\n", name);
}

char *MpManager::MP_GetPlayerNameForIndex(int playerId)
{
    for (int i = 0; i < MP_MAX_PLAYERS; ++i) {
        if (m_playerInfos[i].m_unk_17 == playerId)
            return reinterpret_cast<char *>(m_playerInfos[i].m_name);
    }
    m_comms->CommsLog(3, "MpManager: MP_GetPlayerNameForIndex no playerId %d!\n", playerId);
    return 0;
}

void MpManager::MP_ClientAddRequestRespawnMessage()
{
    MpPlayer *player = m_unk_4510[m_unk_4];
    if (!player)
        return;

    UDPPacket *packet = new UDPPacket(19);
    packet->addByte(MP_MESSAGE_REQUEST_RESPAWN);
    packet->addInt(S_GetTime() - m_unk_4C);
    packet->addByte(player->m_unk_C);
    if (packet->isPacketError())
        m_comms->CommsLog(3, "MP_SendLobbyNames: newPlayerMsg memory overflow\n");
    if (m_comms->PutMessageInQueue(packet->m_messageBody, 19, MP_ALL_DEVICES, true, false, false) < 0)
        m_comms->CommsLog(3, "MP_SendLobbyNames: newPlayerMsg message failed\n");
    delete packet;
}

void MpManager::MP_UpdateHealthRegeneration()
{
    for (int i = 0; i < MP_MAX_PLAYERS; ++i) {
        if (m_playerInfos[i].m_unk_15 < 0)
            continue;
        int playerId = m_playerInfos[i].m_unk_17;
        if (m_unk_4510[playerId]->m_gameObject->IsDead())
            continue;
        if (m_unk_4510[playerId]->m_unk_2C + 6000 < S_GetTime()) {
            int elapsed = Application::GetInstance()->m_unk_74;
            float factor = m_unk_4510[playerId]->GetHealthRegenFactor();
            CGameObject *object = m_unk_4510[playerId]->m_gameObject;
            float maxHealth = object->GetMaxHealth();
            float health = object->GetHealth() + (factor * 1.5f) * elapsed * 0.001f;
            object->SetHealth(std::min(maxHealth, health));
        }
    }
}

void MpManager::MP_EndCommunication()
{
    MP_QuitMultiplayerGame();
    if (m_comms) {
        delete m_comms;
        m_comms = 0;
    }
}

bool MpManager::IsLocal()
{
    return m_comms->IsLocal();
}

void MpManager::MP_ServerSendGameState(int device)
{
    UDPPacket *packet = new UDPPacket(196);
    packet->addByte(MP_MESSAGE_GAME_STATE);
    packet->addByte(m_unk_2C[0]);
    packet->addByte(m_unk_2C[1]);

    for (int i = 0; i < MP_MAX_PLAYERS; ++i) {
        int playerId = m_playerInfos[i].m_unk_17;
        packet->addByte(m_playerInfos[i].m_unk_0);
        packet->addByte(m_playerInfos[i].m_unk_17);
        packet->addByte(m_playerInfos[i].m_unk_18);
        packet->addByte(m_playerInfos[i].m_unk_15);
        if (m_unk_4 != playerId)
            packet->addShort(m_unk_4510[playerId]->GetRemotePlayerComponent()->GetCurrentWeaponId());
        else
            packet->addShort(CLevel::GetLevel()->m_weaponManager->GetCurrentWeaponID());
        packet->addByte(m_unk_4510[playerId]->m_unk_8);
        packet->addInt(m_unk_4510[playerId]->m_unk_34);
        packet->addShort(m_unk_4510[playerId]->m_unk_38);
        packet->addShort(m_unk_4510[playerId]->m_unk_3C);
    }

    packet->packMessage();
    if (packet->isPacketError())
        m_comms->CommsLog(3, "MP_ServerSendGameState: gameState memory overflow\n");
    if (m_comms->PutMessageInQueue(packet->m_messageBody, 196, device, true, false, false) < 0)
        m_comms->CommsLog(3, "MP_ServerSendGameState: gameState message failed\n");
    delete packet;
}

void MpManager::AddNewConnectionMsg(const char *name, int type)
{
    for (int i = 0; i < MP_MAX_DEVICES; ++i) {
        if (m_unk_50[i].m_unk_14 == -1) {
            memcpy(m_unk_50[i].m_name, name, MP_NAME_LENGTH);
            m_unk_50[i].m_unk_14 = type;
            m_unk_50[i].m_unk_18 = S_GetTime();
            return;
        }
    }
}

MpManager::MpManager()
    : m_unk_0(0)
    , m_unk_8(-1)
    , m_unk_C(0)
    , m_unk_10(0)
    , m_unk_14(0)
    , m_unk_18(-1)
    , m_unk_1C(1)
    , m_unk_20(0)
    , m_unk_24(0)
    , m_unk_34(false)
    , m_unk_36(true)
    , m_unk_38(0)
    , m_unk_3C(0)
    , m_unk_40(MP_MUSIC_NONE)
    , m_unk_44(-1)
    , m_unk_48(0)
    , m_comms(0)
    , m_unk_4D8(false)
    , m_unk_4D9(false)
    , m_unk_4DA(false)
    , m_unk_4DB(false)
    , m_unk_4DC(0)
    , m_unk_34F8(false)
    , m_unk_3D08(0)
{
    MP_ASSERT(0 == Singleton, 164);
    Singleton = this;
    m_unk_2C[0] = 0;
    m_unk_2C[1] = 0;
    m_unk_35 = true;
}

void MpManager::MP_InitCommandsMessage()
{
    memset(m_unk_3508, 0, MP_BUFFER_SIZE);
    if (m_unk_3504) {
        delete m_unk_3504;
        m_unk_3504 = 0;
    }
    m_unk_3504 = new UDPPacket(m_unk_3508, MP_BUFFER_SIZE);
}

void MpManager::MP_InitPositionsMessage()
{
    memset(m_unk_3D10, 0, MP_BUFFER_SIZE);
    if (m_unk_3D0C) {
        delete m_unk_3D0C;
        m_unk_3D0C = 0;
    }
    m_unk_3D0C = new UDPPacket(m_unk_3D10, MP_BUFFER_SIZE);
}

void MpManager::MP_ServerSendNewPlayerMessage(int playerId)
{
    UDPPacket *packet = new UDPPacket(39);
    packet->addByte(MP_MESSAGE_NEW_PLAYER);
    MpPlayerInfo *details = MP_GetPlayerDetailsForPlayerId(playerId);
    packet->addByte(details->m_unk_17);
    packet->addByte(details->m_unk_0);
    packet->addByte(details->m_unk_15);
    packet->addByte(details->m_unk_18);
    packet->addByte(details->m_unk_19);
    packet->addBytes(details->m_name, MP_NAME_LENGTH);

    packet->packMessage();
    if (packet->isPacketError())
        m_comms->CommsLog(3, "MP_SendLobbyNames: newPlayerMsg memory overflow\n");
    if (m_comms->PutMessageInQueue(packet->m_messageBody, 39, MP_ALL_DEVICES, true, false, false) < 0)
        m_comms->CommsLog(3, "MP_SendLobbyNames: newPlayerMsg message failed\n");
    delete packet;

    if (m_unk_4 != playerId && FlashManager::GetInstance()->GetHud())
        static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->AddNotification(playerId, NOTIFICATION_JOINED);
    FlashManager::GetInstance()->UpdateScoreBoard();
}

void MpManager::MP_SendClock(int index, int time)
{
    UDPPacket *packet = new UDPPacket(19);
    packet->addByte(MP_MESSAGE_CLOCK);
    packet->addByte(index);
    packet->addInt(time);

    packet->packMessage();
    if (packet->isPacketError())
        m_comms->CommsLog(3, "MP_SendClock: sendClock memory overflow\n");
    if (m_comms->PutMessageInQueue(packet->m_messageBody, packet->getMessageLen(), 0, false, false, false) < 0)
        m_comms->CommsLog(3, "MP_SendClock: sendClock message failed\n");
    delete packet;
}

void MpManager::MP_AddToPositionsMessage(int playerId)
{
    MpPlayer *player = m_unk_4510[playerId];
    int count = player->m_unk_5C.size();
    if (count <= 0)
        return;

    int heading = static_cast<int>(player->m_gameObject->m_unk_64.Z / 359.0f * 255.0f);
    int pitch = static_cast<int>(player->m_unk_90 * 0.5f) + 45;
    int zone = CLevel::GetLevel()->GetZonesManager()->FindZoneIndex(player->m_gameObject->m_unk_CC->m_unk_44);

    m_unk_3D0C->addByte(MP_MESSAGE_POSITION);
    m_unk_3D0C->addInt(player->m_unk_5C[count - 1].m_unk_C);
    m_unk_3D0C->addByte((static_cast<unsigned char>(zone) << 4) | playerId);
    m_unk_3D0C->addByte(m_unk_4510[playerId]->m_unk_94);
    m_unk_3D0C->addFloat16(player->m_unk_5C[count - 1].m_unk_0.X);
    m_unk_3D0C->addFloat16(player->m_unk_5C[count - 1].m_unk_0.Y);
    m_unk_3D0C->addFloat16(player->m_unk_5C[count - 1].m_unk_0.Z);
    m_unk_3D0C->addByte(heading);
    m_unk_3D0C->addByte(((zone >> 4) << 7) | pitch);
}

bool MpManager::MP_AddPickUpItemMessage(int playerId, int objectId)
{
    if (m_comms->m_unk_3C) {
        CGameObject *object = CLevel::GetLevel()->FindObject(objectId);
        if (!object)
            return false;
        CPickableComponent *pickable = static_cast<CPickableComponent *>(object->GetComponent(0x36));
        if (!pickable)
            return false;
        if (m_unk_4 == playerId)
            pickable->ForcePickupAsWeapon();
        else
            pickable->Remove();
    }

    m_unk_3504->addByte(MP_MESSAGE_PICK_UP_ITEM);
    m_unk_3504->addByte(playerId);
    m_unk_3504->addShort(objectId);
    return true;
}

MpPlayer *MpManager::GetMpPlayer(CGameObject *object)
{
    int playerId;
    PlayerComponent *player = static_cast<PlayerComponent *>(object->GetComponent(COMPONENT_PLAYER));
    if (player) {
        playerId = player->m_unk_170;
    } else {
        RemotePlayerComponent *remotePlayer = static_cast<RemotePlayerComponent *>(object->GetComponent(COMPONENT_REMOTE_PLAYER));
        if (!remotePlayer)
            return 0;
        playerId = remotePlayer->m_unk_14;
    }
    return m_unk_4510[playerId];
}

void MpManager::MP_AddCreateObjectMessage(int objectId, int replicatedId, int zone, glitch::core::vector3df position)
{
    if (m_comms->m_unk_3C) {
        CGameObject *object = CLevel::GetLevel()->GetElementById(objectId, true, false);
        if (!object)
            return;
        object->Init(0);
        replicatedId = CLevel::GetLevel()->AddReplicatedObject(object);
        object->m_unk_54 = replicatedId;
        object->SetPosition(position);
        object->ChangeZone(CLevel::GetLevel()->GetZonesManager()->GetZoneFromIndex(zone));
        object->m_unk_CC->UpdateAddRemoveLists();
    }

    m_unk_3504->addByte(MP_MESSAGE_CREATE_OBJECT);
    m_unk_3504->addShort(objectId);
    m_unk_3504->addShort(replicatedId);
    m_unk_3504->addByte(zone);
    m_unk_3504->addFloat16(position.X);
    m_unk_3504->addFloat16(position.Y);
    m_unk_3504->addFloat16(position.Z);
}

void MpManager::MP_ServerAddBulletEffectMessage(int objectId, const glitch::core::vector3df &position)
{
    m_unk_3504->addByte(MP_MESSAGE_BULLET_EFFECT);
    m_unk_3504->addShort(objectId);
    m_unk_3504->addFloat16(position.X);
    m_unk_3504->addFloat16(position.Y);
    m_unk_3504->addFloat16(position.Z);
}

void MpManager::MP_AddStartJumpMessage(const glitch::core::vector2df &direction, int playerId)
{
    m_unk_3504->addByte(MP_MESSAGE_START_JUMP);
    m_unk_3504->addByte(playerId);
    m_unk_3504->addFloat16(direction.X);
    m_unk_3504->addFloat16(direction.Y);
}

static inline int asInt(int value)
{
    return (int)value;
}

static inline int zoneValue(int zone)
{
    int result = asInt(zone);
    return result;
}

void MpManager::MP_ServerSyncReplicatedObjects(int device)
{
    const std::deque<ReplicatedObject> &objects = CLevel::GetLevel()->GetReplicatedObjects();
    unsigned char buffer[MP_BUFFER_SIZE];
    UDPPacket *packet = new UDPPacket(buffer, MP_BUFFER_SIZE);

    std::deque<ReplicatedObject>::const_iterator it = objects.begin();
    while (it != objects.end()) {
        CGameObject *object = CLevel::GetLevel()->FindObject(it->m_replicatedObject);
        int zone = CLevel::GetLevel()->GetZonesManager()->FindZoneIndex(object->m_unk_CC->m_unk_44);
        packet->addByte(MP_MESSAGE_CREATE_OBJECT);
        packet->addShort(object->m_unk_7C);
        packet->addShort(object->m_unk_54);
        packet->addByte((zoneValue(zone)));
        packet->addFloat16(object->m_unk_58.X);
        packet->addFloat16(object->m_unk_58.Y);
        packet->addFloat16(object->m_unk_58.Z);
        ++it;
    }

    packet->packMessage();
    if (packet->isPacketError())
        m_comms->CommsLog(3, "MP_SyncReplicatedObjects: replicatedObjects memory overflow\n");
    if (packet->getMessageLen() > MP_EMPTY_MESSAGE_LENGTH &&
        m_comms->PutMessageInQueue(packet->m_messageBody, packet->getMessageLen(), device, true, false, false) < 0)
        m_comms->CommsLog(3, "MP_SyncReplicatedObjects: replicatedObjects message failed\n");
    delete packet;
}

void MpManager::MP_AddSwapWeaponMessage(int playerId, int weaponId)
{
    if (m_unk_3504) {
        m_unk_3504->addByte(MP_MESSAGE_SWAP_WEAPON);
        m_unk_3504->addByte(playerId);
        m_unk_3504->addShort(weaponId);
    }
}

void MpManager::MP_QuitMultiplayerGame()
{
    if (m_unk_3504) {
        delete m_unk_3504;
        m_unk_3504 = 0;
    }

    unsigned char buffer[MP_BUFFER_SIZE];
    if (m_comms && MP_IsWLanEnabled()) {
        buffer[MP_EMPTY_MESSAGE_LENGTH] = MP_MESSAGE_QUIT;
        if (m_comms->PutMessageInQueue(buffer, MP_EMPTY_MESSAGE_LENGTH + 1, MP_ALL_DEVICES, false, true, false) < 0)
            m_comms->CommsLog(2, "Comms: Send Quit message failed\n");
    }
}

void MpManager::MP_SendReqClock(int index, int device)
{
    UDPPacket *packet = new UDPPacket(15);
    packet->addByte(MP_MESSAGE_REQ_CLOCK);
    packet->addByte(index);

    packet->packMessage();
    if (packet->isPacketError())
        m_comms->CommsLog(3, "MP_SendReqClock: reqClock memory overflow\n");
    if (m_comms->PutMessageInQueue(packet->m_messageBody, packet->getMessageLen(), device, false, false, false) < 0)
        m_comms->CommsLog(3, "MP_SendReqClock: reqClock message failed\n");
    delete packet;
}

void MpManager::MP_AddActivatePerkMessage(int playerId, int perk)
{
    UDPPacket *packet = new UDPPacket(16);
    packet->addByte(MP_MESSAGE_ACTIVATE_PERK);
    packet->addByte(playerId);
    packet->addByte(perk);

    packet->packMessage();
    if (packet->isPacketError())
        m_comms->CommsLog(3, "AddActivatePerkMessage:  perkMsg memory overflow\n");
    if (m_comms->PutMessageInQueue(packet->m_messageBody, 16, MP_ALL_DEVICES, true, false, false) < 0)
        m_comms->CommsLog(3, "AddActivatePerkMessage:  perkMsg message failed\n");
    delete packet;
}

void MpManager::MP_AddActivateArmorMessage(int playerId, int armor)
{
    UDPPacket *packet = new UDPPacket(16);
    packet->addByte(MP_MESSAGE_ACTIVATE_ARMOR);
    packet->addByte(playerId);
    packet->addByte(armor);

    packet->packMessage();
    if (packet->isPacketError())
        m_comms->CommsLog(3, "AddActivateArmorMessage:  armorMsg memory overflow\n");
    if (m_comms->PutMessageInQueue(packet->m_messageBody, 16, MP_ALL_DEVICES, true, false, false) < 0)
        m_comms->CommsLog(3, "AddActivateArmorMessage:  armorMsg message failed\n");
    delete packet;
}

void MpManager::MP_ClientSendHelpTauntMessage(int playerId, int character, int sound)
{
    UDPPacket *packet = new UDPPacket(16);
    packet->addByte(MP_MESSAGE_HELP_TAUNT);
    packet->addByte(playerId);
    packet->addByte(sound);

    packet->packMessage();
    if (packet->isPacketError())
        m_comms->CommsLog(3, "MP_ClientSendHelpTauntMessage: sendHelp memory overflow\n");
    if (m_comms->PutMessageInQueue(packet->m_messageBody, packet->getMessageLen(), MP_ALL_DEVICES, true, false, false) < 0)
        m_comms->CommsLog(3, "MP_ClientSendHelpTauntMessage: sendHelp message failed\n");
    delete packet;
}

unsigned char MpManager::MP_GetPlayerIndexForDevice(int device)
{
    for (int i = 0; i < MP_MAX_PLAYERS; ++i) {
        int playerDevice = m_playerInfos[i].m_unk_15;
        if (playerDevice == device)
            return m_playerInfos[i].m_unk_17;
    }
    m_comms->CommsLog(3, "MpManager: MP_GetPlayerIndexForDevice no playerId for device %d!\n", device);
    return -1;
}

char *MpManager::MP_GetPlayerNameForDevice(int device)
{
    for (int i = 0; i < MP_MAX_PLAYERS; ++i) {
        int playerDevice = m_playerInfos[i].m_unk_15;
        if (playerDevice == device)
            return reinterpret_cast<char *>(m_playerInfos[i].m_name);
    }
    m_comms->CommsLog(3, "MpManager: MP_GetPlayerNameForDevice no playerId for device %d!\n", device);
    return 0;
}

bool MpManager::MP_IsPlayerAssigned(int playerId)
{
    return MP_GetPlayerDetailsForPlayerId(playerId)->m_unk_15 != -1;
}

MpPlayerInfo *MpManager::MP_GetPlayerDetailsForPlayerId(int playerId)
{
    for (int i = 0; i < MP_MAX_PLAYERS; ++i) {
        if (m_playerInfos[i].m_unk_17 == playerId)
            return &m_playerInfos[i];
    }
    m_comms->CommsLog(3, "MpManager: MP_GetPlayerDetailsForPlayerId no playerDetails for playerId %d!\n", playerId);
    MP_ASSERT(false, 2806);
    return &m_playerInfos[0];
}

void MpManager::MP_UpdatePlayerVisibility()
{
    bool dead = CLevel::GetLevel()->GetPlayer()->IsDead();
    static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->UpdateMpTargetVisibility(!dead);
}

void MpManager::InitPostEffect()
{
    CLevel::GetLevel()->StartPostEffect(6);
    CLevel::GetLevel()->SetEffectDesaturateParams(0.5f);
}

void MpManager::MP_AddEnablePlayer(int playerId)
{
    m_unk_3504->addByte(MP_MESSAGE_ENABLE_PLAYER);
    m_unk_3504->addByte(playerId);
}

void MpManager::MP_AddReloadWeaponMessage(int playerId)
{
    m_unk_3504->addByte(MP_MESSAGE_RELOAD_WEAPON);
    m_unk_3504->addByte(playerId);
}

void MpManager::MP_AddChangeWeaponMessage(int playerId)
{
    m_unk_3504->addByte(MP_MESSAGE_CHANGE_WEAPON);
    m_unk_3504->addByte(playerId);
}

void MpManager::MP_AddStartMatchMessage(bool started)
{
    m_unk_3504->addByte(MP_MESSAGE_START_MATCH);
    m_unk_3504->addByte(started);
}

void MpManager::MP_ResumeMusic()
{
    m_unk_40 = MP_MUSIC_RESUMED;
}

bool MpManager::MP_MatchStarted()
{
    return !m_unk_36 && m_unk_38 < 1000;
}

int MpManager::MP_GetPlayerLevel(int xp) const
{
    int level = 1;
    while (xp >= PLAYER_LEVEL_REQUIREMENT[level - 1]) {
        if (++level == MP_MAX_LEVEL)
            break;
    }
    return level;
}

bool MpManager::IsOnline() const
{
    return m_unk_0 == MP_CONNECTION_ONLINE;
}

bool MpManager::IsWiFi() const
{
    return m_unk_0 == MP_CONNECTION_WIFI;
}

bool MpManager::IsBluetooth() const
{
    return m_unk_0 == MP_CONNECTION_BLUETOOTH;
}

bool MpManager::IsTeamGame() const
{
    return m_unk_C == MP_MODE_TEAM;
}

bool MpManager::IsMultiplayerGame() const
{
    return m_comms != 0;
}

Comms *MpManager::GetComms()
{
    return m_comms;
}

bool MpManager::IsServer()
{
    return m_comms->m_unk_3C;
}

const int MpManager::POSITION_SYNC_INTERVAL = 66;

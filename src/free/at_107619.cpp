#include "functions.h"
#include "globals.h"
#include "game/VoxSoundManager.h"
#include "game/CMinigameControls.h"
#include "game/CZonePortal.h"
#include "game/CZonesManager.h"
#include "game/CZone.h"
#include "game/CGameObject.h"
#include "game/CLevel.h"
#include "game/CSpawnPointObject.h"

void PlayerMoveToSpawnpoint(lua_State *state)
{
    TeleportPlayerToZone(state);
}

bool StopAllSounds(lua_State *state)
{
    VoxSoundManager **voxSoundManager = static_cast<VoxSoundManager **>(&VoxSoundManager::Singleton);
    if (!VoxSoundManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d, "../../src/IO/Audio/VoxSoundManager.h");
    }
    (*voxSoundManager)->StopAllSounds(100);
    return 0;
}

extern "C" int lua_tointeger(lua_State *, int);
extern "C" void lua_pushboolean(lua_State *, int);

bool EnablePortal(lua_State *state)
{
    int number = lua_tointeger(state, 1);
    CZonesManager **zonesManager = static_cast<CZonesManager **>(&CZonesManager::Singleton);
    if (!CZonesManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x56, "../../src/Gameplay/Core/Zones/ZonesManager.h");
    }
    CZonePortal *zonePortal = (*zonesManager)->FindPortal(number);
    if (zonePortal) {
        zonePortal->m_unk_C = 1;
    }
    return 0;
}

bool IsMinigameSuccess(lua_State *state)
{
    CMinigameControls **minigameControls = static_cast<CMinigameControls **>(&CMinigameControls::Singleton);
    if (!CMinigameControls::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x12, "../../src/Game/Gameplay/MinigameControls.h");
    }
    CMinigameControls *object = *minigameControls;
    lua_pushboolean(state, object->success());
    return 1;
}

bool IsMinigameTimeout(lua_State *state)
{
    CMinigameControls **minigameControls = static_cast<CMinigameControls **>(&CMinigameControls::Singleton);
    if (!CMinigameControls::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x12, "../../src/Game/Gameplay/MinigameControls.h");
    }
    CMinigameControls *object = *minigameControls;
    lua_pushboolean(state, object->timeout());
    return 1;
}

extern "C" int lua_toboolean(lua_State *, int);

bool EnableAltNavMesh(lua_State *state)
{
    int number = lua_tointeger(state, 1);
    int number2 = lua_toboolean(state, 2);
    CZonesManager **zonesManager = static_cast<CZonesManager **>(&CZonesManager::Singleton);
    if (!CZonesManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x56, "../../src/Gameplay/Core/Zones/ZonesManager.h");
    }
    CZone *zone = (*zonesManager)->FindZone(number);
    if (zone) {
        zone->m_unk_D4 = number2 != 0;
    }
    return 0;
}

bool TeleportPlayerToZone(lua_State *state)
{
    int number = lua_tointeger(state, 1);
    CGameObject *object = CLevel::GetLevel()->GetPlayer();
    CSpawnPointObject *spawnPointObject = CLevel::GetLevel()->FindSpawnPointInRooms(number);
    if (spawnPointObject) {
        object->SetPosition(spawnPointObject->m_unk_58);
        object->SetRotation(spawnPointObject->m_unk_64);
        object->SetZone(spawnPointObject->m_unk_CC);
        CZonesManager **zonesManager = static_cast<CZonesManager **>(&CZonesManager::Singleton);
        CZone *zone = spawnPointObject->m_unk_CC;
        if (!CZonesManager::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x56, "../../src/Gameplay/Core/Zones/ZonesManager.h");
        }
        (*zonesManager)->TeleportInZone(zone);
        CLevel *level = CLevel::GetLevel();
        level->GetPlayerComponent()->m_gameCamera->ResetInterpolation();
        CLevel *level2 = CLevel::GetLevel();
        level2->GetPlayerComponent()->m_unk_2F8 = reinterpret_cast<CGameObject *>(0xff7fffff);
        CLevel::GetLevel()->RunSpawnScript(number);
    }
    return 0;
}

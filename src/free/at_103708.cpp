#include "game/CLevel.h"
#include "functions.h"
#include "globals.h"
#include "game/CGameObject.h"
#include "glitch/scene/ISceneNode.h"
#include "game/CHealthComponent.h"
#include "game/CSpawnPointObject.h"

extern "C" void lua_pushinteger(lua_State *, int);

bool GetCurrentPostEffect(lua_State *state)
{
    lua_pushinteger(state, CLevel::GetLevel()->m_unk_17C);
    return 1;
}

extern "C" int lua_tointeger(lua_State *, int);
extern "C" int lua_toboolean(lua_State *, int);

bool SnapToCollision(lua_State *state)
{
    int number = lua_tointeger(state, 1);
    CGameObject *gameObject = CLevel::GetLevel()->FindObject(number);
    if (gameObject) {
        gameObject->SnapToCollision();
    }
    return 0;
}

bool ForceMCToWalk(lua_State *state)
{
    int number = lua_toboolean(state, 1);
    CLevel *object = CLevel::GetLevel();
    object->GetPlayerComponent()->ForceWalk(number != 0);
    return 0;
}

extern "C" void lua_pushboolean(lua_State *, int);

bool Checkpoint(lua_State *state)
{
    int number = lua_tointeger(state, 1);
    CSpawnPointObject *spawnPointObject = CLevel::GetLevel()->FindSpawnPointInRooms(number);
    CGameObject *gameObject = CLevel::GetLevel()->GetPlayer();
    if (!gameObject->IsDead() && spawnPointObject != 0) {
        CLevel *object = CLevel::GetLevel();
        object->GetPlayerComponent()->SaveGame(spawnPointObject);
    }
    return 0;
}

bool IsDead(lua_State *state)
{
    int number = lua_tointeger(state, 1);
    CGameObject *gameObject = CLevel::GetLevel()->FindObject(number);
    if (!gameObject) {
        return 0;
    }
    lua_pushboolean(state, gameObject->IsDead());
    return 1;
}

bool ShowShadow(lua_State *state)
{
    int number = lua_tointeger(state, 1);
    int number2 = lua_toboolean(state, 2);
    CGameObject *object = CLevel::GetLevel()->FindObject(number);
    if (!object) {
        return 0;
    }
    glitch::scene::ISceneNode *sceneNode = object->GetSceneNode()->getSceneNodeFromUID("shadow-node");
    if (sceneNode) {
        sceneNode->setVisible(static_cast<unsigned int>(number2 != 0));
    }
    return 0;
}

bool NPCShoot(lua_State *state)
{
    CGameObject *gameObject;
    int number = lua_tointeger(state, 1);
    CGameObject *gameObject2 = CLevel::GetLevel()->FindObject(number);
    if (gameObject2 != 0 && gameObject2->m_unk_EC) {
        if (gameObject2->m_awarenessComponent) {
            gameObject = reinterpret_cast<CGameObject **>(gameObject2->m_awarenessComponent)[0x1e];
        } else {
            gameObject = 0;
        }
        gameObject2->m_unk_EC->Fire(gameObject, 1);
    }
    return 0;
}

bool SetImmortal(lua_State *state)
{
    int number = lua_tointeger(state, 1);
    int number2 = lua_toboolean(state, 2);
    CGameObject *object = CLevel::GetLevel()->FindObject(number);
    if (!object) {
        return 0;
    }
    CHealthComponent *healthComponent = static_cast<CHealthComponent *>(object->GetComponent(0x11));
    if (healthComponent) {
        healthComponent->SetImmortal(number2 != 0);
    }
    return 0;
}

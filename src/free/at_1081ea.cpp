#include "game/CLuaScriptManager.h"
#include "functions.h"
#include "globals.h"
#include "game/CEffectComponent.h"
#include "game/CGameObject.h"
#include "game/CLevel.h"
#include "game/VoxSoundManager.h"
#include "glitch/core/vector3d.h"

bool CheckIfInCinematicSkipMode()
{
    CLuaScriptManager **luaScriptManager = static_cast<CLuaScriptManager **>(&CLuaScriptManager::Singleton);
    if (!CLuaScriptManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xa3, "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Scripts/LuaScript.h");
    }
    CLuaScriptManager *object = *luaScriptManager;
    return object->ShouldSkipCinematic(0);
}

extern "C" const char *lua_tolstring(lua_State *, int, unsigned int *);
extern "C" int lua_tointeger(lua_State *, int);

bool PlaySoundAtObjectDynamic(lua_State *state)
{
    if (!CheckIfInCinematicSkipMode()) {
        int number = lua_tointeger(state, 1);
        lua_tolstring(state, 2, 0);
        lua_tolstring(state, 3, 0);
        CLevel::GetLevel()->FindObject(number);
    }
    return 0;
}

bool StartEffect(lua_State *state)
{
    if (CheckIfInCinematicSkipMode()) {
        return 0;
    }
    int number = lua_tointeger(state, 1);
    CGameObject *object = CLevel::GetLevel()->FindObject(number);
    if (object) {
        CEffectComponent *effectComponent = static_cast<CEffectComponent *>(object->GetComponent(0x47));
        effectComponent->SetVisible(1);
        effectComponent->Restart(0);
    }
    return 0;
}

extern "C" int luaL_ref(...);
extern "C" void lua_settop(lua_State *, int);

bool PlaySound(lua_State *state)
{
    glitch::core::vector3d<float> a_vector3d;
    if (CheckIfInCinematicSkipMode()) {
        return 0;
    }
    char *text = lua_tolstring(state, 1, 0);
    VoxSoundManager **voxSoundManager = static_cast<VoxSoundManager **>(&VoxSoundManager::Singleton);
    a_vector3d.X = 0.0f;
    a_vector3d.Y = 0.0f;
    a_vector3d.Z = 0.0f;
    if (!VoxSoundManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d, "../../src/IO/Audio/VoxSoundManager.h");
    }
    (*voxSoundManager)->Play(text, a_vector3d, 0, 0);
    return 0;
}

bool StartInNewThread(lua_State *state)
{
    int number = luaL_ref(state, 0xffffd8f0);
    if (number == -1) {
        printf("assert %s failed(%d) %s\n", "false", 0x1b8, "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Scripts/ScriptFunctions.cpp");
    }
    lua_settop(state, 0);
    CLuaScriptManager **luaScriptManager = static_cast<CLuaScriptManager **>(&CLuaScriptManager::Singleton);
    if (!CLuaScriptManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xa3, "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Scripts/LuaScript.h");
    }
    (*luaScriptManager)->StartFunction(number, 0, 0);
    return 0;
}

bool SetMusicState(lua_State *state)
{
    char *text = lua_tolstring(state, 1, 0);
    char *text2 = lua_tolstring(state, 2, 0);
    VoxSoundManager **voxSoundManager = static_cast<VoxSoundManager **>(&VoxSoundManager::Singleton);
    if (!VoxSoundManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d, "../../src/IO/Audio/VoxSoundManager.h");
    }
    (*voxSoundManager)->SetInteractiveMusicState(text, text2);
    return 0;
}

bool PlaySoundAtObject(lua_State *state)
{
    if (CheckIfInCinematicSkipMode()) {
        return 0;
    }
    int number = lua_tointeger(state, 1);
    char *text = lua_tolstring(state, 2, 0);
    CGameObject *gameObject = CLevel::GetLevel()->FindObject(number);
    VoxSoundManager **voxSoundManager = static_cast<VoxSoundManager **>(&VoxSoundManager::Singleton);
    if (gameObject) {
        if (!VoxSoundManager::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d, "../../src/IO/Audio/VoxSoundManager.h");
        }
        (*voxSoundManager)->Play(text, gameObject->m_unk_58, 0, 0);
    }
    return 0;
}

bool PlaySoundIfNotPlaying(lua_State *state)
{
    glitch::core::vector3d<float> a_vector3d;
    char *text = lua_tolstring(state, 1, 0);
    int number = lua_tointeger(state, 2);
    int number2 = lua_tointeger(state, 3);
    int number3 = lua_tointeger(state, 4);
    VoxSoundManager **voxSoundManager = static_cast<VoxSoundManager **>(&VoxSoundManager::Singleton);
    if (!VoxSoundManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d, "../../src/IO/Audio/VoxSoundManager.h");
    }
    VoxSoundManager *object = *voxSoundManager;
    if (!object->IsPlaying(text)) {
        a_vector3d.X = static_cast<float>(number);
        a_vector3d.Y = static_cast<float>(number2);
        a_vector3d.Z = static_cast<float>(number3);
        if (!*voxSoundManager) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d, "../../src/IO/Audio/VoxSoundManager.h");
        }
        (*voxSoundManager)->Play(text, *&a_vector3d, 0, 0);
    }
    return 0;
}

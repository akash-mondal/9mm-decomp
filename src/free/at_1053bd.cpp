#include "game/CLevel.h"
#include "game/PlayerComponent.h"
#include "functions.h"
#include "globals.h"

extern "C" int lua_toboolean(lua_State *, int);
extern "C" void lua_pushboolean(lua_State *, int);
extern "C" int lua_tointeger(lua_State *, int);

bool UnlimitedAmmoMode(lua_State *state)
{
    int number = lua_toboolean(state, 1);
    reinterpret_cast<bool *>(CLevel::GetLevel()->m_weaponManager)[0x239] = number != 0;
    return 0;
}

bool ShowLeftWeapon(lua_State *state)
{
    int number = lua_toboolean(state, 1);
    CLevel::GetLevel()->m_weaponManager->ShowLeftWeapon(number != 0);
    return 0;
}

bool IsPlayerSprinting(lua_State *state)
{
    PlayerComponent *object = CLevel::GetLevel()->GetPlayerComponent();
    lua_pushboolean(state, object->IsSprinting());
    return 1;
}

bool IsPlayerCrouching(lua_State *state)
{
    PlayerComponent *object = CLevel::GetLevel()->GetPlayerComponent();
    lua_pushboolean(state, object->IsCrouching());
    return 1;
}

bool StartFadeIn(lua_State *state)
{
    int number = lua_tointeger(state, 1);
    CLevel::GetLevel()->StartFade(1, number);
    return 0;
}

bool SetMCWeaponVisible(lua_State *state)
{
    bool ok = lua_toboolean(state, 1) != 0;
    CLevel *object = CLevel::GetLevel();
    object->GetPlayerComponent()->SetWeaponVisible(ok);
    int number = 3;
    if (ok) {
        number = CLevel::GetLevel()->m_weaponManager->GetWeaponAnimationGroup();
    }
    CLevel *level = CLevel::GetLevel();
    level->GetPlayer()->m_playerAnimationComponent->SetCurrentWeaponAnimationGroup(number);
    return 0;
}

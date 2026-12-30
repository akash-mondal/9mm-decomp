#include "game/FlashManager.h"
#include "Menus/HudState.h"
#include "functions.h"
#include "globals.h"
#include "game/CBulletTime.h"
#include "game/CDamage.h"
#include "game/CGameObject.h"
#include "game/CLevel.h"

extern "C" int lua_toboolean(lua_State *, int);

int EnableSniperMode(lua_State *state)
{
    int number = lua_toboolean(state, 1);
    FlashManager *object = FlashManager::GetInstance();
    static_cast<Menus::HudState *>(object->GetHud())->EnableSniperMode(number != 0);
    return 0;
}

int ForceHideCrosshair(lua_State *state)
{
    int number = lua_toboolean(state, 1);
    FlashManager *object = FlashManager::GetInstance();
    static_cast<Menus::HudState *>(object->GetHud())->ForceHideCrosshair(number != 0);
    return 0;
}

int HideObjectiveText(lua_State *state)
{
    FlashManager::GetInstance()->SetText("txt_objective", "", 0);
    FlashManager::GetInstance()->SetVisible("txt_objective", 1, 0);
    return 0;
}

extern "C" int lua_tointeger(lua_State *, int);
extern "C" const char *lua_tolstring(lua_State *, int, unsigned int *);

int ShowUIHint(lua_State *state)
{
    int number = lua_tointeger(state, 1);
    int number2 = lua_toboolean(state, 2);
    FlashManager *object = FlashManager::GetInstance();
    static_cast<Menus::HudState *>(object->GetHud())->ShowUIHint(number, number2 != 0);
    return 0;
}

int FlashSetVisible(lua_State *state)
{
    char *text = lua_tolstring(state, 1, 0);
    int number = lua_toboolean(state, 2);
    FlashManager::GetInstance()->SetVisible(text, number != 0, 0);
    return 0;
}

extern "C" int lua_gettop(lua_State *);

int GiveDamageMC(lua_State *state)
{
    CDamage damage;
    int number = lua_tointeger(state, 1);
    if (lua_gettop(state) >= 2) {
        int number2 = lua_toboolean(state, 2);
        CBulletTime **bulletTime = static_cast<CBulletTime **>(&CBulletTime::Singleton);
        if (number2) {
            if (!CBulletTime::Singleton) {
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x10, "../../src/Game/Gameplay/BulletTime.h");
            }
            CBulletTime *object = *bulletTime;
            number = static_cast<int>(static_cast<double>(object->GetTimeDelta() * number / 1000) * 1.2);
        }
    }
    damage.m_unk_0 = static_cast<float>(number);
    damage.m_unk_4 = 0;
    damage.m_unk_8 = -1;
    damage.m_unk_C = 0;
    damage.m_unk_10.X = 0.0f;
    damage.m_unk_10.Y = 0.0f;
    damage.m_unk_10.Z = 0.0f;
    damage.m_unk_1C = 0;
    damage.m_unk_20 = -1;
    damage.m_unk_24 = 1;
    damage.m_gameObject = 0;
    damage.m_unk_2C = 0;
    damage.m_unk_2D = 0;
    damage.m_unk_2E = 0;
    CGameObject *gameObject = CLevel::GetLevel()->GetPlayer();
    gameObject->ReceiveDamage(damage);
    return 0;
}

int EnableObjectivePointer(lua_State *state)
{
    Menus::HudState *object;
    bool ok = lua_toboolean(state, 1) != 0;
    int tmp0 = ok;
    Menus::HudState *hudState;
    object = static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud());
    object->GetRadar()->ShowObjective(tmp0);
    hudState = static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud());
    hudState->GetRadar()->EnableObjective(ok);
    return 0;
}

#include "game/CEffectComponent.h"
#include "game/CGameObject.h"
#include "game/CLevel.h"
#include "game/ILevelPool.h"
#include "glitch/core/quaternion.h"
#include "glitch/core/vector3d.h"

extern bool CheckIfInCinematicSkipMode();

extern "C" {
const char *lua_tolstring(lua_State *L, int idx, unsigned long *len);
int lua_tointeger(lua_State *L, int idx);
double lua_tonumber(lua_State *L, int idx);
}

int PlayEffectOnObject(lua_State *L)
{
    if (CheckIfInCinematicSkipMode()) {
        return 0;
    }

    const char *effectName = lua_tolstring(L, 1, 0);
    int objectId = lua_tointeger(L, 2);
    double offsetX = lua_tonumber(L, 3);
    double offsetY = lua_tonumber(L, 4);
    double offsetZ = lua_tonumber(L, 5);

    CGameObject *obj = CLevel::GetLevel()->FindObject(objectId);
    if (!obj) {
        return 0;
    }

    int poolIndex = CLevel::GetLevel()->GetPoolIndexForEffect(effectName);
    if (poolIndex < 0) {
        return 0;
    }

    CGameObject *effectObj = CLevel::GetLevel()->GetElementByIndex(poolIndex, true, false);
    if (!effectObj) {
        return 0;
    }

    float objectX = obj->m_unk_58.X;
    float objectY = obj->m_unk_58.Y;
    float objectZ = obj->m_unk_58.Z;
    glitch::core::vector3df pos = obj->m_unk_58;
    pos.X = static_cast<float>(offsetX) + objectX;
    pos.Y = static_cast<float>(offsetY) + objectY;
    pos.Z = static_cast<float>(offsetZ) + objectZ;
    effectObj->SetPosition(pos);

    glitch::core::quaternion rot;
    rot.X = 0.0f;
    rot.Y = 0.0f;
    rot.Z = 0.0f;
    rot.W = 1.0f;
    obj->GetQuaternionRotation(rot);
    effectObj->SetRotationQauternion(rot);

    CEffectComponent *effectComp = static_cast<CEffectComponent *>(effectObj->GetComponent(0x47));
    effectComp->SetVisible(true);
    effectComp->Restart(false);
    return 0;
}

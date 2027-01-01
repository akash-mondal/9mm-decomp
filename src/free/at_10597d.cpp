#include "game/CCameraShaker.h"
#include "game/CEffectComponent.h"
#include "game/CGameObject.h"
#include "game/CGameSettings.h"
#include "game/CLevel.h"
#include "game/CMinigameControls.h"
#include "game/CWeaponComponent.h"
#include "game/CWeaponManager.h"
#include "game/FlashManager.h"
#include "game/ILevelPool.h"
#include "game/PlayerAnimationComponent.h"
#include "game/PlayerComponent.h"
#include "game/VoxSoundManager.h"
#include "glitch/core/quaternion.h"
#include "glitch/core/vector3d.h"
#include "glitch/scene/ISceneNode.h"
#include <cstdio>
#include <string>

extern bool CheckIfInCinematicSkipMode();

extern "C" {
int lua_gettop(lua_State *L);
int lua_tointeger(lua_State *L, int idx);
double lua_tonumber(lua_State *L, int idx);
int lua_toboolean(lua_State *L, int idx);
const char *lua_tolstring(lua_State *L, int idx, unsigned long *len);
int lua_pushinteger(lua_State *L, int n);
int lua_pushstring(lua_State *L, const char *s);
int lua_yield(lua_State *L, int nresults);
}

static CGameSettings *GetGameSettings()
{
    if (CGameSettings::Singleton == 0) {
        std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 53,
                    "../../src/GameSettings.h");
    }
    return CGameSettings::Singleton;
}

static VoxSoundManager *GetSoundManager()
{
    if (VoxSoundManager::Singleton == 0) {
        std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
                    "../../src/IO/Audio/VoxSoundManager.h");
    }
    return VoxSoundManager::Singleton;
}

static CMinigameControls *GetMinigameControls()
{
    if (CMinigameControls::Singleton == 0) {
        std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 18,
                    "../../src/Game/Gameplay/MinigameControls.h");
    }
    return CMinigameControls::Singleton;
}

int StartCustomCameraShake(lua_State *L)
{
    int duration = lua_tointeger(L, 1);

    float posZ = static_cast<float>(lua_tonumber(L, 4));
    float posY = static_cast<float>(lua_tonumber(L, 3));
    float posX = static_cast<float>(lua_tonumber(L, 2));

    float posFreqZ = static_cast<float>(lua_tonumber(L, 7));
    float posFreqY = static_cast<float>(lua_tonumber(L, 6));
    float posFreqX = static_cast<float>(lua_tonumber(L, 5));

    float rotZ = static_cast<float>(lua_tonumber(L, 10));
    float rotY = static_cast<float>(lua_tonumber(L, 9));
    float rotX = static_cast<float>(lua_tonumber(L, 8));

    float rotFreqZ = static_cast<float>(lua_tonumber(L, 13));
    float rotFreqY = static_cast<float>(lua_tonumber(L, 12));
    float rotFreqX = static_cast<float>(lua_tonumber(L, 11));

    CCameraShaker::GetInstance()->StartShaking(
        duration,
        glitch::core::vector3df(posX, posY, posZ),
        glitch::core::vector3df(posFreqX, posFreqY, posFreqZ),
        glitch::core::vector3df(rotX, rotY, rotZ),
        glitch::core::vector3df(rotFreqX, rotFreqY, rotFreqZ));
    return 0;
}

int ShowHUDButton(lua_State *L)
{
    int buttonId = lua_tointeger(L, 1);
    bool visible = lua_toboolean(L, 2) != 0;
    FlashManager::GetInstance()->SetButtonVisible(buttonId, visible);

    if (buttonId == 1) {
        CLevel::GetLevel()->GetPlayerComponent()->m_unk_46C = visible;
        CLevel::GetLevel()->GetPlayerComponent()->m_controlEnabled[CONTROL_FIRE] = visible;
        CLevel::GetLevel()->GetPlayerComponent()->m_controlEnabled[CONTROL_AIM] = visible;
    } else if (buttonId == 0) {
        CLevel::GetLevel()->GetPlayerComponent()->m_controlEnabled[CONTROL_LEFT] = visible;
        CLevel::GetLevel()->GetPlayerComponent()->m_controlEnabled[CONTROL_RIGHT] = visible;
        CLevel::GetLevel()->GetPlayerComponent()->m_controlEnabled[CONTROL_FORWARD] = visible;
        CLevel::GetLevel()->GetPlayerComponent()->m_controlEnabled[CONTROL_BACKWARD] = visible;
    } else if (buttonId == 3) {
        CLevel::GetLevel()->GetPlayerComponent()->m_controlEnabled[CONTROL_PREVIOUS_WEAPON] = visible;
        CLevel::GetLevel()->GetPlayerComponent()->m_controlEnabled[CONTROL_NEXT_WEAPON] = visible;
    } else if (buttonId == 0xc) {
        CLevel::GetLevel()->GetPlayerComponent()->m_controlEnabled[CONTROL_ROLL] = visible;
    } else if (buttonId == 0xd) {
        CLevel::GetLevel()->GetPlayerComponent()->m_controlEnabled[CONTROL_CROUCH] = visible;
    } else if (buttonId == 0xf) {
        CLevel::GetLevel()->GetPlayerComponent()->m_controlEnabled[CONTROL_SPRINT] = visible;
    }
    return 0;
}

int CarryBag(lua_State *L)
{
    int objectId = lua_tointeger(L, 1);
    bool carry = (lua_gettop(L) <= 1 || lua_toboolean(L, 2) != 0);

    CGameObject *bag = CLevel::GetLevel()->FindObject(objectId);
    if (!bag) {
        return 0;
    }

    bag->SetVisible(carry);
    CLevel::GetLevel()->m_weaponManager->SetWeaponVisible(!carry);

    if (carry) {
        glitch::scene::ISceneNode *propNode =
            CLevel::GetLevel()->GetPlayer()->GetSceneNode()->getSceneNodeFromUID("Bip01_Prop1-node");
        propNode->addChild(bag->GetSceneNode());
        glitch::core::vector3df zero(0.0f, 0.0f, 0.0f);
        bag->SetPosition(zero);
        CLevel::GetLevel()->GetPlayerComponent()->ForceWalk(true);
        CLevel::GetLevel()->GetPlayer()->m_playerAnimationComponent->SetCurrentWeaponAnimationGroup(7);

        CWeaponComponent *weapon =
            static_cast<CWeaponComponent *>(CLevel::GetLevel()->m_weaponManager->GetCurrentWeaponComponent());
        if (reinterpret_cast<char *>(weapon->m_componentWeapon)[0xc] != 0) {
            glitch::scene::ISceneNode *weaponNode =
                static_cast<CWeaponComponent *>(CLevel::GetLevel()->m_weaponManager->GetCurrentWeaponComponent())->m_unk_38;
            weaponNode->setVisible(false);
        }
    } else {
        CLevel::GetLevel()->GetPlayerComponent()->ForceWalk(false);
        int group = CLevel::GetLevel()->m_weaponManager->GetWeaponAnimationGroup();
        CLevel::GetLevel()->GetPlayer()->m_playerAnimationComponent->SetCurrentWeaponAnimationGroup(group);

        CWeaponComponent *weapon =
            static_cast<CWeaponComponent *>(CLevel::GetLevel()->m_weaponManager->GetCurrentWeaponComponent());
        if (reinterpret_cast<char *>(weapon->m_componentWeapon)[0xc] != 0) {
            glitch::scene::ISceneNode *weaponNode =
                static_cast<CWeaponComponent *>(CLevel::GetLevel()->m_weaponManager->GetCurrentWeaponComponent())->m_unk_38;
            weaponNode->setVisible(true);
        }
    }
    return 0;
}

int SetVolume(lua_State *L)
{
    int type = lua_tointeger(L, 1);
    float volume = static_cast<float>(lua_tonumber(L, 2));
    int time = lua_tointeger(L, 3);

    if (volume > 1.0f)
        volume = 1.0f;
    else if (volume < 0.0f)
        volume = 0.0f;
    time = (time < 0) ? 0 : time;

    switch (type) {
    case 1:
        GetSoundManager()->SetMasterVolume(GetGameSettings()->m_unk_3C * volume, static_cast<float>(time));
        break;
    case 2:
        GetSoundManager()->SetSFXVolume(GetGameSettings()->m_unk_34 * volume, static_cast<float>(time));
        break;
    case 3:
        GetSoundManager()->SetVFXVolume(GetGameSettings()->m_unk_40 * volume, static_cast<float>(time));
        break;
    case 4:
        GetSoundManager()->SetMusicVolume(GetGameSettings()->m_unk_38 * volume, static_cast<float>(time));
        break;
    default:
        break;
    }
    return 0;
}

int PlayEffectOnObjectNode(lua_State *L)
{
    if (CheckIfInCinematicSkipMode()) {
        return 0;
    }

    const char *effectName = lua_tolstring(L, 1, 0);
    int objectId = lua_tointeger(L, 2);
    const char *nodeName = lua_tolstring(L, 3, 0);

    CGameObject *obj = CLevel::GetLevel()->FindObject(objectId);
    if (!obj) {
        return 0;
    }
    if (!obj->GetSceneNode()) {
        return 0;
    }

    glitch::scene::ISceneNode *targetNode = obj->GetSceneNode()->getSceneNodeFromName(nodeName);
    if (!targetNode) {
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

    glitch::core::vector3df zeroPos(0.0f, 0.0f, 0.0f);
    glitch::core::quaternion identRot;
    identRot.X = 0.0f;
    identRot.Y = 0.0f;
    identRot.Z = 0.0f;
    identRot.W = 1.0f;

    effectObj->GetSceneNode()->setPosition(zeroPos);
    effectObj->GetSceneNode()->setRotation(identRot);
    targetNode->addChild(effectObj->GetSceneNode());

    CEffectComponent *effectComp = static_cast<CEffectComponent *>(effectObj->GetComponent(0x47));
    effectComp->SetVisible(true);
    effectComp->Restart(false);
    return 0;
}

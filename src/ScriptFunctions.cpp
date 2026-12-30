// Gameplay/Core/Scripts/ScriptFunctions.cpp: the functions that the level scripts can call
#define SOURCE_ROOT "/Developer/Gameloft/9mm/trunk/prj/MacOsx/"
#include "game/CLuaScriptManager.h"
#undef SOURCE_ROOT
#define SOURCE_ROOT ""
#include "game/Application.h"
#include "game/C9mmSceneManager.h"
#include "game/CAIController.h"
#include "game/CAnimationComponent.h"
#include "game/CBulletTime.h"
#include "game/CCameraShaker.h"
#include "game/CCinematicComponent.h"
#include "game/CComponentCinematic.h"
#include "game/CCustomCameraSceneNode.h"
#include "game/CDamage.h"
#include "game/CDoorComponent.h"
#include "game/CEffectComponent.h"
#include "game/CEnemySpawnPointComponent.h"
#include "game/CGameCamera.h"
#include "game/CGameObject.h"
#include "game/CGameProgress.h"
#include "game/CGameSettings.h"
#include "game/CHealthComponent.h"
#include "game/CHighwayComponent.h"
#include "game/CLevel.h"
#include "game/CMinigameControls.h"
#include "game/CMotionComponent.h"
#include "game/CPlayerObjectiveComponent.h"
#include "game/CSoldierAIComponent.h"
#include "game/CSpawnPointObject.h"
#include "game/CStrings.h"
#include "game/CWayPointObject.h"
#include "game/CWeaponComponent.h"
#include "game/CWeaponManager.h"
#include "game/CZone.h"
#include "game/CZonePortal.h"
#include "game/CZonesManager.h"
#include "game/EvMakeNoise.h"
#include "game/EvSlowMotion.h"
#include "game/FlashButton.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"
#include "game/GlobalEventManager.h"
#include "game/ILevelPool.h"
#include "game/NPCAnimationComponent.h"
#include "game/PlayerAnimationComponent.h"
#include "game/PlayerComponent.h"
#include "game/QuickTapMinigame.h"
#include "game/VoxSoundManager.h"
#include "game/paramData.h"
#include "Menus/HudState.h"
#include "glitch/IDevice.h"
#include "glitch/collada/CCameraSceneNode.h"
#include "glitch/core/quaternion.h"
#include "glitch/scene/CCameraSceneNode.h"
#include "glitch/scene/CSceneManager.h"
#include "functions.h"
#include "globals.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

// from lua.h of Lua 5.1
extern "C" {
int lua_gettop(lua_State *L);
int lua_type(lua_State *L, int idx);
double lua_tonumber(lua_State *L, int idx);
int lua_tointeger(lua_State *L, int idx);
int lua_toboolean(lua_State *L, int idx);
const char *lua_tolstring(lua_State *L, int idx, size_t *len);
void lua_pushnumber(lua_State *L, double n);
void lua_pushinteger(lua_State *L, int n);
void lua_pushstring(lua_State *L, const char *s);
void lua_pushboolean(lua_State *L, int b);
void lua_pushlightuserdata(lua_State *L, void *p);
void lua_settop(lua_State *L, int idx);
int luaL_ref(lua_State *L, int t);
int lua_yield(lua_State *L, int nresults);
}
#define lua_tostring(L, i) lua_tolstring(L, (i), NULL)
#define LUA_TBOOLEAN 1
#define LUA_TNUMBER 3
#define LUA_TSTRING 4

int getRand(int, int);
static bool IsInNormalState(void *);

enum EComponentType {
    COMPONENT_PLAYER_OBJECTIVE = 8,
    COMPONENT_HIGHWAY = 10,
    COMPONENT_ANIMATION = 12,
    COMPONENT_HEALTH = 17,
    COMPONENT_MOTION = 19,
    COMPONENT_CINEMATIC = 41,
    COMPONENT_DOOR = 43,
    COMPONENT_SOLDIER_AI = 45
};

// first value that a script thread hands over when it yields: what it waits for
enum EWaitType {
    WAIT_TIME = 2,
    WAIT_CONDITION = 3,
    WAIT_EVENT = 4
};

struct ScriptEvent {
    const char *m_name;
    std::vector<paramData> m_params;
};

void RegisterScriptFunctions()
{
    CLuaScriptManager::GetInstance()->RegisterCFunction("Wait", Wait);
    CLuaScriptManager::GetInstance()->RegisterCFunction("Enable", Enable);
    CLuaScriptManager::GetInstance()->RegisterCFunction("Disable", Disable);
    CLuaScriptManager::GetInstance()->RegisterCFunction("EnableAI", EnableAI);
    CLuaScriptManager::GetInstance()->RegisterCFunction("EnableSkybox", EnableSkybox);
    CLuaScriptManager::GetInstance()->RegisterCFunction("GiveUp", GiveUp);
    CLuaScriptManager::GetInstance()->RegisterCFunction("StartCinematic", StartCinematic);
    CLuaScriptManager::GetInstance()->RegisterCFunction("EndCinematic", EndCinematic);
    CLuaScriptManager::GetInstance()->RegisterCFunction("StartCinematicObject", StartCinematicObject);
    CLuaScriptManager::GetInstance()->RegisterCFunction("EndCinematicObject", EndCinematicObject);
    CLuaScriptManager::GetInstance()->RegisterCFunction("StartFadeIn", StartFadeIn);
    CLuaScriptManager::GetInstance()->RegisterCFunction("StartFadeOut", StartFadeOut);
    CLuaScriptManager::GetInstance()->RegisterCFunction("StartFadeAlpha", StartFadeAlpha);
    CLuaScriptManager::GetInstance()->RegisterCFunction("SetInterfaceTarget", SetInterfaceTarget);
    CLuaScriptManager::GetInstance()->RegisterCFunction("TeleportPlayerToZone", TeleportPlayerToZone);
    CLuaScriptManager::GetInstance()->RegisterCFunction("PlayerMoveToSpawnpoint", PlayerMoveToSpawnpoint);
    CLuaScriptManager::GetInstance()->RegisterCFunction("PlayerLookTo", PlayerLookTo);
    CLuaScriptManager::GetInstance()->RegisterCFunction("PlayCameraAnim", PlayCameraAnim);
    CLuaScriptManager::GetInstance()->RegisterCFunction("ResetPlayerCamera", ResetPlayerCamera);
    CLuaScriptManager::GetInstance()->RegisterCFunction("CameraLookToWaypoint", CameraLookToWaypoint);
    CLuaScriptManager::GetInstance()->RegisterCFunction("CameraSwitchToPlayer", CameraSwitchToPlayer);
    CLuaScriptManager::GetInstance()->RegisterCFunction("HideObject", HideObject);
    CLuaScriptManager::GetInstance()->RegisterCFunction("ShowObject", ShowObject);
    CLuaScriptManager::GetInstance()->RegisterCFunction("ShowMessage", ShowMessage);
    CLuaScriptManager::GetInstance()->RegisterCFunction("ShowMessageEx", ShowMessageEx);
    CLuaScriptManager::GetInstance()->RegisterCFunction("SetObjective", SetObjective);
    CLuaScriptManager::GetInstance()->RegisterCFunction("HideObjectiveText", HideObjectiveText);
    CLuaScriptManager::GetInstance()->RegisterCFunction("CheckMcVisibility", CheckMcVisibility);
    CLuaScriptManager::GetInstance()->RegisterCFunction("ShowQuickHint", ShowQuickHint);
    CLuaScriptManager::GetInstance()->RegisterCFunction("ShowStatusMessage", ShowStatusMessage);
    CLuaScriptManager::GetInstance()->RegisterCFunction("HideMessages", HideMessages);
    CLuaScriptManager::GetInstance()->RegisterCFunction("PlaySoundAtPosition", PlaySoundAtPosition);
    CLuaScriptManager::GetInstance()->RegisterCFunction("PlaySoundAtObject", PlaySoundAtObject);
    CLuaScriptManager::GetInstance()->RegisterCFunction("PlaySoundAtObjectDynamic", PlaySoundAtObjectDynamic);
    CLuaScriptManager::GetInstance()->RegisterCFunction("PlaySound", PlaySound);
    CLuaScriptManager::GetInstance()->RegisterCFunction("StopSound", StopSound);
    CLuaScriptManager::GetInstance()->RegisterCFunction("GetSoundPlayCursor", GetSoundPlayCursor);
    CLuaScriptManager::GetInstance()->RegisterCFunction("SetSoundPlayCursor", SetSoundPlayCursor);
    CLuaScriptManager::GetInstance()->RegisterCFunction("SetMusicState", SetMusicState);
    CLuaScriptManager::GetInstance()->RegisterCFunction("StartEffect", StartEffect);
    CLuaScriptManager::GetInstance()->RegisterCFunction("PlayEffectOnObject", PlayEffectOnObject);
    CLuaScriptManager::GetInstance()->RegisterCFunction("PlayEffectOnObjectNode", PlayEffectOnObjectNode);
    CLuaScriptManager::GetInstance()->RegisterCFunction("GiveDamage", GiveDamage);
    CLuaScriptManager::GetInstance()->RegisterCFunction("GiveDamageMC", GiveDamageMC);
    CLuaScriptManager::GetInstance()->RegisterCFunction("SetZNear", SetZNear);
    CLuaScriptManager::GetInstance()->RegisterCFunction("SetZFar", SetZFar);
    CLuaScriptManager::GetInstance()->RegisterCFunction("WaitForEvent", WaitForEvent);
    CLuaScriptManager::GetInstance()->RegisterCFunction("WaitForObjectEvent", WaitForObjectEvent);
    CLuaScriptManager::GetInstance()->RegisterCFunction("WaitForAnimationEvent", WaitForAnimationEvent);
    CLuaScriptManager::GetInstance()->RegisterCFunction("WaitForAnimationEnd", WaitForAnimationEnd);
    CLuaScriptManager::GetInstance()->RegisterCFunction("EnablePortal", EnablePortal);
    CLuaScriptManager::GetInstance()->RegisterCFunction("DisablePortal", DisablePortal);
    CLuaScriptManager::GetInstance()->RegisterCFunction("AddOcclusion", AddOcclusion);
    CLuaScriptManager::GetInstance()->RegisterCFunction("RemoveOcclusion", RemoveOcclusion);
    CLuaScriptManager::GetInstance()->RegisterCFunction("EndLevel", EndLevel);
    CLuaScriptManager::GetInstance()->RegisterCFunction("IsDead", IsDead);
    CLuaScriptManager::GetInstance()->RegisterCFunction("IsGyroOn", IsGyroOn);
    CLuaScriptManager::GetInstance()->RegisterCFunction("GetNoEnemies", GetNoEnemies);
    CLuaScriptManager::GetInstance()->RegisterCFunction("SendEvent", SendEvent);
    CLuaScriptManager::GetInstance()->RegisterCFunction("SetFogColor", SetFogColor);
    CLuaScriptManager::GetInstance()->RegisterCFunction("SetFogDistance", SetFogDistance);
    CLuaScriptManager::GetInstance()->RegisterCFunction("ResetFog", ResetFog);
    CLuaScriptManager::GetInstance()->RegisterCFunction("PlayAnimation", PlayAnimation);
    CLuaScriptManager::GetInstance()->RegisterCFunction("PlayAnimationWait", PlayAnimationWait);
    CLuaScriptManager::GetInstance()->RegisterCFunction("SetAnimationSpeed", SetAnimationSpeed);
    CLuaScriptManager::GetInstance()->RegisterCFunction("PlayMCBlockingAnimation", PlayMCBlockingAnimation);
    CLuaScriptManager::GetInstance()->RegisterCFunction("PlayMCAnimation", PlayMCAnimation);
    CLuaScriptManager::GetInstance()->RegisterCFunction("ForceMCToAim", ForceMCToAim);
    CLuaScriptManager::GetInstance()->RegisterCFunction("ForceMCToWalk", ForceMCToWalk);
    CLuaScriptManager::GetInstance()->RegisterCFunction("SetSlowMotion", SetSlowMotion);
    CLuaScriptManager::GetInstance()->RegisterCFunction("ShowShadow", ShowShadow);
    CLuaScriptManager::GetInstance()->RegisterCFunction("TypeWriterAddText", TypeWriterAddText);
    CLuaScriptManager::GetInstance()->RegisterCFunction("TextQueueAddText", TextQueueAddText);
    CLuaScriptManager::GetInstance()->RegisterCFunction("StartInNewThread", StartInNewThread);
    CLuaScriptManager::GetInstance()->RegisterCFunction("ObjectRotateYaw", ObjectRotateYaw);
    CLuaScriptManager::GetInstance()->RegisterCFunction("ObjectRotatePitch", ObjectRotatePitch);
    CLuaScriptManager::GetInstance()->RegisterCFunction("ObjectRotateRoll", ObjectRotateRoll);
    CLuaScriptManager::GetInstance()->RegisterCFunction("RotateYawObjectToObject", RotateYawObjectToObject);
    CLuaScriptManager::GetInstance()->RegisterCFunction("RotatePitchObjectToObject", RotatePitchObjectToObject);
    CLuaScriptManager::GetInstance()->RegisterCFunction("RotateRollObjectToObject", RotateRollObjectToObject);
    CLuaScriptManager::GetInstance()->RegisterCFunction("RotateObjectYawByAngle", RotateObjectYawByAngle);
    CLuaScriptManager::GetInstance()->RegisterCFunction("RotateObjectPitchByAngle", RotateObjectPitchByAngle);
    CLuaScriptManager::GetInstance()->RegisterCFunction("RotateObjectRollByAngle", RotateObjectRollByAngle);
    CLuaScriptManager::GetInstance()->RegisterCFunction("SetFirstWaypoint", SetFirstWaypoint);
    CLuaScriptManager::GetInstance()->RegisterCFunction("PauseObjectMotion", PauseObjectMotion);
    CLuaScriptManager::GetInstance()->RegisterCFunction("UnpauseObjectMotion", UnpauseObjectMotion);
    CLuaScriptManager::GetInstance()->RegisterCFunction("PauseObjectRotation", PauseObjectRotation);
    CLuaScriptManager::GetInstance()->RegisterCFunction("UnpauseObjectRotation", UnpauseObjectRotation);
    CLuaScriptManager::GetInstance()->RegisterCFunction("WaitObjectRotation", WaitObjectRotation);
    CLuaScriptManager::GetInstance()->RegisterCFunction("WaitObjectMotion", WaitObjectMotion);
    CLuaScriptManager::GetInstance()->RegisterCFunction("WaitForButtonPress", WaitForButtonPress);
    CLuaScriptManager::GetInstance()->RegisterCFunction("WaitForLookAround", WaitForLookAround);
    CLuaScriptManager::GetInstance()->RegisterCFunction("WaitObjectToDie", WaitObjectToDie);
    CLuaScriptManager::GetInstance()->RegisterCFunction("WaitForMCNormalState", WaitForMCNormalState);
    CLuaScriptManager::GetInstance()->RegisterCFunction("IsPlayerSprinting", IsPlayerSprinting);
    CLuaScriptManager::GetInstance()->RegisterCFunction("IsPlayerCrouching", IsPlayerCrouching);
    CLuaScriptManager::GetInstance()->RegisterCFunction("MCForwardJump", MCForwardJump);
    CLuaScriptManager::GetInstance()->RegisterCFunction("SetMCCrouching", SetMCCrouching);
    CLuaScriptManager::GetInstance()->RegisterCFunction("SetMCAutoRun", SetMCAutoRun);
    CLuaScriptManager::GetInstance()->RegisterCFunction("SetMCAutoSprint", SetMCAutoSprint);
    CLuaScriptManager::GetInstance()->RegisterCFunction("PlayerSetPosition", PlayerSetPosition);
    CLuaScriptManager::GetInstance()->RegisterCFunction("SetSpecialJumpState", SetSpecialJumpState);
    CLuaScriptManager::GetInstance()->RegisterCFunction("EnableMinigame", EnableMinigame);
    CLuaScriptManager::GetInstance()->RegisterCFunction("RunMinigame", RunMinigame);
    CLuaScriptManager::GetInstance()->RegisterCFunction("IsMinigameSuccess", IsMinigameSuccess);
    CLuaScriptManager::GetInstance()->RegisterCFunction("IsMinigameTimeout", IsMinigameTimeout);
    CLuaScriptManager::GetInstance()->RegisterCFunction("RunQuickTapMinigame", RunQuickTapMinigame);
    CLuaScriptManager::GetInstance()->RegisterCFunction("IsQuickTapMinigameSuccess", IsQuickTapMinigameSuccess);
    CLuaScriptManager::GetInstance()->RegisterCFunction("KillAllEnabledEnemies", KillAllEnabledEnemies);
    CLuaScriptManager::GetInstance()->RegisterCFunction("StartInterrogation", StartInterrogation);
    CLuaScriptManager::GetInstance()->RegisterCFunction("StopInterrogation", StopInterrogation);
    CLuaScriptManager::GetInstance()->RegisterCFunction("SetInterrogationProgress", SetInterrogationProgress);
    CLuaScriptManager::GetInstance()->RegisterCFunction("GetUsefulWordsCount", GetUsefulWordsCount);
    CLuaScriptManager::GetInstance()->RegisterCFunction("StartCrane", StartCrane);
    CLuaScriptManager::GetInstance()->RegisterCFunction("MinigameButton", MinigameButton);
    CLuaScriptManager::GetInstance()->RegisterCFunction("MakeNoise", MakeNoise);
    CLuaScriptManager::GetInstance()->RegisterCFunction("RotateHeadTo", RotateHeadTo);
    CLuaScriptManager::GetInstance()->RegisterCFunction("DoorOpen", DoorOpen);
    CLuaScriptManager::GetInstance()->RegisterCFunction("DoorLock", DoorLock);
    CLuaScriptManager::GetInstance()->RegisterCFunction("DoorEnable", DoorEnable);
    CLuaScriptManager::GetInstance()->RegisterCFunction("DoorAutoClose", DoorAutoClose);
    CLuaScriptManager::GetInstance()->RegisterCFunction("DoorIsOpened", DoorIsOpened);
    CLuaScriptManager::GetInstance()->RegisterCFunction("DoorIsLocked", DoorIsLocked);
    CLuaScriptManager::GetInstance()->RegisterCFunction("DoorIsEnabled", DoorIsEnabled);
    CLuaScriptManager::GetInstance()->RegisterCFunction("DoorIsAutoClosed", DoorIsAutoClosed);
    CLuaScriptManager::GetInstance()->RegisterCFunction("ShowHUDButton", ShowHUDButton);
    CLuaScriptManager::GetInstance()->RegisterCFunction("ShowUIHint", ShowUIHint);
    CLuaScriptManager::GetInstance()->RegisterCFunction("FlashSetVisible", FlashSetVisible);
    CLuaScriptManager::GetInstance()->RegisterCFunction("FlashGotoFrame", FlashGotoFrame);
    CLuaScriptManager::GetInstance()->RegisterCFunction("StartHandheldCameraShake", StartHandheldCameraShake);
    CLuaScriptManager::GetInstance()->RegisterCFunction("StartIntenseCameraShake", StartIntenseCameraShake);
    CLuaScriptManager::GetInstance()->RegisterCFunction("StartCameraShake", StartCameraShake);
    CLuaScriptManager::GetInstance()->RegisterCFunction("StartCustomCameraShake", StartCustomCameraShake);
    CLuaScriptManager::GetInstance()->RegisterCFunction("EnableObjectivePointer", EnableObjectivePointer);
    CLuaScriptManager::GetInstance()->RegisterCFunction("StartPostEffect", StartPostEffect);
    CLuaScriptManager::GetInstance()->RegisterCFunction("StopPostEffect", StopPostEffect);
    CLuaScriptManager::GetInstance()->RegisterCFunction("GetCurrentPostEffect", GetCurrentPostEffect);
    CLuaScriptManager::GetInstance()->RegisterCFunction("SetDesaturationValue", SetDesaturationValue);
    CLuaScriptManager::GetInstance()->RegisterCFunction("SwitchToBeretta", SwitchToBeretta);
    CLuaScriptManager::GetInstance()->RegisterCFunction("SwitchToWeapon", SwitchToWeapon);
    CLuaScriptManager::GetInstance()->RegisterCFunction("AttachObject", AttachObject);
    CLuaScriptManager::GetInstance()->RegisterCFunction("DettachObject", DettachObject);
    CLuaScriptManager::GetInstance()->RegisterCFunction("DebugVersion", DebugVersion);
    CLuaScriptManager::GetInstance()->RegisterCFunction("Checkpoint", Checkpoint);
    CLuaScriptManager::GetInstance()->RegisterCFunction("LoadZoneGroup", LoadZoneGroup);
    CLuaScriptManager::GetInstance()->RegisterCFunction("SnapToCollision", SnapToCollision);
    CLuaScriptManager::GetInstance()->RegisterCFunction("EnableImmortability", EnableImmortability);
    CLuaScriptManager::GetInstance()->RegisterCFunction("CarryBag", CarryBag);
    CLuaScriptManager::GetInstance()->RegisterCFunction("SetNoWeaponMode", SetNoWeaponMode);
    CLuaScriptManager::GetInstance()->RegisterCFunction("SetMinBulletTimeScale", SetMinBulletTimeScale);
    CLuaScriptManager::GetInstance()->RegisterCFunction("GetMinBulletTimeScale", GetMinBulletTimeScale);
    CLuaScriptManager::GetInstance()->RegisterCFunction("SetShootTarget", SetShootTarget);
    CLuaScriptManager::GetInstance()->RegisterCFunction("NPCShoot", NPCShoot);
    CLuaScriptManager::GetInstance()->RegisterCFunction("ShowNPCWeapon", ShowNPCWeapon);
    CLuaScriptManager::GetInstance()->RegisterCFunction("DistanceToPlayer", DistanceToPlayer);
    CLuaScriptManager::GetInstance()->RegisterCFunction("SetNPCMoveSpeed", SetNPCMoveSpeed);
    CLuaScriptManager::GetInstance()->RegisterCFunction("SetImmortal", SetImmortal);
    CLuaScriptManager::GetInstance()->RegisterCFunction("SetTargetObjective", SetTargetObjective);
    CLuaScriptManager::GetInstance()->RegisterCFunction("ForceNoAim", ForceNoAim);
    CLuaScriptManager::GetInstance()->RegisterCFunction("SetMCHeadRotationTarget", SetMCHeadRotationTarget);
    CLuaScriptManager::GetInstance()->RegisterCFunction("SetMCWeaponVisible", SetMCWeaponVisible);
    CLuaScriptManager::GetInstance()->RegisterCFunction("SetMaxSpawnedEnemies", SetMaxSpawnedEnemies);
    CLuaScriptManager::GetInstance()->RegisterCFunction("TeleportObjectToWaypoint", TeleportObjectToWaypoint);
    CLuaScriptManager::GetInstance()->RegisterCFunction("ResetStateAutomat", ResetStateAutomat);
    CLuaScriptManager::GetInstance()->RegisterCFunction("AllSpawnedEnemiesAreDead", AllSpawnedEnemiesAreDead);
    CLuaScriptManager::GetInstance()->RegisterCFunction("AllEnemiesWereSpawned", AllEnemiesWereSpawned);
    CLuaScriptManager::GetInstance()->RegisterCFunction("SetRimlightIntensity", (SetRimlightIntensity));
    CLuaScriptManager::GetInstance()->RegisterCFunction("SetRimlightTexture", (SetRimlightTexture));
    CLuaScriptManager::GetInstance()->RegisterCFunction("SetAlertLevel", SetAlertLevel);
    CLuaScriptManager::GetInstance()->RegisterCFunction("ForceWalkAnim", ForceWalkAnim);
    CLuaScriptManager::GetInstance()->RegisterCFunction("SetDrawDistance", SetDrawDistance);
    CLuaScriptManager::GetInstance()->RegisterCFunction("WaitDogFight", WaitDogFight);
    CLuaScriptManager::GetInstance()->RegisterCFunction("WaitForHighwaySign", WaitForHighwaySign);
    CLuaScriptManager::GetInstance()->RegisterCFunction("GetNextHighwaySign", GetNextHighwaySign);
    CLuaScriptManager::GetInstance()->RegisterCFunction("StartRollingBarrel", StartRollingBarrel);
    CLuaScriptManager::GetInstance()->RegisterCFunction("ChangeDefaultFov", ChangeDefaultFov);
    CLuaScriptManager::GetInstance()->RegisterCFunction("RestoreDefaultFov", RestoreDefaultFov);
    CLuaScriptManager::GetInstance()->RegisterCFunction("GetHealth", GetHealth);
    CLuaScriptManager::GetInstance()->RegisterCFunction("GetHealth01", GetHealth01);
    CLuaScriptManager::GetInstance()->RegisterCFunction("GetPlayerHealth", GetPlayerHealth);
    CLuaScriptManager::GetInstance()->RegisterCFunction("EnemyShotsWereFired", EnemyShotsWereFired);
    CLuaScriptManager::GetInstance()->RegisterCFunction("ActionStateIsOn", ActionStateIsOn);
    CLuaScriptManager::GetInstance()->RegisterCFunction("SetMusicVolume", SetMusicVolume);
    CLuaScriptManager::GetInstance()->RegisterCFunction("DespawnEnemies", DespawnEnemies);
    CLuaScriptManager::GetInstance()->RegisterCFunction("CleanupEnemiesInZones", CleanupEnemiesInZones);
    CLuaScriptManager::GetInstance()->RegisterCFunction("StartFootsteps", StartFootsteps);
    CLuaScriptManager::GetInstance()->RegisterCFunction("HideFingerSlideTrace", HideFingerSlideTrace);
    CLuaScriptManager::GetInstance()->RegisterCFunction("PlaySoundIfNotPlaying", PlaySoundIfNotPlaying);
    CLuaScriptManager::GetInstance()->RegisterCFunction("UnlimitedAmmoMode", UnlimitedAmmoMode);
    CLuaScriptManager::GetInstance()->RegisterCFunction("MinigameBadCopStart", MinigameBadCopStart);
    CLuaScriptManager::GetInstance()->RegisterCFunction("MinigameBadCopEnd", MinigameBadCopEnd);
    CLuaScriptManager::GetInstance()->RegisterCFunction("EnableSniperMode", EnableSniperMode);
    CLuaScriptManager::GetInstance()->RegisterCFunction("UnlockAchievement", UnlockAchievement);
    CLuaScriptManager::GetInstance()->RegisterCFunction("SetTergetableForPlayer", SetTergetableForPlayer);
    CLuaScriptManager::GetInstance()->RegisterCFunction("EnableDeathCam", EnableDeathCam);
    CLuaScriptManager::GetInstance()->RegisterCFunction("ShowLeftWeapon", ShowLeftWeapon);
    CLuaScriptManager::GetInstance()->RegisterCFunction("EnableAltNavMesh", EnableAltNavMesh);
    CLuaScriptManager::GetInstance()->RegisterCFunction("SetVolume", SetVolume);
    CLuaScriptManager::GetInstance()->RegisterCFunction("SetActionMusicState", SetActionMusicState);
    CLuaScriptManager::GetInstance()->RegisterCFunction("StopAllSounds", StopAllSounds);
    CLuaScriptManager::GetInstance()->RegisterCFunction("EnablePlayerRotate", EnablePlayerRotate);
    CLuaScriptManager::GetInstance()->RegisterCFunction("ForceHideCrosshair", ForceHideCrosshair);
}

int Wait(lua_State *L)
{
    if (CheckIfInCinematicSkipMode())
        return 0;

    int time = lua_tointeger(L, 1);
    lua_pushinteger(L, WAIT_TIME);
    lua_pushinteger(L, time);
    return lua_yield(L, 2);
}

int WaitObjectRotation(lua_State *L)
{
    if (CheckIfInCinematicSkipMode())
        return 0;

    CGameObject *object = CLevel::GetLevel()->FindObject(lua_tointeger(L, 1));
    if (object) {
        IComponent *motion = object->GetComponent(COMPONENT_MOTION);
        if (motion) {
            lua_pushinteger(L, WAIT_CONDITION);
            lua_pushlightuserdata(L, motion);
            lua_pushlightuserdata(L, (void *)CMotionComponent::IsRotationFinished);
            return lua_yield(L, 3);
        }
    }
    return 0;
}

int WaitObjectToDie(lua_State *L)
{
    if (CheckIfInCinematicSkipMode())
        return 0;

    CGameObject *object = CLevel::GetLevel()->FindObject(lua_tointeger(L, 1));
    if (object) {
        IComponent *health = object->GetComponent(COMPONENT_HEALTH);
        if (health) {
            lua_pushinteger(L, WAIT_CONDITION);
            lua_pushlightuserdata(L, health);
            lua_pushlightuserdata(L, (void *)CHealthComponent::IsObjectDead);
            return lua_yield(L, 3);
        }
    }
    return 0;
}

int WaitObjectMotion(lua_State *L)
{
    if (CheckIfInCinematicSkipMode())
        return 0;

    CGameObject *object = CLevel::GetLevel()->FindObject(lua_tointeger(L, 1));
    if (object) {
        IComponent *motion = object->GetComponent(COMPONENT_MOTION);
        if (motion) {
            lua_pushinteger(L, WAIT_CONDITION);
            lua_pushlightuserdata(L, motion);
            lua_pushlightuserdata(L, (void *)CMotionComponent::IsMotionFinished);
            return lua_yield(L, 3);
        }
    }
    return 0;
}

int WaitForButtonPress(lua_State *L)
{
    if (CheckIfInCinematicSkipMode())
        return 0;

    int buttonId = lua_tointeger(L, 1);
    if (!CLevel::s_bHideInterface) {
        void *button = FlashManager::GetInstance()->GetEvManager()->GetObject(buttonId);
        if (button) {
            lua_pushinteger(L, WAIT_CONDITION);
            lua_pushlightuserdata(L, button);
            lua_pushlightuserdata(L, (void *)FlashButton::IsButtonPressed);
            return lua_yield(L, 3);
        }
    }
    return 0;
}

int WaitForLookAround(lua_State *L)
{
    if (CheckIfInCinematicSkipMode())
        return 0;

    int angle = 70;
    if (lua_gettop(L) > 0)
        angle = lua_tointeger(L, 1);

    PlayerComponent *player = CLevel::GetLevel()->GetPlayerComponent();
    if (player) {
        player->m_unk_150 = angle;
        player->m_unk_15C = 1;
    }
    lua_pushinteger(L, WAIT_CONDITION);
    lua_pushlightuserdata(L, player);
    lua_pushlightuserdata(L, (void *)CPlayerControl::CheckForLookAround);
    return lua_yield(L, 3);
}

int WaitForMCNormalState(lua_State *L)
{
    if (CheckIfInCinematicSkipMode())
        return 0;

    lua_pushinteger(L, WAIT_CONDITION);
    lua_pushlightuserdata(L, NULL);
    lua_pushlightuserdata(L, (void *)IsInNormalState);
    return lua_yield(L, 3);
}

int StartCinematic(lua_State *L)
{
    if (CheckIfInCinematicSkipMode())
        return 0;

    bool hideInterface = lua_gettop(L) <= 0 || lua_toboolean(L, 1);
    CLevel::GetLevel()->StartCinematic(glitch::core::vector3df(0.0f, 0.0f, 0.0f), -1.0f, hideInterface);
    return 0;
}

int StartCinematicObject(lua_State *L)
{
    if (CheckIfInCinematicSkipMode())
        return 0;

    int objectId = lua_tointeger(L, 1);
    bool wait = lua_gettop(L) <= 1 || lua_toboolean(L, 2);

    CGameObject *object = CLevel::GetLevel()->FindObject(objectId);
    if (!object)
        return 0;

    CCinematicComponent *pCinematic = static_cast<CCinematicComponent *>(object->GetComponent(COMPONENT_CINEMATIC));
    if (!pCinematic) {
        printf("assert %s failed(%d) %s\n", "pCinematic", 387, "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Scripts/ScriptFunctions.cpp");
        return 0;
    }
    pCinematic->Enable(true, true);
    if (wait) {
        int duration = pCinematic->m_componentCinematic->m_unk_4;
        lua_pushinteger(L, WAIT_TIME);
        lua_pushinteger(L, duration);
        return lua_yield(L, 2);
    }
    return 0;
}

int PlayCameraAnim(lua_State *L)
{
    if (CheckIfInCinematicSkipMode())
        return 0;

    int objectId = lua_tointeger(L, 1);
    const char *animation = lua_tostring(L, 2);
    bool loop = lua_gettop(L) > 2 && lua_toboolean(L, 3);
    bool wait = lua_gettop(L) > 3 ? lua_toboolean(L, 4) != 0 : !loop;
    bool initCamera = lua_gettop(L) <= 4 || lua_toboolean(L, 5);
    int zoneId = 0;
    if (lua_gettop(L) > 5)
        zoneId = lua_tointeger(L, 6);
    const char *cameraName = NULL;
    if (lua_gettop(L) > 6)
        cameraName = lua_tostring(L, 7);

    CGameObject *object = CLevel::GetLevel()->FindObject(objectId);
    if (object) {
        if (CLevel::GetLevel()->m_unk_70)
            CGameCamera::s_animObject = object;
        else
            CGameCamera::s_animObject = NULL;

        CCinematicComponent *cinematic = static_cast<CCinematicComponent *>(object->GetComponent(COMPONENT_CINEMATIC));
        if (cinematic)
            cinematic->Enable(true, false);

        std::string cameraNode;
        const char *nodeName = NULL;
        if (cameraName) {
            cameraNode = cameraName;
            cameraNode += "-camera";
            nodeName = cameraNode.c_str();
        }

        CCustomCameraSceneNode *camera = (CCustomCameraSceneNode *)GetColladaCameraFromVisualScene(object->GetSceneNode(), nodeName);
        if (camera) {
            if (initCamera)
                CLevel::GetLevel()->GetPlayerComponent()->m_gameCamera->InitCamera(camera);
            camera->m_unk_380 = false;
            g_sceneManager->switchToCinematicCamera(camera);
        }

        CAnimationComponent *animated = static_cast<CAnimationComponent *>(object->GetComponent(COMPONENT_ANIMATION));
        if (animated) {
            animated->PlayAnimation(animation, 0);
            animated->SetLoop(loop);

            if (zoneId > 0) {
                CZone *zone = CZonesManager::GetInstance()->FindZone(zoneId);
                if (zone)
                    CZonesManager::GetInstance()->TeleportInZone(zone);
            } else {
                CZone *zone = object->m_unk_CC;
                if (zone->m_unk_F8.empty()) {
                    CZonesManager::GetInstance()->TeleportInZone(zone);
                } else {
                    animated->Update(0);
                    object->GetSceneNode()->updateAbsolutePosition(true);
                    glitch::core::vector3df position = camera->getAbsolutePosition();
                    for (int i = 0; i < zone->m_unk_F8.size(); ++i) {
                        CZone *other = CZonesManager::GetInstance()->FindZone(zone->m_unk_F8[i]);
                        if (other->m_unk_B0.isPointInside(position))
                            CZonesManager::GetInstance()->TeleportInZone(other);
                    }
                }
            }

            if (wait) {
                int duration = animated->m_unk_24;
                lua_pushinteger(L, WAIT_TIME);
                lua_pushinteger(L, duration);
                return lua_yield(L, 2);
            }
        }
    }
    return 0;
}

int PlayAnimationWait(lua_State *L)
{
    int objectId = lua_tointeger(L, 1);
    size_t length;
    const char *animation = lua_tolstring(L, 2, &length);
    int blendTime = 0;
    if (lua_gettop(L) > 2)
        blendTime = lua_tointeger(L, 3);

    CGameObject *object = CLevel::GetLevel()->FindObject(objectId);
    if (!object)
        return 0;

    object->PlayAnimation(animation, false, false, blendTime);
    if (CheckIfInCinematicSkipMode())
        return 0;

    int duration = object->GetCurrentAnimationLength();
    lua_pushinteger(L, WAIT_TIME);
    lua_pushinteger(L, duration);
    return lua_yield(L, 2);
}

int PlayMCBlockingAnimation(lua_State *L)
{
    if (CheckIfInCinematicSkipMode())
        return 0;

    size_t length;
    const char *animation = lua_tolstring(L, 1, &length);
    bool wait = lua_gettop(L) > 1 && lua_toboolean(L, 2);
    bool hideWeapon = lua_gettop(L) > 2 && lua_toboolean(L, 3);

    CLevel::GetLevel()->GetPlayerComponent()->SetCommonAnim(animation, hideWeapon);
    CLevel::GetLevel()->GetPlayerComponent()->SetState(7);
    if (!wait)
        return 0;

    int duration = CLevel::GetLevel()->GetPlayerComponent()->m_playerAnimationComponent->GetCommonAnimDuration();
    lua_pushinteger(L, WAIT_TIME);
    lua_pushinteger(L, duration);
    return lua_yield(L, 2);
}

int PlayMCAnimation(lua_State *L)
{
    if (CheckIfInCinematicSkipMode())
        return 0;

    size_t length;
    const char *animation = lua_tolstring(L, 1, &length);
    bool loop = lua_gettop(L) > 1 && lua_toboolean(L, 2);

    CLevel::GetLevel()->GetPlayerComponent()->m_playerAnimationComponent->SetCommonAnimMotionParam(3);
    CLevel::GetLevel()->GetPlayerComponent()->m_playerAnimationComponent->StateAnimStop(0);
    CLevel::GetLevel()->GetPlayerComponent()->m_playerAnimationComponent->CommonAnimStart(animation, loop, 1.0f, 300);
    return 0;
}

int ShowMessage(lua_State *L)
{
    if (CheckIfInCinematicSkipMode())
        return 0;

    const char *text = lua_tostring(L, 1);
    int time = lua_tointeger(L, 2);
    int objectId = 0;
    if (lua_gettop(L) > 2)
        objectId = lua_tointeger(L, 3);
    bool important = lua_gettop(L) > 3 && lua_toboolean(L, 4);

    glitch::core::vector3df position(0.0f, 0.0f, 0.0f);
    CGameObject *object = CLevel::GetLevel()->FindObject(objectId);
    if (object)
        position = object->m_unk_58;
    CLevel::GetLevel()->ShowMessage(text, time, position, important);
    return 0;
}

int ShowMessageEx(lua_State *L)
{
    if (CheckIfInCinematicSkipMode())
        return 0;

    const char *text = lua_tostring(L, 1);
    int time = lua_tointeger(L, 2);
    bool important = lua_gettop(L) > 2 && lua_toboolean(L, 3);
    bool animated = lua_gettop(L) <= 3 || lua_toboolean(L, 4);
    CLevel::GetLevel()->ShowMessageEx(text, time, important, animated);
    return 0;
}

int ShowQuickHint(lua_State *L)
{
    if (CheckIfInCinematicSkipMode())
        return 0;

    glitch::core::stringc text = lua_tostring(L, 1);
    static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->ShowQuickHint(text.c_str());
    return 0;
}

int ShowStatusMessage(lua_State *state)
{
    if (CheckIfInCinematicSkipMode()) {
        return 0;
    }
    const char *text = lua_tolstring(state, 1, 0);
    if (text) {
        CLevel::GetLevel()->ShowStatusMessage(text);
    } else {
        printf("assert %s failed(%d) %s\n", "false", 0x567, "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Scripts/ScriptFunctions.cpp");
    }
    return 0;
}

int PlaySoundAtPosition(lua_State *L)
{
    if (CheckIfInCinematicSkipMode())
        return 0;

    const char *sound = lua_tostring(L, 1);
    float x = lua_tonumber(L, 2);
    float y = lua_tonumber(L, 3);
    float z = lua_tonumber(L, 4);
    glitch::core::vector3df position(x, y, z);
    VoxSoundManager::GetInstance()->Play(sound, position, 0, false);
    return 0;
}

int PlaySoundAtObject(lua_State *state)
{
    if (CheckIfInCinematicSkipMode()) {
        return 0;
    }
    int number = lua_tointeger(state, 1);
    const char *text = lua_tolstring(state, 2, 0);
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

int PlaySoundAtObjectDynamic(lua_State *state)
{
    if (!CheckIfInCinematicSkipMode()) {
        int number = lua_tointeger(state, 1);
        lua_tolstring(state, 2, 0);
        lua_tolstring(state, 3, 0);
        CLevel::GetLevel()->FindObject(number);
    }
    return 0;
}

int PlaySound(lua_State *state)
{
    glitch::core::vector3d<float> a_vector3d;
    if (CheckIfInCinematicSkipMode()) {
        return 0;
    }
    const char *text = lua_tolstring(state, 1, 0);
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

int StartEffect(lua_State *state)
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

int WaitForEvent(lua_State *L)
{
    if (CheckIfInCinematicSkipMode())
        return 0;

    size_t length;
    const char *event = lua_tolstring(L, 1, &length);
    if (strcmp(event, "AllEnemiesDead") == 0 && CAIController::GetInstance()->m_unk_4.size() == 0)
        return 0;

    lua_pushinteger(L, WAIT_EVENT);
    lua_pushstring(L, event);
    return lua_yield(L, 2);
}

int WaitForObjectEvent(lua_State *L)
{
    if (CheckIfInCinematicSkipMode())
        return 0;

    int objectId = lua_tointeger(L, 1);
    size_t length;
    const char *event = lua_tolstring(L, 2, &length);
    lua_pushinteger(L, WAIT_EVENT);
    lua_pushstring(L, event);
    lua_pushinteger(L, objectId);
    return lua_yield(L, 3);
}

int WaitForAnimationEvent(lua_State *L)
{
    if (CheckIfInCinematicSkipMode())
        return 0;

    int objectId = lua_tointeger(L, 1);
    size_t length;
    const char *event = lua_tolstring(L, 2, &length);
    lua_pushinteger(L, WAIT_EVENT);
    lua_pushstring(L, event);
    lua_pushinteger(L, objectId);
    return lua_yield(L, 3);
}

int WaitForAnimationEnd(lua_State *L)
{
    if (CheckIfInCinematicSkipMode())
        return 0;

    CGameObject *object = CLevel::GetLevel()->FindObject(lua_tointeger(L, 1));
    if (object && object->m_animationComponent) {
        lua_pushinteger(L, WAIT_CONDITION);
        lua_pushlightuserdata(L, object->m_animationComponent);
        lua_pushlightuserdata(L, (void *)CAnimationComponent::IsCurrentAnimationFinished);
        return lua_yield(L, 3);
    }
    return 0;
}

int TypeWriterAddText(lua_State *L)
{
    if (CheckIfInCinematicSkipMode())
        return 0;

    const char *name = lua_tostring(L, 1);
    if (Application::GetInstance()->m_unk_44->GetStringIdFromName(name) == -1)
        FLASH_DBG(12, "Can`t find \"%s\"", name);
    return 0;
}

bool CheckIfInCinematicSkipMode()
{
    CLuaScriptManager **luaScriptManager = static_cast<CLuaScriptManager **>(&CLuaScriptManager::Singleton);
    if (!CLuaScriptManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xa3, "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Scripts/LuaScript.h");
    }
    CLuaScriptManager *object = *luaScriptManager;
    return object->ShouldSkipCinematic(0);
}

int StartInNewThread(lua_State *state)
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

int RunMinigame(lua_State *L)
{
    const char *type = lua_tostring(L, 1);
    const char *name = lua_tostring(L, 2);
    int time = -1;
    if (lua_gettop(L) > 2)
        time = lua_tointeger(L, 3);
    const char *text1 = "";
    if (lua_gettop(L) > 3)
        text1 = lua_tostring(L, 4);
    int value1 = -1;
    if (lua_gettop(L) > 4)
        value1 = lua_tointeger(L, 5);
    const char *text2 = "";
    if (lua_gettop(L) > 5)
        text2 = lua_tostring(L, 6);
    int value2 = -1;
    if (lua_gettop(L) > 6)
        value2 = lua_tointeger(L, 7);
    const char *text3 = "";
    if (lua_gettop(L) > 7)
        text3 = lua_tostring(L, 8);

    CMinigameControls::GetInstance()->start(type, name, time, text1, value1, text2, value2, text3);
    lua_pushinteger(L, WAIT_EVENT);
    lua_pushstring(L, "MinigameEnd");
    return lua_yield(L, 2);
}

int SetMusicState(lua_State *state)
{
    const char *text = lua_tolstring(state, 1, 0);
    const char *text2 = lua_tolstring(state, 2, 0);
    VoxSoundManager **voxSoundManager = static_cast<VoxSoundManager **>(&VoxSoundManager::Singleton);
    if (!VoxSoundManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d, "../../src/IO/Audio/VoxSoundManager.h");
    }
    (*voxSoundManager)->SetInteractiveMusicState(text, text2);
    return 0;
}

int SetMusicVolume(lua_State *L)
{
    const char *sound = lua_tostring(L, 1);
    float volume = lua_tonumber(L, 2);
    VoxSoundManager::GetInstance()->SetVolumeByHandleId(sound, -1, volume);
    return 0;
}

int PlaySoundIfNotPlaying(lua_State *state)
{
    glitch::core::vector3d<float> a_vector3d;
    const char *text = lua_tolstring(state, 1, 0);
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

int SetVolume(lua_State *L)
{
    int type = lua_tointeger(L, 1);
    float volume = lua_tonumber(L, 2);
    int time = lua_tointeger(L, 3);

    volume = volume > 1.0f ? 1.0f : volume < 0.0f ? 0.0f : volume;
    time = time < 0 ? 0 : time;

    switch (type) {
    case 1:
        VoxSoundManager::GetInstance()->SetMasterVolume(volume * CGameSettings::GetInstance()->m_unk_3C, time);
        break;
    case 2:
        VoxSoundManager::GetInstance()->SetSFXVolume(volume * CGameSettings::GetInstance()->m_unk_34, time);
        break;
    case 3:
        VoxSoundManager::GetInstance()->SetVFXVolume(volume * CGameSettings::GetInstance()->m_unk_40, time);
        break;
    case 4:
        VoxSoundManager::GetInstance()->SetMusicVolume(volume * CGameSettings::GetInstance()->m_unk_38, time);
        break;
    }
    return 0;
}

int StopSound(lua_State *L)
{
    const char *sound = lua_tostring(L, 1);
    if (lua_gettop(L) > 1)
        VoxSoundManager::GetInstance()->Stop(sound, lua_tointeger(L, 2));
    else
        VoxSoundManager::GetInstance()->Stop(sound, 0);
    return 0;
}

int GetSoundPlayCursor(lua_State *L)
{
    const char *sound = lua_tostring(L, 1);
    lua_pushnumber(L, VoxSoundManager::GetInstance()->GetPlayCursor(sound));
    return 1;
}

int AddOcclusion(lua_State *L)
{
    int firstId = lua_tointeger(L, 1);
    int secondId = lua_tointeger(L, 2);
    CZonePortal *first = CZonesManager::GetInstance()->FindPortal(firstId);
    CZonePortal *second = CZonesManager::GetInstance()->FindPortal(secondId);
    if (first && second) {
        first->AddOcclusion(second);
        second->AddOcclusion(first);
    }
    return 0;
}

int RemoveOcclusion(lua_State *L)
{
    int firstId = lua_tointeger(L, 1);
    int secondId = lua_tointeger(L, 2);
    CZonePortal *first = CZonesManager::GetInstance()->FindPortal(firstId);
    CZonePortal *second = CZonesManager::GetInstance()->FindPortal(secondId);
    if (first && second) {
        first->RemoveOcclusion(second);
        second->RemoveOcclusion(first);
    }
    return 0;
}

int KillAllEnabledEnemies(lua_State *L)
{
    std::vector<CZone *> &zones = CZonesManager::GetInstance()->m_unk_24;
    for (std::vector<CZone *>::iterator it = zones.begin(); zones.end() != it; ++it) {
        CZone *zone = *it;
        if (zone->m_unk_8C > 0) {
            for (std::vector<CGameObject *>::iterator object = zone->m_unk_54.begin(); zone->m_unk_54.end() != object; ++object) {
                CGameObject *enemy = *object;
                if (enemy->GetComponent(COMPONENT_SOLDIER_AI)) {
                    CDamage damage(1000.0f);
                    enemy->ReceiveDamage(damage);
                }
            }
        }
    }
    return 0;
}

int DespawnEnemies(lua_State *L)
{
    std::vector<CZone *> &zones = CZonesManager::GetInstance()->m_unk_24;
    for (std::vector<CZone *>::iterator it = zones.begin(); zones.end() != it; ++it) {
        CZone *zone = *it;
        for (std::vector<CGameObject *>::iterator object = zone->m_unk_54.begin(); zone->m_unk_54.end() != object; ++object) {
            if ((*object)->m_enemySpawnPointComponent)
                (*object)->m_enemySpawnPointComponent->DespawnEnemies();
        }
    }
    return 0;
}

int CleanupEnemiesInZones(lua_State *L)
{
    int count = lua_gettop(L);
    for (int i = 1; i <= count; ++i) {
        int zoneId = lua_tointeger(L, i);
        CZone *zone = CZonesManager::GetInstance()->FindZone(zoneId);
        if (zone) {
            for (std::vector<CGameObject *>::iterator it = zone->m_unk_54.begin(); it != zone->m_unk_54.end(); ++it) {
                CGameObject *object = *it;
                if (object->m_enemySpawnPointComponent) {
                    object->m_enemySpawnPointComponent->DespawnEnemies();
                    object->Enable(false);
                }
                if (object->m_unk_F0 && object->m_unk_F0->m_unk_7C > 0)
                    object->m_unk_F0->m_unk_7C = 0;
            }
        }
    }
    return 0;
}

int PlayerMoveToSpawnpoint(lua_State *state)
{
    TeleportPlayerToZone(state);
}

int TeleportPlayerToZone(lua_State *state)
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

int StopAllSounds(lua_State *state)
{
    VoxSoundManager **voxSoundManager = static_cast<VoxSoundManager **>(&VoxSoundManager::Singleton);
    if (!VoxSoundManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d, "../../src/IO/Audio/VoxSoundManager.h");
    }
    (*voxSoundManager)->StopAllSounds(100);
    return 0;
}

int EnableAltNavMesh(lua_State *state)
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

int EnablePortal(lua_State *state)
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

int IsMinigameSuccess(lua_State *state)
{
    CMinigameControls **minigameControls = static_cast<CMinigameControls **>(&CMinigameControls::Singleton);
    if (!CMinigameControls::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x12, "../../src/Game/Gameplay/MinigameControls.h");
    }
    CMinigameControls *object = *minigameControls;
    lua_pushboolean(state, object->success());
    return 1;
}

int IsMinigameTimeout(lua_State *state)
{
    CMinigameControls **minigameControls = static_cast<CMinigameControls **>(&CMinigameControls::Singleton);
    if (!CMinigameControls::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x12, "../../src/Game/Gameplay/MinigameControls.h");
    }
    CMinigameControls *object = *minigameControls;
    lua_pushboolean(state, object->timeout());
    return 1;
}

int StartInterrogation(lua_State *state)
{
    int number = lua_tointeger(state, 1);
    int number2 = lua_tointeger(state, 2);
    int number3 = lua_tointeger(state, 3);
    int number4 = lua_tointeger(state, 4);
    int number5 = lua_tointeger(state, 5);
    int number6 = lua_tointeger(state, 6);
    int number7 = lua_tointeger(state, 7);
    const char *text = "MINIGAME";
    if (lua_gettop(state) >= 8) {
        text = lua_tolstring(state, 8, 0);
    }
    CMinigameControls **minigameControls = static_cast<CMinigameControls **>(&CMinigameControls::Singleton);
    if (!CMinigameControls::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x12, "../../src/Game/Gameplay/MinigameControls.h");
    }
    (*minigameControls)->startWords(number, number2, number3, number4, number5, number6, number7, text);
    return 0;
}

int StopInterrogation(lua_State *L)
{
    CMinigameControls::GetInstance()->stopWords();
    return 0;
}

int SetInterrogationProgress(lua_State *state)
{
    int number = lua_tointeger(state, 1);
    int number2 = lua_tointeger(state, 2);
    CMinigameControls **minigameControls = static_cast<CMinigameControls **>(&CMinigameControls::Singleton);
    if (!CMinigameControls::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x12, "../../src/Game/Gameplay/MinigameControls.h");
    }
    (*minigameControls)->setProgress(number, number2);
    return 0;
}

int GetUsefulWordsCount(lua_State *L)
{
    lua_pushnumber(L, CMinigameControls::GetInstance()->getUsefulWordsCount());
    return 1;
}

int StartCrane(lua_State *L)
{
    int craneId = lua_tointeger(L, 1);
    int time = lua_tointeger(L, 2);
    const char *text1 = lua_tostring(L, 3);
    const char *text2 = lua_tostring(L, 4);
    const char *text3 = lua_tostring(L, 5);
    CMinigameControls::GetInstance()->startCrane(craneId, time, text1, text2, text3);
    lua_pushinteger(L, WAIT_EVENT);
    lua_pushstring(L, "MinigameEnd");
    return lua_yield(L, 2);
}

int MinigameButton(lua_State *state)
{
    int number = lua_tointeger(state, 1);
    int number2 = lua_tointeger(state, 2);
    int number3 = lua_gettop(state);
    int number4 = -1;
    if (number3 >= 3) {
        number4 = lua_tointeger(state, 3);
    }
    CMinigameControls **minigameControls = static_cast<CMinigameControls **>(&CMinigameControls::Singleton);
    if (!CMinigameControls::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x12, "../../src/Game/Gameplay/MinigameControls.h");
    }
    (*minigameControls)->startButton(number, number2, number4);
    lua_pushinteger(state, 4);
    lua_pushstring(state, "MinigameEnd");
    lua_yield(state, 2);
}

int SetMinBulletTimeScale(lua_State *L)
{
    float scale = lua_tonumber(L, 1);
    CBulletTime::GetInstance()->m_unk_4C = scale;
    return 0;
}

int SetSlowMotion(lua_State *state)
{
    int number = lua_toboolean(state, 1);
    CBulletTime **bulletTime = static_cast<CBulletTime **>(&CBulletTime::Singleton);
    if (number) {
        if (!CBulletTime::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x10, "../../src/Game/Gameplay/BulletTime.h");
        }
        (*bulletTime)->Activate(1);
        return 0;
    }
    if (!CBulletTime::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x10, "../../src/Game/Gameplay/BulletTime.h");
    }
    (*bulletTime)->Deactivate();
    return 0;
}

int GiveDamage(lua_State *L)
{
    int objectId = lua_tointeger(L, 1);
    int amount = lua_tointeger(L, 2);
    bool perSecond = lua_gettop(L) > 2 && lua_toboolean(L, 3);

    CGameObject *object = CLevel::GetLevel()->FindObject(objectId);
    if (object) {
        if (perSecond)
            amount = CBulletTime::GetInstance()->GetTimeDelta() * amount / 1000;
        CDamage damage(amount);
        object->ReceiveDamage(damage);
    }
    return 0;
}

int GetMinBulletTimeScale(lua_State *L)
{
    lua_pushnumber(L, CBulletTime::GetInstance()->m_unk_4C);
    return 1;
}

int IsGyroOn(lua_State *state)
{
    CGameSettings *gameSettings = CGameSettings::GetInstance();
    lua_pushboolean(state, gameSettings->m_unk_60);
    return 1;
}

int UnlockAchievement(lua_State *L)
{
    int achievement = lua_tointeger(L, 1);
    CGameProgress::GetInstance()->m_trophyManager.UnlockStoryAchievement(achievement);
    return 0;
}

int MinigameBadCopStart(lua_State *L)
{
    CGameProgress::GetInstance()->m_trophyManager.OnInterrogationStart();
    return 0;
}

int MakeNoise(lua_State *L)
{
    int objectId = lua_tointeger(L, 1);
    int radius = lua_tointeger(L, 2);
    CGameObject *player = CLevel::GetLevel()->GetPlayer();
    if (!player)
        return 0;

    CGameObject *object = CLevel::GetLevel()->FindObject(objectId);
    glitch::core::vector3df position;
    if (object)
        position = object->m_unk_58;
    else
        position = player->m_unk_58;
    GlobalEventManager::GetInstance()->raiseSync(EvMakeNoise(position, radius));
    return 0;
}

int GetNoEnemies(lua_State *L)
{
    lua_pushinteger(L, CAIController::GetInstance()->m_unk_4.size());
    return 1;
}

int IsQuickTapMinigameSuccess(lua_State *L)
{
    lua_pushboolean(L, QuickTapMinigame::GetInstance()->m_unk_18);
    return 1;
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

int SetTargetObjective(lua_State *L)
{
    CGameObject *object = CLevel::GetLevel()->FindObject(lua_tointeger(L, 1));
    if (object) {
        static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->SetTargetObjective(object->m_unk_58);
        static_cast<CPlayerObjectiveComponent *>(object->GetComponent(COMPONENT_PLAYER_OBJECTIVE))->SetAsCurrentObjective();
    }
    return 0;
}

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

int SetMCCrouching(lua_State *L)
{
    bool crouching = lua_gettop(L) <= 0 || lua_toboolean(L, 1);
    static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->SetCrouching(crouching, false);
    return 0;
}

int HideObjectiveText(lua_State *state)
{
    FlashManager::GetInstance()->SetText("txt_objective", "", 0);
    FlashManager::GetInstance()->SetVisible("txt_objective", 1, 0);
    return 0;
}

int ShowHUDButton(lua_State *L)
{
    int buttonId = lua_tointeger(L, 1);
    bool visible = lua_toboolean(L, 2) != 0;
    FlashManager::GetInstance()->SetButtonVisible(buttonId, visible);

    if (buttonId == 1) {
        CLevel::GetLevel()->GetPlayerComponent()->m_unk_46C = visible;
        CLevel::GetLevel()->GetPlayerComponent()->m_unk_F2 = visible;
        CLevel::GetLevel()->GetPlayerComponent()->m_unk_F4 = visible;
    } else if (buttonId == 0) {
        CLevel::GetLevel()->GetPlayerComponent()->m_unk_FE = visible;
        CLevel::GetLevel()->GetPlayerComponent()->m_unk_FF = visible;
        CLevel::GetLevel()->GetPlayerComponent()->m_unk_FC = visible;
        CLevel::GetLevel()->GetPlayerComponent()->m_unk_FD = visible;
    } else if (buttonId == 3) {
        CLevel::GetLevel()->GetPlayerComponent()->m_unk_FA = visible;
        CLevel::GetLevel()->GetPlayerComponent()->m_unk_FB = visible;
    } else if (buttonId == 0xc) {
        CLevel::GetLevel()->GetPlayerComponent()->m_unk_F5 = visible;
    } else if (buttonId == 0xd) {
        CLevel::GetLevel()->GetPlayerComponent()->m_unk_F8 = visible;
    } else if (buttonId == 0xf) {
        CLevel::GetLevel()->GetPlayerComponent()->m_unk_F7 = visible;
    }
    return 0;
}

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
    const char *text = lua_tolstring(state, 1, 0);
    int number = lua_toboolean(state, 2);
    FlashManager::GetInstance()->SetVisible(text, number != 0, 0);
    return 0;
}

int FlashGotoFrame(lua_State *L)
{
    const char *clip = lua_tostring(L, 1);
    bool play = lua_gettop(L) <= 2 || lua_toboolean(L, 3);
    if (lua_type(L, 2) == LUA_TSTRING)
        FlashManager::GetInstance()->GotoFrame(clip, lua_tostring(L, 2), play);
    else
        FlashManager::GetInstance()->GotoFrame(clip, lua_tointeger(L, 2), play);
    return 0;
}

int SendEvent(lua_State *L)
{
    CGameObject *object = CLevel::GetLevel()->FindObject(lua_tointeger(L, 1));
    if (object) {
        ScriptEvent event;
        event.m_name = lua_tostring(L, 2);
        int count = lua_gettop(L);
        for (int i = 3; i <= count; ++i) {
            paramData param;
            switch (lua_type(L, i)) {
            case LUA_TNUMBER:
                param.m_float = lua_tonumber(L, i);
                param.m_unk_0 = lua_tointeger(L, i);
                break;
            case LUA_TBOOLEAN:
                param.m_bool = lua_toboolean(L, i) != 0;
                break;
            case LUA_TSTRING:
                param.m_string = lua_tostring(L, i);
                break;
            }
            event.m_params.push_back(param);
        }
        object->OnEvent(14, &event);
    }
    return 0;
}

int SetAnimationSpeed(lua_State *L)
{
    int objectId = lua_tointeger(L, 1);
    float speed = lua_tonumber(L, 2);
    CGameObject *object = CLevel::GetLevel()->FindObject(objectId);
    if (object)
        object->m_animationComponent->SetSpeed(speed);
    return 0;
}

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

int SetZFar(lua_State *L)
{
    float distance = lua_tonumber(L, 1);
    CGameCamera::ZFAR = distance;
    g_device->m_unk_1C->m_cameraSceneNode->setFarValue(distance);
    return 0;
}

int SetMCHeadRotationTarget(lua_State *state)
{
    int number = lua_tointeger(state, 1);
    if (number >= 1) {
        CLevel::GetLevel()->FindObject(number);
    }
    CLevel *object = CLevel::GetLevel();
    object->GetPlayerComponent()->m_playerAnimationComponent->SetHeadRotationTarget(0);
    return 0;
}

int DisablePortal(lua_State *state)
{
    int number = lua_tointeger(state, 1);
    CZonesManager **zonesManager = static_cast<CZonesManager **>(&CZonesManager::Singleton);
    if (!CZonesManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x56, "../../src/Gameplay/Core/Zones/ZonesManager.h");
    }
    CZonePortal *zonePortal = (*zonesManager)->FindPortal(number);
    if (zonePortal) {
        zonePortal->m_unk_C = 0;
    }
    return 0;
}

int DoorOpen(lua_State *L)
{
    int objectId = lua_tointeger(L, 1);
    bool open = lua_toboolean(L, 2) != 0;
    bool animate = lua_gettop(L) <= 2 || lua_toboolean(L, 3);
    bool wait = lua_gettop(L) > 3 && lua_toboolean(L, 4);

    CGameObject *object = CLevel::GetLevel()->FindObject(objectId);
    if (object) {
        CDoorComponent *door = static_cast<CDoorComponent *>(object->GetComponent(COMPONENT_DOOR));
        if (door) {
            door->SetOpened(open, animate, false, true);
            if (wait) {
                int duration = static_cast<CAnimationComponent *>(object->GetComponent(COMPONENT_ANIMATION))->m_unk_24;
                lua_pushinteger(L, WAIT_TIME);
                lua_pushinteger(L, duration);
                return lua_yield(L, 2);
            }
        }
    }
    return 0;
}

int SetFogColor(lua_State *L)
{
    int red = lua_tointeger(L, 1);
    int green = lua_tointeger(L, 2);
    int blue = lua_tointeger(L, 3);
    CLevel::GetLevel()->SetFogColor(glitch::video::SColor(255, red, green, blue));
    return 0;
}

int MinigameBadCopEnd(lua_State *L)
{
    CGameProgress::GetInstance()->m_trophyManager.OnInterrogationEnd();
    return 0;
}

int TextQueueAddText(lua_State *L)
{
    const char *name = lua_tostring(L, 1);
    lua_tointeger(L, 2);
    lua_tointeger(L, 3);
    lua_tointeger(L, 4);
    if (Application::GetInstance()->m_unk_44->GetStringIdFromName(name) == -1)
        FLASH_DBG(12, "Can`t find \"%s\"", name);
    return 0;
}

int GetHealth01(lua_State *L)
{
    CGameObject *object = CLevel::GetLevel()->FindObject(lua_tointeger(L, 1));
    if (object) {
        CHealthComponent *health = static_cast<CHealthComponent *>(object->GetComponent(COMPONENT_HEALTH));
        if (health) {
            lua_pushnumber(L, health->m_unk_14 / health->GetMaxHealth());
            return 1;
        }
    }
    lua_pushnumber(L, -1);
    return 1;
}

int GetPlayerHealth(lua_State *L)
{
    CGameObject *player = CLevel::GetLevel()->GetPlayer();
    if (player) {
        CHealthComponent *health = static_cast<CHealthComponent *>(player->GetComponent(COMPONENT_HEALTH));
        if (health) {
            lua_pushnumber(L, health->m_unk_14);
            return 1;
        }
    }
    lua_pushnumber(L, -1);
    return 1;
}

int PlayerLookTo(lua_State *L)
{
    int waypointId = lua_tointeger(L, 1);
    int time = lua_tointeger(L, 2);
    CWayPointObject *waypoint = CLevel::GetLevel()->GetZonesManager()->FindWayPoint(waypointId);
    PlayerComponent *player = CLevel::GetLevel()->GetPlayerComponent();
    if (!waypoint)
        return 0;

    time = player->LookAt(waypoint->m_unk_C, time);
    lua_pushinteger(L, WAIT_TIME);
    lua_pushinteger(L, time);
    return lua_yield(L, 2);
}

int CameraLookToWaypoint(lua_State *L)
{
    int waypointId = lua_tointeger(L, 1);
    int time = lua_tointeger(L, 2);
    bool noWait = lua_toboolean(L, 3) != 0;
    CWayPointObject *waypoint = CLevel::GetLevel()->GetZonesManager()->FindWayPoint(waypointId);
    CGameCamera *camera = CLevel::GetLevel()->GetPlayerComponent()->m_gameCamera;
    if (waypoint) {
        camera->LookTo(waypoint->m_unk_C, time);
        if (!noWait) {
            lua_pushinteger(L, WAIT_TIME);
            lua_pushinteger(L, time);
            return lua_yield(L, 2);
        }
    }
    return 0;
}

int TeleportObjectToWaypoint(lua_State *state)
{
    int number = lua_tointeger(state, 1);
    int number2 = lua_tointeger(state, 2);
    CGameObject *object = CLevel::GetLevel()->FindObject(number);
    CLevel *level = CLevel::GetLevel();
    CWayPointObject *wayPointObject = level->GetZonesManager()->FindWayPoint(number2);
    if (object != 0 && wayPointObject != 0) {
        object->SetZone(0);
        object->SetPosition(wayPointObject->m_unk_C);
        object->ResetOldPosition();
        object->SetZone(wayPointObject->m_zone);
    }
    return 0;
}

int CameraSwitchToPlayer(lua_State *state)
{
    CLevel *object = CLevel::GetLevel();
    object->GetPlayerComponent()->m_gameCamera->SwitchToPlayerCamera();
    return 0;
}

int SetDrawDistance(lua_State *state)
{
    int number = lua_tointeger(state, 1);
    float amount = static_cast<float>(number);
    if (!number) {
        amount = 5e+04f;
    }
    CGameCamera::ZFAR = amount;
    CLevel *object = CLevel::GetLevel();
    object->GetPlayerComponent()->m_gameCamera->SetDrawDistance();
    return 0;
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

int DistanceToPlayer(lua_State *L)
{
    CGameObject *object = CLevel::GetLevel()->FindObject(lua_tointeger(L, 1));
    if (!object)
        return 0;

    CGameObject *player = CLevel::GetLevel()->GetPlayer();
    lua_pushnumber(L, (player->m_unk_58 - object->m_unk_58).getLength());
    return 1;
}

int PlayerSetPosition(lua_State *L)
{
    float x = lua_tonumber(L, 1);
    float y = lua_tonumber(L, 2);
    float z = lua_tonumber(L, 3);
    CLevel::GetLevel()->GetPlayer()->SetPosition(glitch::core::vector3df(x, y, z));
    return 1;
}

int SetNoWeaponMode(lua_State *L)
{
    bool noWeapon = lua_toboolean(L, 1) != 0;
    CLevel::GetLevel()->m_weaponManager->SetWeaponVisible(!noWeapon);
    if (noWeapon)
        CLevel::GetLevel()->GetPlayer()->m_playerAnimationComponent->SetCurrentWeaponAnimationGroup(0);
    else
        CLevel::GetLevel()->GetPlayer()->m_playerAnimationComponent->SetCurrentWeaponAnimationGroup(CLevel::GetLevel()->m_weaponManager->GetWeaponAnimationGroup());
    return 0;
}

int SetMCWeaponVisible(lua_State *state)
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

int UnlimitedAmmoMode(lua_State *state)
{
    int number = lua_toboolean(state, 1);
    reinterpret_cast<bool *>(CLevel::GetLevel()->m_weaponManager)[0x239] = number != 0;
    return 0;
}

int ShowLeftWeapon(lua_State *state)
{
    int number = lua_toboolean(state, 1);
    CLevel::GetLevel()->m_weaponManager->ShowLeftWeapon(number != 0);
    return 0;
}

int StartHandheldCameraShake(lua_State *L)
{
    int time = lua_tointeger(L, 1);
    CCameraShaker::GetInstance()->StartShaking(time, glitch::core::vector3df(0.0015f, 0.0015f, 0.0015f), glitch::core::vector3df(0.7f, 0.7f, 0.7f),
                                               glitch::core::vector3df(0.0f, 0.0f, 0.0f), glitch::core::vector3df(0.0f, 0.0f, 0.0f));
    return 0;
}

int StartIntenseCameraShake(lua_State *L)
{
    int time = lua_tointeger(L, 1);
    CCameraShaker::GetInstance()->StartShaking(time, glitch::core::vector3df(0.0215f, 0.0215f, 0.0215f), glitch::core::vector3df(0.4f, 0.4f, 0.4f),
                                               glitch::core::vector3df(0.0f, 0.0f, 0.0f), glitch::core::vector3df(0.0f, 0.0f, 0.0f));
    return 0;
}

int StartCameraShake(lua_State *L)
{
    int time = lua_tointeger(L, 1);
    float amplitude = lua_tonumber(L, 2);
    float frequency = lua_tonumber(L, 3);
    CCameraShaker::GetInstance()->StartShaking(time, glitch::core::vector3df(amplitude, amplitude, amplitude), glitch::core::vector3df(frequency, frequency, frequency),
                                               glitch::core::vector3df(0.0f, 0.0f, 0.0f), glitch::core::vector3df(0.0f, 0.0f, 0.0f));
    return 0;
}

int IsPlayerSprinting(lua_State *state)
{
    PlayerComponent *object = CLevel::GetLevel()->GetPlayerComponent();
    lua_pushboolean(state, object->IsSprinting());
    return 1;
}

int IsPlayerCrouching(lua_State *state)
{
    PlayerComponent *object = CLevel::GetLevel()->GetPlayerComponent();
    lua_pushboolean(state, object->IsCrouching());
    return 1;
}

int SetMCAutoRun(lua_State *L)
{
    bool enable = lua_gettop(L) <= 0 || lua_toboolean(L, 1);
    CLevel::GetLevel()->GetPlayerComponent()->SetAutoRun(enable);
    return 0;
}

int SetMCAutoSprint(lua_State *L)
{
    bool enable = lua_gettop(L) <= 0 || lua_toboolean(L, 1);
    CLevel::GetLevel()->GetPlayerComponent()->SetAutoSprint(enable);
    return 0;
}

int StartFadeIn(lua_State *state)
{
    int number = lua_tointeger(state, 1);
    CLevel::GetLevel()->StartFade(1, number);
    return 0;
}

int StartFadeOut(lua_State *state)
{
    int number = lua_tointeger(state, 1);
    CLevel::GetLevel()->StartFade(2, number);
    return 0;
}

int StartFadeAlpha(lua_State *L)
{
    int alpha = lua_tointeger(L, 1);
    int time = lua_tointeger(L, 2);
    int red = 0;
    if (lua_gettop(L) > 2)
        red = lua_tointeger(L, 3);
    int green = 0;
    if (lua_gettop(L) > 3)
        green = lua_tointeger(L, 4);
    int blue = 0;
    if (lua_gettop(L) > 4)
        blue = lua_tointeger(L, 5);
    const float inv = 1.0f / 255.0f;
    glitch::video::SColorf color((unsigned char)red * inv, (unsigned char)green * inv, (unsigned char)blue * inv, (unsigned char)alpha * inv);
    CLevel::GetLevel()->StartAlphaFadeing(color, time);
    return 0;
}

int EndCinematic(lua_State *L)
{
    bool showInterface = lua_gettop(L) <= 0 || lua_toboolean(L, 1);
    CLevel::GetLevel()->EndCinematic(showInterface);
    return 0;
}

int SetInterfaceTarget(lua_State *L)
{
    int waypointId = lua_tointeger(L, 1);
    if (waypointId >= 0) {
        CWayPointObject *waypoint = CLevel::GetLevel()->GetZonesManager()->FindWayPoint(waypointId);
        if (waypoint)
            CLevel::GetLevel()->SetTarget(waypoint->m_unk_C);
    } else {
        CLevel::GetLevel()->RemoveTarget();
    }
    return 0;
}

int ObjectRotateYaw(lua_State *L)
{
    int objectId = lua_tointeger(L, 1);
    float angle = lua_tonumber(L, 2);
    CGameObject *object = CLevel::GetLevel()->FindObject(objectId);
    if (object)
        object->RotateYaw(angle);
    return 0;
}

int ObjectRotatePitch(lua_State *L)
{
    int objectId = lua_tointeger(L, 1);
    float angle = lua_tonumber(L, 2);
    CGameObject *object = CLevel::GetLevel()->FindObject(objectId);
    if (object)
        object->RotatePitch(angle);
    return 0;
}

int ObjectRotateRoll(lua_State *L)
{
    int objectId = lua_tointeger(L, 1);
    float angle = lua_tonumber(L, 2);
    CGameObject *object = CLevel::GetLevel()->FindObject(objectId);
    if (object)
        object->RotateRoll(angle);
    return 0;
}

int RotateYawObjectToObject(lua_State *L)
{
    int objectId = lua_tointeger(L, 1);
    int targetId = lua_tointeger(L, 2);
    float speed = lua_tonumber(L, 3);
    CGameObject *object = CLevel::GetLevel()->FindObject(objectId);
    if (!object)
        return 0;

    CMotionComponent *motion = static_cast<CMotionComponent *>(object->GetComponent(COMPONENT_MOTION));
    CGameObject *target = CLevel::GetLevel()->FindObject(targetId);
    if (motion && target)
        motion->LookAtYaw(target, speed);
    return 0;
}

int RotatePitchObjectToObject(lua_State *L)
{
    int objectId = lua_tointeger(L, 1);
    int targetId = lua_tointeger(L, 2);
    float speed = lua_tonumber(L, 3);
    CGameObject *object = CLevel::GetLevel()->FindObject(objectId);
    if (!object)
        return 0;

    CMotionComponent *motion = static_cast<CMotionComponent *>(object->GetComponent(COMPONENT_MOTION));
    CGameObject *target = CLevel::GetLevel()->FindObject(targetId);
    if (motion && target)
        motion->LookAtPitch(target, speed);
    return 0;
}

int RotateRollObjectToObject(lua_State *L)
{
    int objectId = lua_tointeger(L, 1);
    int targetId = lua_tointeger(L, 2);
    float speed = lua_tonumber(L, 3);
    CGameObject *object = CLevel::GetLevel()->FindObject(objectId);
    if (!object)
        return 0;

    CMotionComponent *motion = static_cast<CMotionComponent *>(object->GetComponent(COMPONENT_MOTION));
    CGameObject *target = CLevel::GetLevel()->FindObject(targetId);
    if (motion && target)
        motion->LookAtRoll(target, speed);
    return 0;
}

int RotateObjectYawByAngle(lua_State *L)
{
    int objectId = lua_tointeger(L, 1);
    float angle = lua_tonumber(L, 2);
    float speed = lua_tonumber(L, 3);
    CGameObject *object = CLevel::GetLevel()->FindObject(objectId);
    if (!object)
        return 0;

    CMotionComponent *motion = static_cast<CMotionComponent *>(object->GetComponent(COMPONENT_MOTION));
    if (motion)
        motion->RotateYawByAngle(angle, speed);
    return 0;
}

int RotateObjectPitchByAngle(lua_State *L)
{
    int objectId = lua_tointeger(L, 1);
    float angle = lua_tonumber(L, 2);
    float speed = lua_tonumber(L, 3);
    CGameObject *object = CLevel::GetLevel()->FindObject(objectId);
    if (!object)
        return 0;

    CMotionComponent *motion = static_cast<CMotionComponent *>(object->GetComponent(COMPONENT_MOTION));
    if (motion)
        motion->RotatePitchByAngle(angle, speed);
    return 0;
}

int RotateObjectRollByAngle(lua_State *L)
{
    int objectId = lua_tointeger(L, 1);
    float angle = lua_tonumber(L, 2);
    float speed = lua_tonumber(L, 3);
    CGameObject *object = CLevel::GetLevel()->FindObject(objectId);
    if (!object)
        return 0;

    CMotionComponent *motion = static_cast<CMotionComponent *>(object->GetComponent(COMPONENT_MOTION));
    if (motion)
        motion->RotateRollByAngle(angle, speed);
    return 0;
}

int PauseObjectMotion(lua_State *state)
{
    int number = lua_tointeger(state, 1);
    CGameObject *object = CLevel::GetLevel()->FindObject(number);
    if (!object) {
        return 0;
    }
    CMotionComponent *motionComponent = static_cast<CMotionComponent *>(object->GetComponent(0x13));
    if (motionComponent) {
        motionComponent->PauseMotion();
    }
    return 0;
}

int UnpauseObjectMotion(lua_State *state)
{
    int number = lua_tointeger(state, 1);
    CGameObject *object = CLevel::GetLevel()->FindObject(number);
    if (!object) {
        return 0;
    }
    CMotionComponent *motionComponent = static_cast<CMotionComponent *>(object->GetComponent(0x13));
    if (motionComponent) {
        motionComponent->UnpauseMotion();
    }
    return 0;
}

int PauseObjectRotation(lua_State *state)
{
    int number = lua_tointeger(state, 1);
    CGameObject *object = CLevel::GetLevel()->FindObject(number);
    if (!object) {
        return 0;
    }
    CMotionComponent *motionComponent = static_cast<CMotionComponent *>(object->GetComponent(0x13));
    if (motionComponent) {
        motionComponent->PauseRotation();
    }
    return 0;
}

int UnpauseObjectRotation(lua_State *state)
{
    int number = lua_tointeger(state, 1);
    CGameObject *object = CLevel::GetLevel()->FindObject(number);
    if (!object) {
        return 0;
    }
    CMotionComponent *motionComponent = static_cast<CMotionComponent *>(object->GetComponent(0x13));
    if (motionComponent) {
        motionComponent->UnpauseRotation();
    }
    return 0;
}

int PlayAnimation(lua_State *L)
{
    int objectId = lua_tointeger(L, 1);
    size_t length;
    const char *animation = lua_tolstring(L, 2, &length);
    bool loop = lua_gettop(L) > 2 && lua_toboolean(L, 3);
    int blendTime = 0;
    if (lua_gettop(L) > 3)
        blendTime = lua_tointeger(L, 4);
    float speed = lua_gettop(L) > 4 ? lua_tonumber(L, 5) : 1.0f;

    CGameObject *object = CLevel::GetLevel()->FindObject(objectId);
    if (object) {
        object->PlayAnimation(animation, loop, false, blendTime);
        if (object->m_animationComponent)
            object->m_animationComponent->SetSpeed(speed);
    }
    return 0;
}

int ForceMCToAim(lua_State *state)
{
    int number = lua_tointeger(state, 1);
    CLevel *object = CLevel::GetLevel();
    object->GetPlayerComponent()->RequestAiming(number);
    return 0;
}

int ResetPlayerCamera(lua_State *state)
{
    g_sceneManager->switchToNormalCamera();
    CLevel *object = CLevel::GetLevel();
    object->GetPlayerComponent()->SetAimYawOffset(0.0f);
    CLevel *level = CLevel::GetLevel();
    level->GetPlayerComponent()->SetAimPitch(0.0f);
    return 0;
}

int ShowObject(lua_State *state)
{
    Enable(state);
}

int Enable(lua_State *state)
{
    int number = lua_tointeger(state, 1);
    CGameObject *gameObject = CLevel::GetLevel()->FindObjectInRooms(number);
    if (gameObject) {
        gameObject->Enable(1);
    }
    return 0;
}

int HideObject(lua_State *state)
{
    Disable(state);
}

int Disable(lua_State *state)
{
    int number = lua_tointeger(state, 1);
    CGameObject *gameObject = CLevel::GetLevel()->FindObjectInRooms(number);
    if (gameObject) {
        gameObject->Enable(0);
    }
    return 0;
}

int EnableSkybox(lua_State *state)
{
    int number = lua_tointeger(state, 1);
    int number2 = lua_toboolean(state, 2);
    CLevel::GetLevel()->EnableSkybox(number, number2 != 0);
    return 0;
}

int GiveUp(lua_State *state)
{
    int number = lua_tointeger(state, 1);
    CGameObject *gameObject = CLevel::GetLevel()->FindObject(number);
    if (gameObject) {
        gameObject->GiveUp();
    }
    return 0;
}

int HideMessages(lua_State *state)
{
    CLevel::GetLevel()->HideMessages();
    return 0;
}

int SetSoundPlayCursor(lua_State *L)
{
    const char *sound = lua_tostring(L, 1);
    float position = lua_tonumber(L, 2);
    VoxSoundManager::GetInstance()->SetPlayCursor(sound, position);
    return 0;
}

int EndLevel(lua_State *L)
{
    bool success = lua_gettop(L) <= 0 || lua_toboolean(L, 1);
    CLevel::GetLevel()->RequestEndLevel(success);
    lua_pushinteger(L, WAIT_TIME);
    lua_pushinteger(L, 10000);
    return lua_yield(L, 2);
}

int SetFogDistance(lua_State *state)
{
    int number = lua_tointeger(state, 1);
    int number2 = lua_tointeger(state, 2);
    CLevel::GetLevel()->SetFogDistance(static_cast<float>(number), static_cast<float>(number2));
    return 0;
}

int ResetFog(lua_State *state)
{
    CLevel::GetLevel()->ResetFog();
    return 0;
}

int SetObjective(lua_State *state)
{
    const char *text = lua_tolstring(state, 1, 0);
    Application *application = Application::GetInstance();
    application->m_unk_44 = application->m_unk_4C;
    int number = Application::GetInstance()->m_unk_44->GetStringIdFromName(text);
    CLevel::GetLevel()->m_unk_5C = number;
    Application *application2 = Application::GetInstance();
    application2->m_unk_44 = application2->m_unk_48;
    return 0;
}

int SetFirstWaypoint(lua_State *state)
{
    int number = lua_tointeger(state, 1);
    if (number >= 0) {
        CLevel *object = CLevel::GetLevel();
        CWayPointObject *wayPointObject = object->GetZonesManager()->FindWayPoint(number);
        CLevel::GetLevel()->SetFirstWaypoint(wayPointObject);
    }
    return 0;
}

int SetSpecialJumpState(lua_State *state)
{
    int number = lua_tointeger(state, 1);
    int number2 = 1;
    if (lua_gettop(state) >= 2) {
        number2 = lua_tointeger(state, 2);
    }
    PlayerComponent *playerComponent = CLevel::GetLevel()->GetPlayerComponent();
    playerComponent->m_unk_464 = number;
    playerComponent->m_unk_468 = number2 != 0;
    CLevel *object = CLevel::GetLevel();
    object->GetPlayerComponent()->SetState(9);
    return 0;
}

int EnableMinigame(lua_State *state)
{
    int number = lua_toboolean(state, 1);
    CLevel *object = CLevel::GetLevel();
    object->GetPlayerComponent()->EnableMinigame(number != 0);
    return 0;
}

int RunQuickTapMinigame(lua_State *state)
{
    int number = lua_tointeger(state, 3);
    int number2 = lua_tointeger(state, 2);
    int number3 = lua_toboolean(state, 1);
    if (!QuickTapMinigame::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x12, "../../src/Game/Gameplay/QuickTapMinigame.h");
    }
    QuickTapMinigame::Singleton->StartGame(number3 != 0, number2, number);
    lua_pushinteger(state, 4);
    lua_pushstring(state, "MinigameEnd");
    lua_yield(state, 2);
}

int WaitForHighwaySign(lua_State *state)
{
    int number = lua_tointeger(state, 1);
    int number2 = lua_tointeger(state, 2);
    CGameObject *object = CLevel::GetLevel()->FindObject(number);
    if (object) {
        CHighwayComponent *highwayComponent = static_cast<CHighwayComponent *>(object->GetComponent(10));
        if (highwayComponent) {
            highwayComponent->WaitForSign(number2);
            lua_pushinteger(state, 4);
            lua_pushstring(state, "HighwaySign");
        }
    }
    lua_yield(state, 2);
}

int StartRollingBarrel(lua_State *state)
{
    int number = lua_tointeger(state, 1);
    CGameObject *object = CLevel::GetLevel()->FindObject(number);
    if (!object) {
        return 0;
    }
    CRollingBarrelComponent *rollingBarrelComponent = static_cast<CRollingBarrelComponent *>(object->GetComponent(0x3d));
    if (rollingBarrelComponent) {
        rollingBarrelComponent->StartRolling();
    }
    return 0;
}

int WaitDogFight(lua_State *state)
{
    lua_pushinteger(state, 4);
    lua_pushstring(state, "DogFightEnd");
    lua_yield(state, 2);
}

int MCForwardJump(lua_State *L)
{
    CLevel::GetLevel()->GetPlayerComponent();
    GlobalEventManager::GetInstance()->raiseSync(EvSlowMotion(false, 0, -50));
    return 1;
}

int RotateHeadTo(lua_State *state)
{
    CGameObject *gameObject;
    int number = lua_tointeger(state, 1), v2 = lua_tointeger(state, 2);
    CGameObject *gameObject2 = CLevel::GetLevel()->FindObject(number);
    if (0 != gameObject2 && gameObject2->m_animationComponent) {
        if (v2 == 0) gameObject = CLevel::GetLevel()->GetPlayer(); else {
            gameObject = CLevel::GetLevel()->FindObject((int)v2);
        }
        gameObject2->m_animationComponent->RotateHeadTo(gameObject);
    }
    return 0;
}

int DoorLock(lua_State *state)
{
    int number = lua_tointeger(state, 1);
    int number2 = lua_toboolean(state, 2);
    CGameObject *object = CLevel::GetLevel()->FindObject(number);
    if (!object) {
        return 0;
    }
    CDoorComponent *doorComponent = static_cast<CDoorComponent *>(object->GetComponent(0x2b));
    if (doorComponent) {
        doorComponent->SetLocked(number2 != 0);
    }
    return 0;
}

int DoorEnable(lua_State *state)
{
    int number = lua_tointeger(state, 1);
    int number2 = lua_toboolean(state, 2);
    CGameObject *object = CLevel::GetLevel()->FindObject(number);
    if (!object) {
        return 0;
    }
    CDoorComponent *doorComponent = static_cast<CDoorComponent *>(object->GetComponent(0x2b));
    if (doorComponent) {
        doorComponent->SetEnabled(number2 != 0);
    }
    return 0;
}

int DoorAutoClose(lua_State *state)
{
    int number = lua_tointeger(state, 1);
    int number2 = lua_toboolean(state, 2);
    CGameObject *object = CLevel::GetLevel()->FindObject(number);
    if (!object) {
        return 0;
    }
    CDoorComponent *doorComponent = static_cast<CDoorComponent *>(object->GetComponent(0x2b));
    if (doorComponent) {
        doorComponent->SetAutoClosed(number2 != 0);
    }
    return 0;
}

int DoorIsOpened(lua_State *L)
{
    CGameObject *object = CLevel::GetLevel()->FindObject(lua_tointeger(L, 1));
    if (object) {
        CDoorComponent *door = static_cast<CDoorComponent *>(object->GetComponent(COMPONENT_DOOR));
        if (door) {
            lua_pushboolean(L, door->IsOpened());
            return 1;
        }
    }
    return 0;
}

int DoorIsLocked(lua_State *L)
{
    CGameObject *object = CLevel::GetLevel()->FindObject(lua_tointeger(L, 1));
    if (object) {
        CDoorComponent *door = static_cast<CDoorComponent *>(object->GetComponent(COMPONENT_DOOR));
        if (door) {
            lua_pushboolean(L, door->IsLocked());
            return 1;
        }
    }
    return 0;
}

int DoorIsEnabled(lua_State *L)
{
    CGameObject *object = CLevel::GetLevel()->FindObject(lua_tointeger(L, 1));
    if (object) {
        CDoorComponent *door = static_cast<CDoorComponent *>(object->GetComponent(COMPONENT_DOOR));
        if (door) {
            lua_pushboolean(L, door->IsEnabled());
            return 1;
        }
    }
    return 0;
}

int DoorIsAutoClosed(lua_State *L)
{
    CGameObject *object = CLevel::GetLevel()->FindObject(lua_tointeger(L, 1));
    if (object) {
        CDoorComponent *door = static_cast<CDoorComponent *>(object->GetComponent(COMPONENT_DOOR));
        if (door) {
            lua_pushboolean(L, door->IsAutoClosed());
            return 1;
        }
    }
    return 0;
}

int EnablePlayerRotate(lua_State *L)
{
    bool enable = lua_toboolean(L, 1) != 0;
    CLevel::GetLevel()->GetPlayerComponent()->EnablePlayerRotate(enable);
    return 0;
}

int StartPostEffect(lua_State *state)
{
    int number = lua_tointeger(state, 1);
    CLevel::GetLevel()->StartPostEffect(number);
    return 0;
}

int StopPostEffect(lua_State *state)
{
    CLevel::GetLevel()->StopPostEffect(1, -1);
    return 0;
}

int SetDesaturationValue(lua_State *L)
{
    float value = lua_tonumber(L, 1);
    CLevel::GetLevel()->SetEffectDesaturateParams(value);
    return 0;
}

int SwitchToBeretta(lua_State *state)
{
    CLevel *object = CLevel::GetLevel();
    object->GetPlayerComponent()->SwitchToWeapon(1, 1);
    return 0;
}

int SwitchToWeapon(lua_State *state)
{
    int number = lua_tointeger(state, 1);
    int number2 = lua_toboolean(state, 2);
    CLevel *object = CLevel::GetLevel();
    object->GetPlayerComponent()->SwitchToWeapon(number, number2 != 0);
    return 0;
}

int AttachObject(lua_State *state)
{
    CGameObject *gameObject;
    int number = lua_tointeger(state, 1);
    int number2 = lua_tointeger(state, 2);
    int number3 = lua_gettop(state);
    const char *text = 0;
    if (number3 >= 3) {
        text = lua_tolstring(state, 3, 0);
    }
    CGameObject *object = CLevel::GetLevel()->FindObject(number);
    if (number2) {
        gameObject = CLevel::GetLevel()->FindObject(number2);
    } else {
        gameObject = CLevel::GetLevel()->GetPlayer();
    }
    if (object != 0 && gameObject != 0) {
        object->AttachToObject(gameObject, text);
    }
    return 0;
}

int DettachObject(lua_State *state)
{
    int number = lua_tointeger(state, 1);
    CGameObject *gameObject = CLevel::GetLevel()->FindObject(number);
    if (gameObject) {
        gameObject->DetachFromObject();
    }
    return 0;
}

int Checkpoint(lua_State *state)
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

int IsDead(lua_State *state)
{
    int number = lua_tointeger(state, 1);
    CGameObject *gameObject = CLevel::GetLevel()->FindObject(number);
    if (!gameObject) {
        return 0;
    }
    lua_pushboolean(state, gameObject->IsDead());
    return 1;
}

int LoadZoneGroup(lua_State *L)
{
    int group = lua_tointeger(L, 1);
    CLevel *level = CLevel::GetLevel();
    level->SetZoneGroup(group - 1, true, true);
    lua_pushinteger(L, WAIT_CONDITION);
    lua_pushlightuserdata(L, level);
    lua_pushlightuserdata(L, (void *)CLevel::ReloadDone);
    return lua_yield(L, 3);
}

int GetNextHighwaySign(lua_State *L)
{
    CGameObject *object = CLevel::GetLevel()->FindObject(lua_tointeger(L, 1));
    if (object) {
        CHighwayComponent *highway = static_cast<CHighwayComponent *>(object->GetComponent(COMPONENT_HIGHWAY));
        if (highway) {
            lua_pushinteger(L, highway->m_unk_40);
            return 1;
        }
    }
    return 0;
}

int GetCurrentPostEffect(lua_State *state)
{
    lua_pushinteger(state, CLevel::GetLevel()->m_unk_17C);
    return 1;
}

int SnapToCollision(lua_State *state)
{
    int number = lua_tointeger(state, 1);
    CGameObject *gameObject = CLevel::GetLevel()->FindObject(number);
    if (gameObject) {
        gameObject->SnapToCollision();
    }
    return 0;
}

int ForceMCToWalk(lua_State *state)
{
    int number = lua_toboolean(state, 1);
    CLevel *object = CLevel::GetLevel();
    object->GetPlayerComponent()->ForceWalk(number != 0);
    return 0;
}

int ShowShadow(lua_State *state)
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

int NPCShoot(lua_State *state)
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

int ShowNPCWeapon(lua_State *L)
{
    int objectId = lua_tointeger(L, 1);
    bool show = lua_gettop(L) <= 1 || lua_toboolean(L, 2);
    CGameObject *object = CLevel::GetLevel()->FindObject(objectId);
    if (object) {
        CSoldierAIComponent *soldier = static_cast<CSoldierAIComponent *>(object->GetComponent(COMPONENT_SOLDIER_AI));
        if (soldier)
            soldier->SetWeaponVisisble(show);
    }
    return 0;
}

int SetNPCMoveSpeed(lua_State *L)
{
    int objectId = lua_tointeger(L, 1);
    float speed = lua_tonumber(L, 2);
    CGameObject *object = CLevel::GetLevel()->FindObject(objectId);
    if (object && object->m_npcAnimationComponent)
        object->m_npcAnimationComponent->SetMoveSpeed(speed);
    return 0;
}

int EnableImmortability(lua_State *L)
{
    int objectId = lua_tointeger(L, 1);
    bool enable = lua_gettop(L) <= 1 || lua_toboolean(L, 2);
    CGameObject *object = CLevel::GetLevel()->FindObject(objectId);
    if (object) {
        CHealthComponent *health = static_cast<CHealthComponent *>(object->GetComponent(COMPONENT_HEALTH));
        if (health)
            health->SetImmortal(enable);
    }
    return 0;
}

int SetImmortal(lua_State *state)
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

int AllEnemiesWereSpawned(lua_State *L)
{
    CGameObject *object = CLevel::GetLevel()->FindObject(lua_tointeger(L, 1));
    if (object && object->m_enemySpawnPointComponent) {
        lua_pushboolean(L, object->m_enemySpawnPointComponent->AllEnemiesAreSpawned());
        return 1;
    }
    return 0;
}

int AllSpawnedEnemiesAreDead(lua_State *L)
{
    CGameObject *object = CLevel::GetLevel()->FindObject(lua_tointeger(L, 1));
    if (object && object->m_enemySpawnPointComponent) {
        lua_pushboolean(L, object->m_enemySpawnPointComponent->AllSpawnedEnemiesAreDead());
        return 1;
    }
    return 0;
}

int SetRimlightIntensity(lua_State *L)
{
    int objectId = lua_tointeger(L, 1);
    float intensity = lua_tonumber(L, 2);
    CGameObject *object = CLevel::GetLevel()->FindObject(objectId);
    if (object)
        SetRimlightIntensity(object->GetSceneNode(), intensity);
    return 0;
}

int SetRimlightTexture(lua_State *state)
{
    int number = lua_tointeger(state, 1);
    const char *text = lua_tolstring(state, 2, 0);
    CGameObject *object = CLevel::GetLevel()->FindObject(number);
    if (object) {
        SetRimlightTexture(object->GetSceneNode(), text);
    }
    return 0;
}

int ForceWalkAnim(lua_State *state)
{
    int number = lua_toboolean(state, 1);
    CLevel *object = CLevel::GetLevel();
    object->GetPlayerComponent()->ForceAnimWalk(number != 0);
    return 0;
}

static bool IsInNormalState(void *)
{
    return CLevel::GetLevel()->GetPlayerComponent()->m_unk_180 == 0;
}

int GetHealth(lua_State *L)
{
    CGameObject *object = CLevel::GetLevel()->FindObject(lua_tointeger(L, 1));
    if (object) {
        CHealthComponent *health = static_cast<CHealthComponent *>(object->GetComponent(COMPONENT_HEALTH));
        if (health) {
            lua_pushnumber(L, health->m_unk_14);
            return 1;
        }
    }
    lua_pushnumber(L, -1);
    return 1;
}

int CheckMcVisibility(lua_State *state)
{
    CGameSettings *gameSettings = CGameSettings::GetInstance();
    bool ok = gameSettings->m_unk_4;
    lua_pushboolean(state, ok);
    return ok;
}

int DebugVersion(lua_State *state)
{
    lua_pushboolean(state, 0);
    return 1;
}

int EnemyShotsWereFired(lua_State *state)
{
    lua_pushboolean(state, CLevel::GetLevel()->m_unk_1F4);
    return 1;
}

int ActionStateIsOn(lua_State *state)
{
    lua_pushboolean(state, SoundStateManager::GetInstance()->m_unk_0);
    return 1;
}

int ForceNoAim(lua_State *L)
{
    int objectId = lua_tointeger(L, 1);
    bool noAim = lua_gettop(L) <= 1 || lua_toboolean(L, 2);
    CGameObject *object = CLevel::GetLevel()->FindObject(objectId);
    if (object && object->m_motionComponent)
        object->m_motionComponent->m_unk_15E = noAim;
    return 0;
}

int StartFootsteps(lua_State *state)
{
    int number = lua_tointeger(state, 1);
    int number2 = lua_tointeger(state, 2);
    int number3 = lua_tointeger(state, 3);
    CLevel *object = CLevel::GetLevel();
    static_cast<CPlayerBaseComponent *>(object->GetPlayerBaseComponent())->StartFootsteps(number, number2, number3);
    return 0;
}

int HideFingerSlideTrace(lua_State *state)
{
    CLevel::GetLevel()->HideFingerSlideTrace();
    return 0;
}

int EndCinematicObject(lua_State *L)
{
    CGameObject *object = CLevel::GetLevel()->FindObject(lua_tointeger(L, 1));
    if (!object)
        return 0;

    CCinematicComponent *pCinematic = static_cast<CCinematicComponent *>(object->GetComponent(COMPONENT_CINEMATIC));
    if (!pCinematic) {
        printf("assert %s failed(%d) %s\n", "pCinematic", 419, "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Scripts/ScriptFunctions.cpp");
        return 0;
    }
    pCinematic->Enable(false, true);
    return 0;
}

int SetAlertLevel(lua_State *L)
{
    int objectId = lua_tointeger(L, 1);
    int alertLevel = lua_tointeger(L, 2);
    CGameObject *object = CLevel::GetLevel()->FindObject(objectId);
    if (object) {
        CSoldierAIComponent *soldier = static_cast<CSoldierAIComponent *>(object->GetComponent(COMPONENT_SOLDIER_AI));
        if (soldier)
            soldier->m_unk_7C = alertLevel;
    }
    return 0;
}

int SetTergetableForPlayer(lua_State *state)
{
    int number = lua_tointeger(state, 1);
    CGameObject *object = CLevel::GetLevel()->FindObject(number);
    if (object) {
        object->GetComponent(0x11);
    }
    return 0;
}

int EnableAI(lua_State *L)
{
    int objectId = lua_tointeger(L, 1);
    bool enable = lua_toboolean(L, 2) != 0;
    CGameObject *object = CLevel::GetLevel()->FindObject(objectId);
    if (object && object->m_unk_EC)
        object->m_unk_EC->EnableAutomat(enable);
    return 0;
}

int SetShootTarget(lua_State *state)
{
    CGameObject *gameObject;
    int number = lua_tointeger(state, 1);
    int number2 = lua_tointeger(state, 2);
    CGameObject *gameObject2 = CLevel::GetLevel()->FindObject(number);
    if (gameObject2 != 0 && gameObject2->m_awarenessComponent) {
        if (number2) {
            gameObject = CLevel::GetLevel()->FindObject(number2);
        } else {
            gameObject = 0;
        }
        reinterpret_cast<CGameObject **>(gameObject2->m_awarenessComponent)[0x1f] = gameObject;
    }
    return 0;
}

int ResetStateAutomat(lua_State *L)
{
    CGameObject *object = CLevel::GetLevel()->FindObject(lua_tointeger(L, 1));
    if (object && object->m_unk_EC)
        object->m_unk_EC->ResetComponent();
    return 0;
}

int SetMaxSpawnedEnemies(lua_State *state)
{
    int number = lua_tointeger(state, 1);
    CLevel::GetLevel()->m_unk_254 = number;
    return 0;
}

int EnableDeathCam(lua_State *state)
{
    int number = lua_toboolean(state, 1);
    CLevel::GetLevel()->m_unk_16A = number != 0;
    return 0;
}

int SetZNear(lua_State *L)
{
    float distance = lua_tonumber(L, 1);
    CGameCamera::ZNEAR = distance;
    g_device->m_unk_1C->m_cameraSceneNode->setNearValue(distance);
    return 0;
}

int ChangeDefaultFov(lua_State *L)
{
    CGameCamera::FOV = lua_tonumber(L, 1);
    return 0;
}

int SetActionMusicState(lua_State *state)
{
    int number = lua_toboolean(state, 1);
    SoundStateManager::GetInstance()->EnableActionState(number != 0);
    return 0;
}

int RestoreDefaultFov(lua_State *L)
{
    CGameCamera::FOV = CGameCamera::DEFAULT_FOV;
    return 0;
}

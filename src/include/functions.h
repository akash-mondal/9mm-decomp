#pragma once
// Free functions with a C++ name, by namespace.
#include "all.h"
int S_GetTime(); // 0x28a0
void FLASH_DBG(int, char *, ...); // 0x1032a
void RemoveUppercaseAccentsUTF8(char *); // 0x1293d
void ToUpperUTF8(char *); // 0x12a6a
void GXCharRemoveUppercaseAccents(unsigned short *); // 0x12b76
void GXCharToChar(char *, const char *, bool); // 0x12bbd
void GetStringForKeycode(char *, int); // 0x12c23
void FormatNumber(char *, int, int, bool); // 0x12d63
int itoa(int, char *); // 0x12eeb
int getRand(); // 0x2174a
const glitch::scene::ISceneNode *GetColladaNodeFromVisualScene(const char *, const glitch::scene::ISceneNode *); // 0x21766
const glitch::scene::ISceneNode *GetColladaCameraFromVisualScene(const glitch::scene::ISceneNode *, const char *); // 0x217e1
int random(int); // 0x21867
int random(int, int); // 0x21899
float getRand(float, float); // 0x218d1
int getRand(int, int); // 0x2191d
gameswf::tu_string GetConfigValue(const char *, const char *); // 0x21960
void DebugRenderTriangle(const glitch::core::triangle3df &, const glitch::video::SColor &); // 0x21a2b
void SetRimlightIntensity(glitch::scene::ISceneNode *, float); // 0x21bc3
void ScaleRimlightIntensity(glitch::scene::ISceneNode *, float); // 0x21d42
void DebugRenderLine(const glitch::core::line3df &, const glitch::video::SColor &, bool); // 0x21ec6
void SetRimlightTexture(glitch::scene::ISceneNode *, const char *); // 0x22031
void DebugRenderTriangle2(const glitch::core::triangle3df &, const glitch::video::SColor &); // 0x22254
int detectKeyboardDistribution(); // 0x2705e
void fs_read_func(void *, int, void *); // 0x291d7
void SwfFree(void *); // 0x291f4
int SwfAlloc(unsigned long, swf::MemHint); // 0x291fd
bool fs_close_func(void *); // 0x2920d
bool fs_get_eof_func(void *); // 0x2924f
void fs_tell_func(const void *); // 0x292a8
int fs_seek_to_end_func(void *); // 0x292e9
int fs_seek_func(int, void *); // 0x2934b
void *fs_open_func(const char *, const char *); // 0x293a1
void fs_write_func(const void *, int, void *); // 0x29421
bool get_fontfile(const char *, bool, bool, char *, int); // 0x2946e
bool isWifiEnabled(); // 0x3f1a9
void GlitchFree(void *); // 0x3f3fe
int GlitchAlloc(unsigned long, glitch::memory::E_MEMORY_HINT, int, const char *, int); // 0x3f407
int VoxAlloc(unsigned long, const char *, const char *, int); // 0x3f43e
void *GlitchAlloc(unsigned long, glitch::memory::E_MEMORY_HINT); // 0x3f46f
void *VoxAlloc(unsigned long); // 0x3f4a6
void VoxFree(void *) throw(); // 0x3f4c1
void *VoxAlloc(unsigned long, vox::VoxMemHint); // 0x3f4ca
glitch::core::vector2df GetWordSlotPos(int); // 0x67120
void PlayFailureSound(); // 0x67929
void PlaySuccessSound(); // 0x679ab
void PlayBeginSound(); // 0x67d87
int IntRemap1(int, int, int, int, int); // 0x6c172
float LinearUpFlatDown(float, float, float, float, float); // 0x6c216
void DECODE_XOR32(char *, unsigned int, char *, unsigned int); // 0x79fea
void ClosestPointPointSegment(const glitch::core::vector3df &, const glitch::core::vector3df &, const glitch::core::vector3df &, float &, glitch::core::vector3df &); // 0x7c005
float ClosestPointSegmentSegment(const glitch::core::vector3df &, const glitch::core::vector3df &, const glitch::core::vector3df &, const glitch::core::vector3df &, float &, float &, glitch::core::vector3df &, glitch::core::vector3df &); // 0x7c117
void AnimationEventCallback(const glitch::collada::STriggeredEvent &, void *); // 0x848ef
int GetCurrentResolutionIndex(); // 0x9d923
void RegisterEnums(lua_State *); // 0xf1bcf
void *ReloadComponentTemplate(void *, int, CMemoryStream *); // 0xf4acf
CComponentBuiltinCollisionPlane *GenerateComponentTemplate(int, CMemoryStream *); // 0xf5030
void lua_stackDump(lua_State *); // 0x1015a2
bool LuaAllocator(void *, void *, unsigned long, unsigned long); // 0x10185e
bool RestoreDefaultFov(lua_State *); // 0x102f8f
bool SetActionMusicState(lua_State *); // 0x102fa4
bool ChangeDefaultFov(lua_State *); // 0x102fe0
bool SetZNear(lua_State *); // 0x10300e
bool EnableDeathCam(lua_State *); // 0x10305d
bool SetMaxSpawnedEnemies(lua_State *); // 0x10308f
bool ResetStateAutomat(lua_State *); // 0x1030be
bool SetShootTarget(lua_State *); // 0x103109
bool EnableAI(lua_State *); // 0x10318f
bool SetTergetableForPlayer(lua_State *); // 0x1031f9
bool SetAlertLevel(lua_State *); // 0x103242
bool EndCinematicObject(lua_State *); // 0x1032a6
bool HideFingerSlideTrace(lua_State *); // 0x103333
bool StartFootsteps(lua_State *); // 0x10334a
bool ForceNoAim(lua_State *); // 0x1033c0
bool ActionStateIsOn(lua_State *); // 0x103431
bool EnemyShotsWereFired(lua_State *); // 0x103455
bool DebugVersion(lua_State *); // 0x10347d
bool CheckMcVisibility(lua_State *); // 0x10349d
bool GetHealth(lua_State *); // 0x1034f1
bool ForceWalkAnim(lua_State *); // 0x10358f
bool SetRimlightTexture(lua_State *); // 0x1035d3
bool SetRimlightIntensity(lua_State *); // 0x10363c
bool AllSpawnedEnemiesAreDead(lua_State *); // 0x1036a5
bool AllEnemiesWereSpawned(lua_State *); // 0x103708
bool SetImmortal(lua_State *); // 0x10376b
bool EnableImmortability(lua_State *); // 0x1037e1
bool SetNPCMoveSpeed(lua_State *); // 0x103867
bool ShowNPCWeapon(lua_State *); // 0x1038d2
bool NPCShoot(lua_State *); // 0x103958
bool ShowShadow(lua_State *); // 0x1039be
bool ForceMCToWalk(lua_State *); // 0x103a3c
bool SnapToCollision(lua_State *); // 0x103a80
bool GetCurrentPostEffect(lua_State *); // 0x103ac1
bool GetNextHighwaySign(lua_State *); // 0x103ae8
void LoadZoneGroup(lua_State *); // 0x103b4d
bool IsDead(lua_State *); // 0x103bdf
bool Checkpoint(lua_State *); // 0x103c38
bool DettachObject(lua_State *); // 0x103ca5
bool AttachObject(lua_State *); // 0x103ce6
bool SwitchToWeapon(lua_State *); // 0x103daa
bool SwitchToBeretta(lua_State *); // 0x103e06
bool SetDesaturationValue(lua_State *); // 0x103e35
bool StopPostEffect(lua_State *); // 0x103e6d
bool StartPostEffect(lua_State *); // 0x103e94
bool EnablePlayerRotate(lua_State *); // 0x103ec9
bool DoorIsAutoClosed(lua_State *); // 0x103f10
bool DoorIsEnabled(lua_State *); // 0x103f7d
bool DoorIsLocked(lua_State *); // 0x103fea
bool DoorIsOpened(lua_State *); // 0x104057
bool DoorAutoClose(lua_State *); // 0x1040c4
bool DoorEnable(lua_State *); // 0x10413a
bool DoorLock(lua_State *); // 0x1041b0
bool RotateHeadTo(lua_State *); // 0x104226
bool MCForwardJump(lua_State *); // 0x1042c0
void WaitDogFight(lua_State *); // 0x104344
bool StartRollingBarrel(lua_State *); // 0x104384
void WaitForHighwaySign(lua_State *); // 0x1043d9
void RunQuickTapMinigame(lua_State *); // 0x10447f
bool EnableMinigame(lua_State *); // 0x104558
bool SetSpecialJumpState(lua_State *); // 0x10459c
bool SetFirstWaypoint(lua_State *); // 0x104628
bool SetObjective(lua_State *); // 0x10467c
bool ResetFog(lua_State *); // 0x1046dc
bool SetFogDistance(lua_State *); // 0x1046f3
void EndLevel(lua_State *); // 0x104751
bool SetSoundPlayCursor(lua_State *); // 0x1047d0
bool HideMessages(lua_State *); // 0x10485a
bool GiveUp(lua_State *); // 0x104871
bool EnableSkybox(lua_State *); // 0x1048b2
bool Disable(lua_State *); // 0x10490b
void HideObject(lua_State *); // 0x104954
bool Enable(lua_State *); // 0x10495d
void ShowObject(lua_State *); // 0x1049a6
bool ResetPlayerCamera(lua_State *); // 0x1049af
bool ForceMCToAim(lua_State *); // 0x104a01
bool PlayAnimation(lua_State *); // 0x104a3e
bool UnpauseObjectRotation(lua_State *); // 0x104b76
bool PauseObjectRotation(lua_State *); // 0x104bcb
bool UnpauseObjectMotion(lua_State *); // 0x104c20
bool PauseObjectMotion(lua_State *); // 0x104c75
bool RotateObjectRollByAngle(lua_State *); // 0x104cca
bool RotateObjectPitchByAngle(lua_State *); // 0x104d5d
bool RotateObjectYawByAngle(lua_State *); // 0x104df0
bool RotateRollObjectToObject(lua_State *); // 0x104e83
bool RotatePitchObjectToObject(lua_State *); // 0x104f30
bool RotateYawObjectToObject(lua_State *); // 0x104fdd
bool ObjectRotateRoll(lua_State *); // 0x10508a
bool ObjectRotatePitch(lua_State *); // 0x1050eb
bool ObjectRotateYaw(lua_State *); // 0x10514c
bool SetInterfaceTarget(lua_State *); // 0x1051ad
bool EndCinematic(lua_State *); // 0x105217
bool StartFadeAlpha(lua_State *); // 0x105264
bool StartFadeOut(lua_State *); // 0x105380
bool StartFadeIn(lua_State *); // 0x1053bd
bool SetMCAutoSprint(lua_State *); // 0x1053fa
bool SetMCAutoRun(lua_State *); // 0x10544f
bool IsPlayerCrouching(lua_State *); // 0x1054a4
bool IsPlayerSprinting(lua_State *); // 0x1054d8
bool StartCameraShake(lua_State *); // 0x10550c
bool StartIntenseCameraShake(lua_State *); // 0x1055cb
bool StartHandheldCameraShake(lua_State *); // 0x10564c
bool ShowLeftWeapon(lua_State *); // 0x1056cd
bool UnlimitedAmmoMode(lua_State *); // 0x10570f
bool SetMCWeaponVisible(lua_State *); // 0x105747
bool SetNoWeaponMode(lua_State *); // 0x1057c9
bool PlayerSetPosition(lua_State *); // 0x10585e
bool DistanceToPlayer(lua_State *); // 0x1058e6
bool StartCustomCameraShake(lua_State *); // 0x10597d
bool SetDrawDistance(lua_State *); // 0x105b44
bool CameraSwitchToPlayer(lua_State *); // 0x105b95
bool TeleportObjectToWaypoint(lua_State *); // 0x105bba
bool CameraLookToWaypoint(lua_State *); // 0x105c5e
bool PlayerLookTo(lua_State *); // 0x105d28
bool GetPlayerHealth(lua_State *); // 0x105dd4
bool GetHealth01(lua_State *); // 0x105e32
bool TextQueueAddText(lua_State *); // 0x105ec7
bool MinigameBadCopEnd(lua_State *); // 0x105f54
bool SetFogColor(lua_State *); // 0x105fa0
bool DoorOpen(lua_State *); // 0x106018
bool DisablePortal(lua_State *); // 0x106149
bool SetMCHeadRotationTarget(lua_State *); // 0x1061ba
bool SetZFar(lua_State *); // 0x106216
bool GiveDamageMC(lua_State *); // 0x106265
bool SetAnimationSpeed(lua_State *); // 0x106379
bool SendEvent(lua_State *); // 0x1063fc
bool FlashGotoFrame(lua_State *); // 0x106548
bool FlashSetVisible(lua_State *); // 0x106628
bool ShowUIHint(lua_State *); // 0x10668c
bool ShowHUDButton(lua_State *); // 0x1066e8
bool HideObjectiveText(lua_State *); // 0x106849
bool SetMCCrouching(lua_State *); // 0x10689d
bool ForceHideCrosshair(lua_State *); // 0x1068fa
bool EnableSniperMode(lua_State *); // 0x10693e
bool SetTargetObjective(lua_State *); // 0x106982
bool EnableObjectivePointer(lua_State *); // 0x106a03
bool CarryBag(lua_State *); // 0x106a6e
bool IsQuickTapMinigameSuccess(lua_State *); // 0x106c7c
bool GetNoEnemies(lua_State *); // 0x106cd3
bool MakeNoise(lua_State *); // 0x106d29
bool MinigameBadCopStart(lua_State *); // 0x106e11
bool UnlockAchievement(lua_State *); // 0x106e5d
bool IsGyroOn(lua_State *); // 0x106ec9
bool GetMinBulletTimeScale(lua_State *); // 0x106f20
bool GiveDamage(lua_State *); // 0x106f7e
bool SetSlowMotion(lua_State *); // 0x1070b9
bool SetMinBulletTimeScale(lua_State *); // 0x10715d
void MinigameButton(lua_State *); // 0x1071be
void StartCrane(lua_State *); // 0x1072a3
bool GetUsefulWordsCount(lua_State *); // 0x1073b8
bool SetInterrogationProgress(lua_State *); // 0x107419
bool StopInterrogation(lua_State *); // 0x10749e
bool StartInterrogation(lua_State *); // 0x1074e7
bool IsMinigameTimeout(lua_State *); // 0x107619
bool IsMinigameSuccess(lua_State *); // 0x107677
bool EnablePortal(lua_State *); // 0x1076d5
bool EnableAltNavMesh(lua_State *); // 0x107746
bool StopAllSounds(lua_State *); // 0x1077d4
bool TeleportPlayerToZone(lua_State *); // 0x107825
void PlayerMoveToSpawnpoint(lua_State *); // 0x10792e
bool CleanupEnemiesInZones(lua_State *); // 0x107937
bool DespawnEnemies(lua_State *); // 0x107a1a
bool KillAllEnabledEnemies(lua_State *); // 0x107a9a
bool RemoveOcclusion(lua_State *); // 0x107ba8
bool AddOcclusion(lua_State *); // 0x107c98
bool GetSoundPlayCursor(lua_State *); // 0x107d88
bool StopSound(lua_State *); // 0x107e18
bool SetVolume(lua_State *); // 0x107ef0
bool PlaySoundIfNotPlaying(lua_State *); // 0x1081ea
bool SetMusicVolume(lua_State *); // 0x108305
bool SetMusicState(lua_State *); // 0x10839f
void RunMinigame(lua_State *); // 0x108434
bool StartInNewThread(lua_State *); // 0x1087aa
bool CheckIfInCinematicSkipMode(); // 0x108857
bool TypeWriterAddText(lua_State *); // 0x1088a9
bool WaitForAnimationEnd(lua_State *); // 0x10890d
bool WaitForAnimationEvent(lua_State *); // 0x1089a7
bool WaitForObjectEvent(lua_State *); // 0x108a36
bool WaitForEvent(lua_State *); // 0x108ac5
bool PlayEffectOnObjectNode(lua_State *); // 0x108b95
bool PlayEffectOnObject(lua_State *); // 0x108d31
bool StartEffect(lua_State *); // 0x108ec6
bool PlaySound(lua_State *); // 0x108f3a
bool PlaySoundAtObjectDynamic(lua_State *); // 0x108fd6
bool PlaySoundAtObject(lua_State *); // 0x10904b
bool PlaySoundAtPosition(lua_State *); // 0x109112
bool ShowStatusMessage(lua_State *); // 0x1091f9
bool ShowQuickHint(lua_State *); // 0x109269
bool ShowMessageEx(lua_State *); // 0x109308
bool ShowMessage(lua_State *); // 0x1093d5
bool PlayMCAnimation(lua_State *); // 0x1094cc
bool PlayMCBlockingAnimation(lua_State *); // 0x1095a8
bool PlayAnimationWait(lua_State *); // 0x1096cd
bool PlayCameraAnim(lua_State *); // 0x1097ab
bool StartCinematicObject(lua_State *); // 0x109cfb
bool StartCinematic(lua_State *); // 0x109e06
bool WaitForMCNormalState(lua_State *); // 0x109e79
bool WaitForLookAround(lua_State *); // 0x109ed8
bool WaitForButtonPress(lua_State *); // 0x109f88
bool WaitObjectMotion(lua_State *); // 0x10a024
bool WaitObjectToDie(lua_State *); // 0x10a0c2
bool WaitObjectRotation(lua_State *); // 0x10a160
bool Wait(lua_State *); // 0x10a1fe
void RegisterScriptFunctions(); // 0x10a262
bool AreNodesNameEqual(const char *, const char *); // 0x11a90a
int GetLevelInfoSP(int); // 0x153fd9
struct SLevelInfoMP;
const SLevelInfoMP *GetLevelInfoMP(int); // 0x153feb
int GetIGMLevelInfoMP(int); // 0x153ffd
const SWeaponSelectData *GetWeaponPrimWeaponInfoIGM(int); // 0x159071
const SWeaponSelectData *GetWeaponSecWeaponInfoIGM(int); // 0x159083
const SSkillData *GetSkillInfoIGM(int); // 0x159095
int GetSkillReqFromShopID(int); // 0x1590a3
std::string IntToString(int); // 0x1590d0
const char *GetWeaponNotificationIconById(int); // 0x159141
template<typename M0, typename M1> M0 binary_find(M0, M0, M1); // 0x15b2fc
bool compare(const SortData &, const SortData &); // 0x15f02e
void GLLGoOnline(); // 0x17d7df
int GLLSendInviteMessage(); // 0x17d9bb
void GoToPrevFlashMenuInStack(const char *, const char *); // 0x1836a9
const char *ReturnRightIgmMenuName(); // 0x1861d1
void ReturnToGame(); // 0x18622c
const std::string *GetAmmoItemInfoIGM(int); // 0x1a090b
const std::string *GetExplosiveAmmoItemInfoIGM(int); // 0x1a091b
const std::string *GetProtectionItemInfoIGM(int); // 0x1a092b
const std::string *GetSpecialItemInfoIGM(int); // 0x1a093b
const std::string *GetExtendedMagItemInfoIGM(int); // 0x1a094b
const std::string *GetCoinItemInfoIGM(int); // 0x1a095b
const std::string *GetUnlockPistolsInfoIGM(int); // 0x1a096a
int GetUnlockPistolsDescriptionsIGM(int); // 0x1a097a
const std::string *GetUnlockShotgunsInfoIGM(int); // 0x1a098c
int GetUnlockShotgunsDescriptionsIGM(int); // 0x1a099c
const std::string *GetUnlockSmgsInfoIGM(int); // 0x1a09ae
int GetUnlockSmgsDescriptionsIGM(int); // 0x1a09be
const std::string *GetUnlockAssaultRiflesInfoIGM(int); // 0x1a09d0
int GetUnlockAssaultRiflesDescriptionsIGM(int); // 0x1a09e0
const std::string *GetUnlockSkillsInfoIGM(int); // 0x1a09f2
glitch::collada::CSceneNodeAnimator *ConstructColladaAnimator(const char *); // 0x1aaa1a
CBoxSceneNode *ConstructColladaScene(const char *); // 0x1aaa36
int GetFootstepSoundEvent(int, bool); // 0x1b53d1
bool UpdateIGP(); // 0x1b5ef1
bool IsInGLLive(); // 0x1b5f02
void ChangeGameResolution(int); // 0x1b5f88
unsigned int GetCurrentGameResolution(); // 0x1b5fb2
void SetBlackScreen(bool); // 0x1b5fe9
void setWindowLevelToNormal(); // 0x1b6017
void UpdateGameResolutionPreference(); // 0x1b603a
void OpenGlLive(); // 0x1b6058
void OpenIGP(); // 0x1b607b
void SetResourcePathASCII(char *, int); // 0x1b6125
void StoreFullScreenValue(); // 0x1b7aa9
unsigned int DisplayBitsPerPixelForMode(CGDisplayMode *); // 0x1b7adf
void ChangeSystemResolution(int, int); // 0x1b7b67
void GetDeviceLanguage(char *); // 0x1b82d8
int GetGameLanguage(); // 0x1b8354
glitch::core::stringw *decodeString(const char *); // 0x1b83c4
glitch::core::stringw *encodeString(const char *); // 0x1b8556
void UpdateSystem(); // 0x1b86d4
void IGPSendGameInfo(bool); // 0x1b86e8
void InitSavePath(); // 0x1b891f
glitch::core::stringw *GetSupportedResolutions(int &); // 0x1b924d
int GetResolutionIndex(); // 0x1b93ff
float GetDeviceScaleFactor(); // 0x1bf4ff
void CloseApp(); // 0x1bf50a
void SendPOST(char *, char *); // 0x1bf9e3
void ProccessDPadInput(int); // 0x1c0aa7
int timeToSleep(); // 0x1c0b4c
int SystemIdleTime(); // 0x1c1177
bool Is1024x768Res(); // 0x1c163f
bool IsHighGraphicsDevice(); // 0x1c1785
char *STRTRIM(char *); // 0x1c59b8
double _GetTime(); // 0x1d8617
bool mpc_read(mpc_reader_t *, void *, int); // 0x1e0370
bool mpc_seek(mpc_reader_t *, int); // 0x1e038f
bool mpc_tell(mpc_reader_t *); // 0x1e03c2
bool mpc_getsize(mpc_reader_t *); // 0x1e03de
bool mpc_canseek(mpc_reader_t *); // 0x1e0401
int fgetc(vox::StreamCursorInterface *); // 0x1e401a
int fread(void *, unsigned long, unsigned long, vox::StreamCursorInterface *); // 0x1e4049
int ftell(vox::StreamCursorInterface *); // 0x1e407f
int fseek(vox::StreamCursorInterface *, int, int); // 0x1e4098
bool fclose(vox::StreamCursorInterface *); // 0x1e4107
bool point_compare(const void *, const void *); // 0x1e9cf4
glitch::core::aabbox3df stb_vorbis_get_info(stb_vorbis *); // 0x1e9fa9
void stb_vorbis_close(stb_vorbis *); // 0x1ec6bb
int stb_vorbis_stream_length_in_samples(stb_vorbis *); // 0x1ecaed
int stb_vorbis_get_frame_float(stb_vorbis *, int *, float ***); // 0x1f163c
int stb_vorbis_get_samples_float_interleaved(stb_vorbis *, int, float *, int); // 0x1f16e3
int stb_vorbis_get_samples_short_interleaved(stb_vorbis *, int, short *, int); // 0x1f17bb
stb_vorbis *stb_vorbis_open_file_section(vox::StreamCursorInterface *, int, int *, stb_vorbis_alloc *, unsigned int); // 0x1f18b9
stb_vorbis *stb_vorbis_open_file(vox::StreamCursorInterface *, int, int *, stb_vorbis_alloc *); // 0x1f197f
void stb_vorbis_seek_start(stb_vorbis *); // 0x1f19ff
void XP_API_TOLOWER(const char *, char *); // 0x2111c7
glitch::core::stringw *SSEncDec_ByteArray2Blob(unsigned char *, int); // 0x211426
glitch::core::stringw *SSEncDec_String2Blob(char *); // 0x211523
void threadfun(void *); // 0x216d5c
void GetSystemInfo(char **, char **); // 0x219297
int GetMSTime(); // 0x219363
void GetSaveFilePath(char *, const char *); // 0x2193a4
void operator delete[](void *); // 0x2f36c3
void operator delete(void *); // 0x2f36cc
void *operator new[](unsigned long); // 0x2f36d5
void *operator new(unsigned long); // 0x2f36f0
int GetDictionaryLong(const __CFDictionary *, const void *); // 0x399e00
bool GetDictionaryBoolean(const __CFDictionary *, const void *); // 0x399e41
void PVRTCDecompress(const void *, int, int, int, unsigned char *); // 0x3c1303
bool CanHandleMouseEvent(gameswf::character *); // 0x43099b
bool sprite_can_handle_mouse_event_callback(gameswf::character *); // 0x4309fe
int GetLocalPosition(gameswf::character *, float, float); // 0x431304
bool __gl_vertLeq(GLUvertex *, GLUvertex *); // 0x43d75e
double __gl_edgeEval(GLUvertex *, GLUvertex *, GLUvertex *); // 0x43d798
double __gl_edgeSign(GLUvertex *, GLUvertex *, GLUvertex *); // 0x43d81c
double __gl_transEval(GLUvertex *, GLUvertex *, GLUvertex *); // 0x43d87d
void __gl_edgeIntersect(GLUvertex *, GLUvertex *, GLUvertex *, GLUvertex *, GLUvertex *); // 0x43d901
int __gl_dictListSearch(DictList *, void *); // 0x43dfa7
void __gl_dictListDelete(DictList *, DictListNode *); // 0x43dfe0
void __gl_dictListDeleteDict(DictList *); // 0x43dffe
int __gl_dictListInsertBefore(DictList *, DictListNode *, void *); // 0x43e02b
DictList *__gl_dictListNewDict(void *, int (*)(void *, void *, void *)); // 0x43e091
int __gl_meshSetWindingNumber(GLUmesh *, int, char); // 0x43e0c7
void __gl_meshDiscardExterior(GLUmesh *); // 0x43e136
int __gl_meshTessellateMonoRegion(GLUface *); // 0x43e166
int __gl_meshTessellateInterior(GLUmesh *); // 0x43e36c
void __gl_noBeginData(int, void *); // 0x43e3c8
void __gl_noEdgeFlagData(char, void *); // 0x43e3cd
void __gl_noVertexData(void *, void *); // 0x43e3d2
void __gl_noEndData(void *); // 0x43e3d7
void __gl_noErrorData(int, void *); // 0x43e3dc
void __gl_noCombineData(double *, void **, float *, void **, void *); // 0x43e3e1
void gluTessProperty(GLUtesselator *, int, double); // 0x43e3e6
void gluTessCallback(GLUtesselator *, int, void (*)()); // 0x43e4b9
GLUtesselator *gluNewTess(); // 0x43e70a
void gluTessEndPolygon(GLUtesselator *); // 0x43e98a
void gluTessEndContour(GLUtesselator *); // 0x43eb96
void gluTessBeginContour(GLUtesselator *); // 0x43ebbd
void gluTessBeginPolygon(GLUtesselator *, void *); // 0x43ebfc
void gluTessVertex(GLUtesselator *, double *, void *); // 0x43ec42
void gluDeleteTess(GLUtesselator *); // 0x43ed91
int __gl_computeInterior(GLUtesselator *); // 0x440709
void __gl_renderBoundary(GLUtesselator *, GLUmesh *); // 0x440d1b
bool __gl_renderCache(GLUtesselator *); // 0x440f79
void __gl_renderMesh(GLUtesselator *, GLUmesh *); // 0x44117b
int __gl_pqHeapExtractMin(PriorityQHeap *); // 0x4416ab
void __gl_pqHeapDelete(PriorityQHeap *, long); // 0x441716
int __gl_pqSortExtractMin(PriorityQSort *); // 0x4417cd
int __gl_pqSortMinimum(PriorityQSort *); // 0x44185e
void __gl_pqSortDelete(PriorityQSort *, long); // 0x4418c1
long __gl_pqHeapInsert(PriorityQHeap *, void *); // 0x441903
int __gl_pqSortInsert(PriorityQSort *, void *); // 0x4419c2
void __gl_pqHeapDeletePriorityQ(PriorityQHeap *); // 0x441a4d
void __gl_pqSortDeletePriorityQ(PriorityQSort *); // 0x441a79
int __gl_pqHeapNewPriorityQ(int (*)(void *, void *)); // 0x441abc
PriorityQSort *__gl_pqSortNewPriorityQ(int (*)(void *, void *)); // 0x441b4f
int __gl_pqSortInit(PriorityQSort *); // 0x441bc6
void __gl_meshDeleteMesh(GLUmesh *); // 0x441e73
int __gl_meshNewMesh(); // 0x441ed2
GLUhalfEdge *__gl_meshAddEdgeVertex(GLUhalfEdge *); // 0x442035
GLUhalfEdge *__gl_meshSplitEdge(GLUhalfEdge *); // 0x4420d4
GLUhalfEdge *__gl_meshMakeEdge(GLUmesh *); // 0x44216d
int __gl_meshSplice(GLUhalfEdge *, GLUhalfEdge *); // 0x442284
GLUhalfEdge *__gl_meshConnect(GLUhalfEdge *, GLUhalfEdge *); // 0x4423d6
void __gl_meshZapFace(GLUface *); // 0x442507
int __gl_meshDelete(GLUhalfEdge *); // 0x442632
void __gl_projectPolygon(GLUtesselator *); // 0x442892
void *operator new(unsigned long, swf::MemHint); // 0x442d6b
void *operator new[](unsigned long, swf::MemHint); // 0x442dd2
namespace Menus {
void SetAlternativeTouchZone(FlashButton *, const char *); // 0x48f6b
void ConcatenateArmorLostMessage(std::string &, char *, char *); // 0x54831
void OnCoinsEarned(int); // 0x56968
void OnArmorEquipped(int); // 0x5699e
void OnArmorHit(); // 0x59783
void OnAchievementEarned(int); // 0x5b935
void ShowTransactionFailedMessage(int); // 0x5efdc
void ShowTransactionSuccessfulMessage(); // 0x5f033
void MakeMultiplayerSummary(int, bool); // 0x1ac768
void MakeSingleplayerSummary(); // 0x1ac784
}
namespace {
void CalculateMonies(); // 0x181a02
void CalculateCosts(); // 0x181a81
}
namespace gameswf {
gameswf::as_c_function *array_init(gameswf::player *); // 0x3d2f94
void as_array_slice(const gameswf::fn_call &); // 0x3d3288
void as_global_array_ctor(const gameswf::fn_call &); // 0x3d3405
void as_array_unshift(const gameswf::fn_call &); // 0x3d3588
void as_array_shift(const gameswf::fn_call &); // 0x3d367a
void as_array_reverse(const gameswf::fn_call &); // 0x3d36fd
int as_array_join(const gameswf::fn_call &); // 0x3d37c5
void as_array_concat(const gameswf::fn_call &); // 0x3d3913
void as_array_pop(const gameswf::fn_call &); // 0x3d3a7b
void as_array_push(const gameswf::fn_call &); // 0x3d3ada
int as_array_tostring(const gameswf::fn_call &); // 0x3d3b60
void as_array_length(const gameswf::fn_call &); // 0x3d3bf3
void as_array_splice(const gameswf::fn_call &); // 0x3d3c3f
void as_array_sort(const gameswf::fn_call &); // 0x3d3e7c
void as_boolean_valueof(const gameswf::fn_call &); // 0x3d57cb
void as_boolean_to_string(const gameswf::fn_call &); // 0x3d57d0
void as_global_boolean_ctor(const gameswf::fn_call &); // 0x3d5808
gameswf::as_object *broadcaster_init(gameswf::player *); // 0x3d5c19
int as_broadcast_addlistener(const gameswf::fn_call &); // 0x3d5cd6
int as_broadcast_removelistener(const gameswf::fn_call &); // 0x3d5dbb
void as_broadcaster_initialize(const gameswf::fn_call &); // 0x3d5e9f
int as_broadcast_sendmessage(const gameswf::fn_call &); // 0x3d6136
template<typename M0> void destruct(const M0 *); // 0x3d6218
void as_global_color_ctor(const gameswf::fn_call &); // 0x3d6633
void as_color_getRGB(const gameswf::fn_call &); // 0x3d66f9
void as_color_setRGB(const gameswf::fn_call &); // 0x3d67f4
void as_color_settransform(const gameswf::fn_call &); // 0x3d6978
void as_color_gettransform(const gameswf::fn_call &); // 0x3d6f7e
void as_global_color_transform_ctor(const gameswf::fn_call &); // 0x3d7747
unsigned int get_color_transform_member(const gameswf::tu_stringi &); // 0x3d79db
void as_date_getfullyear(const gameswf::fn_call &); // 0x3d8656
void as_global_date_ctor(const gameswf::fn_call &); // 0x3d8b6d
void as_date_getday(const gameswf::fn_call &); // 0x3d8be1
void as_date_getdate(const gameswf::fn_call &); // 0x3d8c39
void as_date_getyear(const gameswf::fn_call &); // 0x3d8c91
void as_date_gettime(const gameswf::fn_call &); // 0x3d8ce9
void as_date_getseconds(const gameswf::fn_call &); // 0x3d8d72
void as_date_getmonth(const gameswf::fn_call &); // 0x3d8dca
void as_date_getminutes(const gameswf::fn_call &); // 0x3d8e22
void as_date_getmilli(const gameswf::fn_call &); // 0x3d8e7a
void as_date_gethours(const gameswf::fn_call &); // 0x3d8ed2
gameswf::as_event *event_init(gameswf::player *); // 0x3d8fd5
gameswf::as_object *flash_init(gameswf::player *); // 0x3d90fa
gameswf::as_object *geom_init(gameswf::player *); // 0x3d921d
void as_global_get_active_controller(const gameswf::fn_call &); // 0x3d9410
void as_global_clearinterval(const gameswf::fn_call &); // 0x3d943d
int as_global_trace(const gameswf::fn_call &); // 0x3d948f
int as_global_setinterval(const gameswf::fn_call &); // 0x3d9520
int as_global_get_version(const gameswf::fn_call &); // 0x3d9725
void as_global_assetpropflags(const gameswf::fn_call &); // 0x3d9795
void key_is_toggled(const gameswf::fn_call &); // 0x3d9b09
void key_is_down(const gameswf::fn_call &); // 0x3d9b26
void key_get_code(const gameswf::fn_call &); // 0x3d9be5
void key_get_ascii(const gameswf::fn_call &); // 0x3d9c31
void key_remove_listener(const gameswf::fn_call &); // 0x3d9c99
void key_add_listener(const gameswf::fn_call &); // 0x3d9d0c
gameswf::as_key *key_init(gameswf::player *); // 0x3d9d8a
void math_random(const gameswf::fn_call &); // 0x3dab8a
void math_acos(const gameswf::fn_call &); // 0x3dabd1
void math_fabs(const gameswf::fn_call &); // 0x3dac0d
void math_round(const gameswf::fn_call &); // 0x3dac53
void math_pow(const gameswf::fn_call &); // 0x3daca1
void math_min(const gameswf::fn_call &); // 0x3dad02
void math_max(const gameswf::fn_call &); // 0x3dad5f
void math_atan2(const gameswf::fn_call &); // 0x3dadbc
void math_tan(const gameswf::fn_call &); // 0x3dae1d
void math_sqrt(const gameswf::fn_call &); // 0x3dae59
void math_sin(const gameswf::fn_call &); // 0x3dae97
void math_log(const gameswf::fn_call &); // 0x3daed3
void math_floor(const gameswf::fn_call &); // 0x3daf0f
void math_exp(const gameswf::fn_call &); // 0x3daf4b
void math_cos(const gameswf::fn_call &); // 0x3daf87
void math_ceil(const gameswf::fn_call &); // 0x3dafc3
void math_atan(const gameswf::fn_call &); // 0x3dafff
void math_asin(const gameswf::fn_call &); // 0x3db03b
gameswf::as_object *math_init(gameswf::player *); // 0x3db077
void as_global_matrix_ctor(const gameswf::fn_call &); // 0x3dc0c7
void as_matrix_transformPoint(const gameswf::fn_call &); // 0x3dc2d7
void as_matrix_translate(const gameswf::fn_call &); // 0x3dc42e
void as_matrix_rotate(const gameswf::fn_call &); // 0x3dc578
void as_matrix_clone(const gameswf::fn_call &); // 0x3dc657
void as_matrix_concat(const gameswf::fn_call &); // 0x3dc735
void as_matrix_scale(const gameswf::fn_call &); // 0x3dc83f
void as_matrix_invert(const gameswf::fn_call &); // 0x3dc93f
void as_mcloader_addlistener(const gameswf::fn_call &); // 0x3dcaac
void as_mcloader_unloadclip(const gameswf::fn_call &); // 0x3dcb54
void as_mcloader_removelistener(const gameswf::fn_call &); // 0x3dce52
void as_global_mcloader_ctor(const gameswf::fn_call &); // 0x3dd151
int as_mcloader_getprogress(const gameswf::fn_call &); // 0x3dd1ce
void as_mcloader_loadclip(const gameswf::fn_call &); // 0x3dd3b6
gameswf::as_mouse_event *mouse_event_init(gameswf::player *); // 0x3dd9e7
void as_netconnection_connect(const gameswf::fn_call &); // 0x3ddbed
void as_global_netconnection_ctor(const gameswf::fn_call &); // 0x3ddc51
void as_global_netstream_ctor(const gameswf::fn_call &); // 0x3ddd10
void as_number_valueof(const gameswf::fn_call &); // 0x3ddd20
void as_global_parse_float(const gameswf::fn_call &); // 0x3ddd25
void as_global_number_ctor(const gameswf::fn_call &); // 0x3ddd8e
void as_global_isnan(const gameswf::fn_call &); // 0x3dddda
void as_number_to_string(const gameswf::fn_call &); // 0x3dde32
void as_global_parse_int(const gameswf::fn_call &); // 0x3de007
void as_global_point_ctor(const gameswf::fn_call &); // 0x3de2a1
void as_point_normalize(const gameswf::fn_call &); // 0x3de50d
void as_point_add(const gameswf::fn_call &); // 0x3de5b5
void as_point_subtract(const gameswf::fn_call &); // 0x3de6e0
void as_selection_setfocus(const gameswf::fn_call &); // 0x3de86d
gameswf::as_selection *selection_init(gameswf::player *); // 0x3de925
void sound_stop(const gameswf::fn_call &); // 0x3dea48
void sound_load(const gameswf::fn_call &); // 0x3dea99
void sound_volume(const gameswf::fn_call &); // 0x3debee
void get_position(const gameswf::fn_call &); // 0x3dec89
void sound_start(const gameswf::fn_call &); // 0x3decf4
int sound_attach(const gameswf::fn_call &); // 0x3ded89
void as_global_sound_ctor(const gameswf::fn_call &); // 0x3deee2
void string_to_string(const gameswf::fn_call &); // 0x3df3c5
bool string_to_number(int *, const char *); // 0x3df3ee
bool string_to_number(double *, const char *); // 0x3df432
void string_length(const gameswf::fn_call &); // 0x3df46e
int as_global_string_ctor(const gameswf::fn_call &); // 0x3df4ab
int string_to_uppercase(const gameswf::fn_call &); // 0x3df550
int string_to_lowercase(const gameswf::fn_call &); // 0x3df5c9
void string_from_char_code(const gameswf::fn_call &); // 0x3df642
int string_concat(const gameswf::fn_call &); // 0x3df72a
void string_slice(const gameswf::fn_call &); // 0x3df801
void string_last_index_of(const gameswf::fn_call &); // 0x3df92e
void string_index_of(const gameswf::fn_call &); // 0x3df9f8
void string_char_code_at(const gameswf::fn_call &); // 0x3dfaac
void string_char_at(const gameswf::fn_call &); // 0x3dfb71
int string_substring(const gameswf::fn_call &); // 0x3dfc4e
int string_substr(const gameswf::fn_call &); // 0x3dfd78
void string_split(const gameswf::fn_call &); // 0x3dfe9f
void as_global_textformat_ctor(const gameswf::fn_call &); // 0x3e0267
void as_global_transform_ctor(const gameswf::fn_call &); // 0x3e0f73
template<typename M0> void encode_utf8_from_wchar_generic(gameswf::tu_string *, const M0 *); // 0x3e160c
void edges_intersect_sub(int *, int *, const gameswf::vec2<float> &, const gameswf::vec2<float> &, const gameswf::vec2<float> &, const gameswf::vec2<float> &); // 0x3e17e6
template<typename M0> void destructa(const M0 *, unsigned long); // 0x3e294c
template<typename M0> void grid_index_pick_good_grid_size(int *, int *, const gameswf::index_box<M0> &, int, float); // 0x3e348c
gameswf::as_value call_method(const gameswf::as_value &, gameswf::as_environment *, const gameswf::as_value &, int, int, const char *); // 0x3e7074
void do_action_loader(gameswf::stream *, int, gameswf::movie_definition_sub *); // 0x3e734f
void do_init_action_loader(gameswf::stream *, int, gameswf::movie_definition_sub *); // 0x3e73b7
gameswf::tu_string call_method(gameswf::as_environment *, gameswf::as_object *, const char *, const gameswf::as_value *, int); // 0x3e76b5
int call_method_parsed(gameswf::as_environment *, gameswf::as_object *, const char *, const char *, char *); // 0x3e7866
template<typename M0> void swap(M0 *, M0 *); // 0x3ece0c
void sprite_loadmovie(const gameswf::fn_call &); // 0x3ed74c
void sprite_unloadmovie(const gameswf::fn_call &); // 0x3ed7b3
void transform_point(gameswf::as_object *, const gameswf::matrix &); // 0x3ed806
void as_global_movieclip_ctor(const gameswf::fn_call &); // 0x3edb51
gameswf::as_object *sprite_getptr(const gameswf::fn_call &); // 0x3edc8b
void sprite_add_script(const gameswf::fn_call &); // 0x3edceb
void sprite_line_style(const gameswf::fn_call &); // 0x3edd5f
void sprite_curve_to(const gameswf::fn_call &); // 0x3edec8
void sprite_line_to(const gameswf::fn_call &); // 0x3edfad
void sprite_move_to(const gameswf::fn_call &); // 0x3ee038
void sprite_clear(const gameswf::fn_call &); // 0x3ee0c3
void sprite_end_fill(const gameswf::fn_call &); // 0x3ee10c
void sprite_begin_fill(const gameswf::fn_call &); // 0x3ee12e
void sprite_set_fps(const gameswf::fn_call &); // 0x3ee206
void sprite_create_text_field(const gameswf::fn_call &); // 0x3ee259
void sprite_instance_at_depth(const gameswf::fn_call &); // 0x3ee38c
void sprite_getnexthighestdepth(const gameswf::fn_call &); // 0x3ee405
void sprite_create_empty_movieclip(const gameswf::fn_call &); // 0x3ee43e
void sprite_get_depth(const gameswf::fn_call &); // 0x3ee4d1
void sprite_duplicate_movieclip(const gameswf::fn_call &); // 0x3ee509
void sprite_get_bytes_total(const gameswf::fn_call &); // 0x3ee5e0
void sprite_get_bytes_loaded(const gameswf::fn_call &); // 0x3ee614
void sprite_prev_frame(const gameswf::fn_call &); // 0x3ee648
void sprite_next_frame(const gameswf::fn_call &); // 0x3ee694
void sprite_goto_and_play(const gameswf::fn_call &); // 0x3ee6ef
void sprite_stop(const gameswf::fn_call &); // 0x3ee7fb
void sprite_play(const gameswf::fn_call &); // 0x3ee821
void sprite_stop_drag(const gameswf::fn_call &); // 0x3ee847
void sprite_start_drag(const gameswf::fn_call &); // 0x3ee88c
void sprite_global_local(const gameswf::fn_call &); // 0x3ee9e7
void sprite_local_global(const gameswf::fn_call &); // 0x3eea71
void sprite_hit_test(const gameswf::fn_call &); // 0x3eeabe
void sprite_remove_movieclip(const gameswf::fn_call &); // 0x3eec8d
void sprite_swap_depths(const gameswf::fn_call &); // 0x3eecfd
void sprite_attach_movie(const gameswf::fn_call &); // 0x3eefa1
void sprite_goto_and_stop(const gameswf::fn_call &); // 0x3ef113
int sprite_get_bounds(const gameswf::fn_call &); // 0x3ef219
int read_vu30(int &, const unsigned char *); // 0x3f438b
gameswf::tu_string get_full_url(const gameswf::tu_string &, const char *); // 0x3f5c43
int get_file_type(const char *); // 0x3f5f18
void gaussian_kernel(float *, int); // 0x3f6f16
void read_filter_list(gameswf::stream *, gameswf::effect &); // 0x3f75df
bool get_fontfile(const char *, gameswf::tu_string &, bool, bool); // 0x3faa6f
void as_s_function_call(const gameswf::fn_call &); // 0x3fc9cb
bool get_verbose_parse(); // 0x3fdba6
void null_loader(gameswf::stream *, int, gameswf::movie_definition_sub *); // 0x3fdbd9
void register_texture_loader_callback(glitch::video::ITexture *(*)(const char *, int &, int &)); // 0x3fdbde
void substitute_bitmap_character(gameswf::tu_string &, gameswf::bitmap_character_def *, gameswf::movie_definition_sub *); // 0x3fdbeb
void end_loader(gameswf::stream *, int, gameswf::movie_definition_sub *); // 0x3fdcb3
void video_loader(gameswf::stream *, int, gameswf::movie_definition_sub *); // 0x3fdcd4
void define_video_loader(gameswf::stream *, int, gameswf::movie_definition_sub *); // 0x3fdcfe
void define_tabindex_loader(gameswf::stream *, int, gameswf::movie_definition_sub *); // 0x3fdd07
void jpeg_tables_loader(gameswf::stream *, int, gameswf::movie_definition_sub *); // 0x3fdd26
void sound_stream_block_loader(gameswf::stream *, int, gameswf::movie_definition_sub *); // 0x3fdd45
void define_file_attribute_loader(gameswf::stream *, int, gameswf::movie_definition_sub *); // 0x3fde19
void sound_stream_head_loader(gameswf::stream *, int, gameswf::movie_definition_sub *); // 0x3fde6f
void define_csm_textsetting_loader(gameswf::stream *, int, gameswf::movie_definition_sub *); // 0x3fdf41
void remove_object_2_loader(gameswf::stream *, int, gameswf::movie_definition_sub *); // 0x3fdfaf
void button_sound_loader(gameswf::stream *, int, gameswf::movie_definition_sub *); // 0x3fe05f
void define_font_alignzones(gameswf::stream *, int, gameswf::movie_definition_sub *); // 0x3fe0a7
void define_font_info_loader(gameswf::stream *, int, gameswf::movie_definition_sub *); // 0x3fe111
void inflate_wrapper(gameswf::tu_file *, void *, int); // 0x3fe17b
void set_background_color_loader(gameswf::stream *, int, gameswf::movie_definition_sub *); // 0x3fe25c
void ensure_loaders_registered(); // 0x3fe2c6
void execute_actions(gameswf::as_environment *, const gameswf::array<gameswf::action_buffer *> &); // 0x3fe757
void define_debug_id_loader(gameswf::stream *, int, gameswf::movie_definition_sub *); // 0x3fe789
void define_font_loader(gameswf::stream *, int, gameswf::movie_definition_sub *); // 0x3fecc4
int frame_label_loader(gameswf::stream *, int, gameswf::movie_definition_sub *); // 0x3fede0
void symbol_class_loader(gameswf::stream *, int, gameswf::movie_definition_sub *); // 0x3fee69
int define_metadata_loader(gameswf::stream *, int, gameswf::movie_definition_sub *); // 0x3ff164
void define_native_image_loader(gameswf::stream *, int, gameswf::movie_definition_sub *); // 0x3ff1cc
void button_character_loader(gameswf::stream *, int, gameswf::movie_definition_sub *); // 0x4007ad
void sprite_loader(gameswf::stream *, int, gameswf::movie_definition_sub *); // 0x400861
int export_loader(gameswf::stream *, int, gameswf::movie_definition_sub *); // 0x400905
void define_bits_lossless_2_loader(gameswf::stream *, int, gameswf::movie_definition_sub *); // 0x400a68
void import_loader(gameswf::stream *, int, gameswf::movie_definition_sub *); // 0x401172
int define_enable_debugger_loader(gameswf::stream *, int, gameswf::movie_definition_sub *); // 0x401469
void define_shape_morph_loader(gameswf::stream *, int, gameswf::movie_definition_sub *); // 0x4014e1
int define_scene_loader(gameswf::stream *, int, gameswf::movie_definition_sub *); // 0x40159d
void define_font_name(gameswf::stream *, int, gameswf::movie_definition_sub *); // 0x4016c8
void place_object_2_loader(gameswf::stream *, int, gameswf::movie_definition_sub *); // 0x4019f2
void define_bits_jpeg2_loader(gameswf::stream *, int, gameswf::movie_definition_sub *); // 0x401a79
void define_abc_loader(gameswf::stream *, int, gameswf::movie_definition_sub *); // 0x401b3c
void define_bits_jpeg3_loader(gameswf::stream *, int, gameswf::movie_definition_sub *); // 0x401d46
void define_shape_loader(gameswf::stream *, int, gameswf::movie_definition_sub *); // 0x401e10
void define_bits_jpeg_loader(gameswf::stream *, int, gameswf::movie_definition_sub *); // 0x401ecc
void register_log_callback(void (*)(bool, const char *)); // 0x404968
void log_error(const char *, ...); // 0x404975
void log_msg(const char *, ...); // 0x4049c0
void standard_logger(bool, const char *); // 0x404a0c
bool get_tag_loader(int, void (**)(gameswf::stream *, int, gameswf::movie_definition_sub *)); // 0x406aa4
void register_tag_loader(int, void (*)(gameswf::stream *, int, gameswf::movie_definition_sub *)); // 0x406b53
bool is_tag_loaders_initialized(); // 0x406b75
void as_object_unwatch(const gameswf::fn_call &); // 0x40b8ae
void as_object_hasownproperty(const gameswf::fn_call &); // 0x40b998
void as_object_registerclass(const gameswf::fn_call &); // 0x40bac1
void as_object_watch(const gameswf::fn_call &); // 0x40bbd0
void as_global_object_ctor(const gameswf::fn_call &); // 0x40c193
void as_object_addproperty(const gameswf::fn_call &); // 0x40c686
void as_object_add_event_listener(const gameswf::fn_call &); // 0x40c76b
void register_file_opener_callback(gameswf::tu_file *(*)(const char *)); // 0x40e364
int get_gameswf_version(); // 0x40e372
gameswf::hash<gameswf::tu_string, gameswf::tu_loadlib *, gameswf::string_hash_functor<gameswf::tu_string> > *get_shared_libs(); // 0x40e38a
void (*get_fscommand_callback())(gameswf::character *, const char *, const char *); // 0x40e394
void register_fscommand_callback(void (*)(gameswf::character *, const char *, const char *)); // 0x40e39e
bool get_builtin(gameswf::builtin_object, const gameswf::tu_stringi &, gameswf::as_value *); // 0x40e3e3
gameswf::tu_string *get_static_string(const gameswf::tu_string &); // 0x40e5aa
void set_property(gameswf::as_object *, int, const gameswf::as_value &); // 0x410153
gameswf::as_value get_property(gameswf::as_object *, int); // 0x41039d
unsigned int get_standard_member(const gameswf::tu_stringi &); // 0x410447
void standard_method_map_init(); // 0x4114e6
int gameswf_engine_mutex(); // 0x4159fc
bool read_fill_styles(gameswf::array<gameswf::fill_style> *, gameswf::stream *, int, gameswf::movie_definition_sub *); // 0x417dfa
void read_line_styles(gameswf::array<gameswf::line_style> *, gameswf::stream *, int, gameswf::movie_definition_sub *); // 0x417e81
bool sort_by_decreasing_error(const void *, const void *); // 0x418033
void write_coord_array(gameswf::tu_file *, const gameswf::array<float> &); // 0x41819b
void read_coord_array(gameswf::tu_file *, gameswf::array<float> *); // 0x418414
int get_sample_rate(int); // 0x41abfc
gameswf::sound_handler *get_sound_handler(); // 0x41ac0c
void start_sound_loader(gameswf::stream *, int, gameswf::movie_definition_sub *); // 0x41ac33
void define_sound_loader(gameswf::stream *, int, gameswf::movie_definition_sub *); // 0x41ad03
void removeHTML(gameswf::tu_string &); // 0x424263
bool preload_glyph_codes(gameswf::player_context *, unsigned short *, int, gameswf::font *, int, const gameswf::filter *); // 0x42490d
void define_edit_text_loader(gameswf::stream *, int, gameswf::movie_definition_sub *); // 0x424cac
void display_glyph_records(gameswf::character *, gameswf::array<gameswf::text_glyph_record> &, gameswf::movie_definition_sub *, const gameswf::point &, gameswf::rgba *, unsigned char, unsigned char, unsigned char, gameswf::render_cache *); // 0x425139
void define_text_loader(gameswf::stream *, int, gameswf::movie_definition_sub *); // 0x426175
void as_global_textfield_ctor(const gameswf::fn_call &); // 0x42839b
void set_textformat(const gameswf::fn_call &); // 0x428eed
void get_textformat(const gameswf::fn_call &); // 0x429bae
float fclamp(float, float, float); // 0x42ec1c
int scanline(gameswf::image_base *, int); // 0x4300ba
gameswf::image_rgb *create_rgb(int, int); // 0x43011f
gameswf::image_alpha *create_alpha(int, int); // 0x4302e8
gameswf::image_rgba *create_rgba(int, int); // 0x43034c
bool buffered_write(const void *, int, void *); // 0x4358be
int buffered_tell(const void *); // 0x4358c5
bool buffered_close(void *); // 0x4358d9
bool buffered_seek_to_end(void *); // 0x435957
bool buffered_read(void *, int, void *); // 0x435997
int buffered_seek(int, void *); // 0x435a52
gameswf::as_object *get_buffered_file(gameswf::tu_file *); // 0x435af2
bool buffered_get_eof(void *); // 0x435b87
char decode_next_unicode_character(const char **); // 0x435f65
void encode_unicode_character(char *, int *, unsigned int); // 0x4362ff
render_handler_glitch *create_render_handler_irrlicht(void *); // 0x439231
int free_internal(void *, unsigned long); // 0x442d52
const char *malloc_internal(unsigned long, swf::MemHint); // 0x442d5b
const char *realloc_internal(void *, unsigned long, unsigned long, swf::MemHint); // 0x442d7b
}
namespace gameswf { namespace ear_clip_triangulate {
void compute(gameswf::array<float> *, int, const gameswf::array<float> *, int, gameswf::array<float> *); // 0x3e17a8
}}
namespace gameswf { namespace render {
gameswf::render::bogus_bi *create_bitmap_info_empty(); // 0x415669
gameswf::render::bogus_bi *create_bitmap_info_alpha(int, int, unsigned char *); // 0x4156d2
gameswf::render::bogus_bi *create_bitmap_info_native(int, int, const gameswf::membuf *); // 0x41572e
gameswf::render::bogus_bi *create_bitmap_info_rgba(gameswf::image_rgba *); // 0x41578a
gameswf::render::bogus_bi *create_bitmap_info_rgb(gameswf::image_rgb *); // 0x4157d8
}}
namespace gameswf { namespace tesselate {
int compare_segment_x(const void *, const void *); // 0x421f5c
void add_line_segment(float, float); // 0x4221c9
void curve(float, float, float, float, float, float); // 0x422278
void add_curve_segment(float, float, float, float); // 0x4223aa
void begin_path(int, int, int, float, float); // 0x4223ff
void begin_shape(gameswf::tesselate::trapezoid_accepter *, float); // 0x42248e
void end_path(); // 0x422563
int compare_segment_y(const void *, const void *); // 0x422607
void peel_off_and_emit(int, int, float, float); // 0x42265f
void output_current_segments(); // 0x4229a2
void end_shape(); // 0x422f57
}}
namespace gameswf { namespace tesselate_new {
void begin_shape(gameswf::tesselate_new::mesh_accepter *, float); // 0x421faa
void copy_points_into_array(gameswf::array<float> *, const gameswf::array<gameswf::point> &); // 0x421fdd
bool try_to_combine_path(int); // 0x422044
void end_path(); // 0x4225b8
void begin_path(int, int, int, float, float); // 0x422b0d
void end_shape(); // 0x422bcc
void curve(float, float, float, float, float, float); // 0x4231f4
void add_curve_segment(float, float, float, float); // 0x423348
}}
namespace gameswf { namespace tu_random {
unsigned int next_random(); // 0x435cf5
}}
namespace gameswf { namespace tu_timer {
int get_milli(unsigned long long); // 0x435dcf
int get_ticks(); // 0x435dd6
int get_time(unsigned long long); // 0x435e25
int get_year(unsigned long long); // 0x435e66
int get_seconds(unsigned long long); // 0x435e82
int get_minutes(unsigned long long); // 0x435e9d
int get_month(unsigned long long); // 0x435eb9
int get_fullyear(unsigned long long); // 0x435ed5
int get_hours(unsigned long long); // 0x435ef6
int get_day(unsigned long long); // 0x435f12
int get_date(unsigned long long); // 0x435f2e
int get_systime(); // 0x435f4a
}}
namespace gameswf { namespace zlib_adapter {
bool inflate_write(const void *, int, void *); // 0x436486
void inflate_tell(const void *); // 0x43648d
void inflate_get_eof(void *); // 0x436498
gameswf::tu_file *make_inflater(gameswf::tu_file *); // 0x4364a4
int inflate_close(void *); // 0x436534
void inflate_seek_to_end(void *); // 0x43657e
bool inflate_read(void *, int, void *); // 0x4365e2
void inflate_seek(int, void *); // 0x43660a
}}
namespace glitch {
glitch::CMacOSXDevice *createDevice(glitch::video::E_DRIVER_TYPE, const glitch::core::dimension2di &, unsigned int, bool, bool, bool, glitch::IEventReceiver *); // 0x2f3646
glitch::CMacOSXDevice *createDeviceEx(const glitch::SCreationParameters &); // 0x39a556
int getInitializationSteps(); // 0x39b782
bool exit(); // 0x39b7ef
bool init(); // 0x39b84b
int registerInitStep(void (*)(bool)); // 0x39b89c
float distanceKdTree(const std::pair<unsigned int, glitch::core::aabbox3df> &, const std::pair<unsigned int, glitch::core::aabbox3df> &); // 0x3a96d5
float distanceKdTree(const std::pair<unsigned int, glitch::core::aabbox3df> &, const glitch::core::aabbox3df &); // 0x3a9767
}
namespace glitch { namespace collada {
boost::intrusive_ptr<glitch::video::CMaterial> createMaterialRenderer(const glitch::collada::CColladaDatabase &, glitch::video::IVideoDriver *, const char *, const glitch::collada::SEffectList &, glitch::collada::CRootSceneNode *); // 0x2d2aef
boost::intrusive_ptr<glitch::video::CMaterial> createMaterial(const glitch::collada::CColladaDatabase &, glitch::video::IVideoDriver *, const boost::intrusive_ptr<glitch::video::CMaterialRenderer> &, glitch::collada::SMaterial &, glitch::collada::CRootSceneNode *); // 0x2d2d09
template<typename M0> boost::intrusive_ptr<glitch::video::CMaterialRenderer> createMaterialRendererForProfile(const glitch::collada::CColladaDatabase &, glitch::video::IVideoDriver *, const char *, const glitch::collada::SEffectList &, glitch::collada::CRootSceneNode *); // 0x2d50bf
template<typename M0> void addWeightedVertex(M0 *, unsigned int, const M0 *, unsigned int, float, unsigned int); // 0x2dd3dc
template<typename M0> void setWeightedVertex(M0 *, unsigned int, const M0 *, unsigned int, float, unsigned int); // 0x2dd48c
const char *const *getStringsInternal(glitch::collada::ISceneNodeAnimator::E_INTERPOLATION_MODE *); // 0x2f094e
void FxEchoNotHandledEvents(const glitch::collada::STriggeredEvent &, void *); // 0x39fd39
void intrusive_ptr_release(glitch::collada::CAnimationBlock *); // 0x3c5213
}}
namespace glitch { namespace collada { namespace {
bool getExternalLightSceneNodeDefault(const char *); // 0x2d1a8e
template<typename M0, typename M1> bool setMaterialParameter(const M0 &, unsigned short, M1 &, glitch::collada::CRootSceneNode *); // 0x2d260e
}}}
namespace glitch { namespace collada { namespace detail {
int constructCompatibilityTable(); // 0x39fddc
}}}
namespace glitch { namespace core {
template<typename M0> void heapsink(M0 *, int, int); // 0x2aeef
template<typename M0> void heapsort(M0 *, int); // 0x2afa3
template<typename M0, typename M1> int binary_search(const std::vector<M0, M1> &, const M0 &); // 0x2b061
char *tolower(char *, const char *); // 0x849d2
template<typename M0> glitch::core::CMatrix4<M0> buildTextureTransform(M0, const glitch::core::vector2d<M0> &, const glitch::core::vector2d<M0> &, const glitch::core::vector2d<M0> &); // 0x2b39f3
template<typename M0> M0 lerp(const M0 &, const M0 &, float); // 0x2b42b9
bool isProcessBufferHeapExcessEnabled(); // 0x2f309d
void setProcessBufferHeapExcessEnabled(bool); // 0x2f30a9
void releaseProcessBuffer(void *); // 0x2f30b6
glitch::collada::SMesh *allocProcessBuffer(int); // 0x2f31f7
int wcsicmp(const wchar_t *, const wchar_t *); // 0x30a1eb
glitch::core::stringw stringc2stringw(const glitch::core::stringc &); // 0x322056
const char *fast_atof_move(const char *, float &); // 0x32268a
glitch::core::stringc stringw2stringc(const glitch::core::stringw &); // 0x324c0b
glitch::core::stringc int2stringc(int); // 0x32532c
glitch::core::stringw int2stringw(int); // 0x32de8e
void makeLower(glitch::core::stringc &); // 0x332b16
template<typename M0> glitch::core::CMatrix4<M0> buildProjectionMatrixOrtho(M0, M0, M0, M0); // 0x33c9cc
template<typename M0> glitch::core::CMatrix4<M0> buildProjectionMatrixPerspectiveFov(M0, M0, M0, M0); // 0x33cb08
template<typename M0> glitch::core::CMatrix4<M0> buildProjectionMatrixPerspectiveFovInfinity(M0, M0, M0); // 0x33cbe4
template<typename M0> glitch::core::CMatrix4<M0> buildCameraLookAtMatrix(const glitch::core::vector3d<M0> &, const glitch::core::vector3d<M0> &, const glitch::core::vector3d<M0> &); // 0x33cfae
glitch::core::stringc randomString(int); // 0x355467
glitch::io::CXMLAttributesReader stringw2stringc(const wchar_t *); // 0x355b00
glitch::core::stringw stringc2stringw(const char *); // 0x356694
template<typename M0> M0 getValue(const char *); // 0x367529
template<typename M0> glitch::core::CMatrix4<M0> buildProjectionMatrixOrtho(M0, M0, M0, M0, M0, M0); // 0x367572
bool operator==(const glitch::core::SSharedString &, const char *); // 0x37d3e4
void computeBoundingBox(const void *, glitch::video::E_VERTEX_ATTRIBUTE_VALUE_TYPE, unsigned int, unsigned int, unsigned int, glitch::core::aabbox3df &); // 0x39f3b0
template<typename M0> void computeBoundingBox(const M0 *, unsigned int, unsigned int, unsigned int, glitch::core::aabbox3d<M0> &); // 0x39f7c4
template<typename M0, typename M1> glitch::core::CMatrix4<M0> operator*(const glitch::core::CMatrix4<M0> &, const M1 &); // 0x3a445c
bool overridePrimitiveStream(const glitch::video::CPrimitiveStream &, unsigned int, unsigned int, glitch::video::CPrimitiveStream &, unsigned int, int); // 0x3a8150
bool copyParameter(const boost::intrusive_ptr<glitch::video::CMaterial> &, unsigned short, const boost::intrusive_ptr<const glitch::video::CMaterial> &, unsigned short); // 0x3a8448
void copyMaterialParameters(const boost::intrusive_ptr<glitch::video::CMaterial> &, const boost::intrusive_ptr<const glitch::video::CMaterial> &); // 0x3a88c1
bool compareParameter(const boost::intrusive_ptr<const glitch::video::CMaterial> &, unsigned short, const boost::intrusive_ptr<const glitch::video::CMaterial> &, unsigned short); // 0x3a89f4
template<typename M0, typename M1, typename M2> M0 *copyComponent(M0 *, unsigned int, const M1 *, unsigned int, unsigned short, const M2 &); // 0x3addba
template<typename M0, typename M1> M0 *copyComponent(M0 *, unsigned int, const M0 *, unsigned int, unsigned short, const M1 &); // 0x3ade98
template<typename M0, typename M1> M0 *copyComponentSF(M0 *, unsigned int, const unsigned char *, unsigned int, glitch::video::E_VERTEX_ATTRIBUTE_VALUE_TYPE, unsigned short, M1 &); // 0x3adf3a
template<typename M0, typename M1> M0 *copyComponentBSF(M0 *, unsigned int, const unsigned char *, unsigned int, glitch::video::E_VERTEX_ATTRIBUTE_VALUE_TYPE, unsigned short, M1 &); // 0x3ae4f9
template<bool M0, bool M1, bool M2> void overrideVertexStreams(const unsigned char *, const boost::intrusive_ptr<const glitch::video::CVertexStreams> &, unsigned short, unsigned short, const unsigned char *, const boost::intrusive_ptr<glitch::video::CVertexStreams> &, const glitch::video::CMaterial *, unsigned char, const glitch::video::IVideoDriver *, unsigned short, unsigned int); // 0x3ae87d
glitch::core::stringc float2stringc(float); // 0x3c4f5e
}}
namespace glitch { namespace core { namespace {
int processBufferHeapInit(bool); // 0x2f3390
}}}
namespace glitch { namespace core { namespace detail {
bool registerSharedStringHeapInit(); // 0x2f26ba
template<typename M0> char *createUniqueName(const char *, unsigned int, M0); // 0x37dea7
}}}
namespace glitch { namespace core { namespace detail { namespace {
void initSharedStringHeap(bool); // 0x2f2c4a
}}}}
namespace glitch { namespace io {
glitch::io::CLimitReadFile *createLimitReadFile(const char *, glitch::io::IReadFile *, long); // 0x32ac77
glitch::io::CMemoryReadFile *createMemoryReadFile(void *, long, const char *, bool); // 0x32b021
glitch::io::CReadFile *createReadFile(const char *); // 0x32c332
glitch::io::CWriteFile *createWriteFile(const char *, bool); // 0x32cfe8
glitch::io::CXMLReaderImpl<wchar_t, glitch::IReferenceCounted> *createIXMLReader(glitch::io::IReadFile *); // 0x32df61
glitch::io::CXMLReaderImpl<char, glitch::IReferenceCounted> *createIXMLReaderUTF8(glitch::io::IReadFile *); // 0x32dfb9
UnknownRet fromString(const glitch::core::stringc &, glitch::video::IVideoDriver *); // 0x3a48d3
glitch::core::stringc toString(const boost::intrusive_ptr<glitch::video::ITexture> &, glitch::video::IVideoDriver *); // 0x3a49f2
int save(const glitch::video::CPrimitiveStream &, glitch::io::IWriteFile *, bool); // 0x3b037b
int getVertexStreamsStride(const boost::intrusive_ptr<const glitch::video::CVertexStreams> &); // 0x3b06de
UnknownRet loadPS(glitch::io::IReadFile *, bool, glitch::video::IVideoDriver *); // 0x3b0773
int save(const boost::intrusive_ptr<const glitch::video::CVertexStreams> &, glitch::io::IWriteFile *, bool); // 0x3b0a8c
void save(const boost::intrusive_ptr<const glitch::scene::CMeshBuffer> &, glitch::io::IWriteFile *, bool, unsigned long *, unsigned long *); // 0x3b1145
glitch::core::stringw loadVS(glitch::io::IReadFile *, bool, glitch::video::IVideoDriver *); // 0x3b11ed
glitch::core::stringw loadMB(glitch::io::IReadFile *, bool, glitch::video::IVideoDriver *); // 0x3b189f
}}
namespace glitch { namespace os {
template<typename M0> glitch::core::aabbox3d<M0> byteswap(const glitch::core::aabbox3d<M0> &); // 0x3379fb
template<typename M0> glitch::core::vector3d<M0> byteswap(const glitch::core::vector3d<M0> &); // 0x3b1c7a
}}
namespace glitch { namespace ps {
glitch::core::stringw *PS_NEW(unsigned long); // 0x2ddf33
void PS_FREE(void *); // 0x2ddf4e
}}
namespace glitch { namespace scene {
boost::intrusive_ptr<glitch::scene::IMesh> createTerrainMesh(const boost::intrusive_ptr<glitch::video::CImage> &, const boost::intrusive_ptr<glitch::video::CImage> &, const glitch::core::dimension2df &, float, glitch::video::IVideoDriver *, const glitch::core::dimension2di &, bool); // 0x39c415
boost::intrusive_ptr<glitch::scene::CMesh> createConeMesh(unsigned int, glitch::video::IVideoDriver *, float, float, unsigned int, const glitch::video::SColor &, const glitch::video::SColor &, float); // 0x39c6ac
boost::intrusive_ptr<glitch::scene::CMesh> createCylinderMesh(unsigned int, glitch::video::IVideoDriver *, float, float, unsigned int, const glitch::video::SColor &, bool, float); // 0x39cbea
boost::intrusive_ptr<glitch::scene::IMesh> createSphereMesh(unsigned int, glitch::video::IVideoDriver *, float, unsigned int, unsigned int); // 0x39d4aa
boost::intrusive_ptr<glitch::scene::IMesh> createArrowMesh(unsigned int, glitch::video::IVideoDriver *, unsigned int, unsigned int, float, float, float, float, glitch::video::SColor, glitch::video::SColor); // 0x39def3
boost::intrusive_ptr<glitch::scene::IMesh> createHillPlaneMesh(unsigned int, glitch::video::IVideoDriver *, const glitch::core::dimension2df &, const glitch::core::dimension2d<unsigned int> &, const boost::intrusive_ptr<glitch::video::CMaterial> &, const boost::intrusive_ptr<glitch::video::CMaterialVertexAttributeMap> &, float, const glitch::core::dimension2df &, const glitch::core::dimension2df &); // 0x39e0f2
boost::intrusive_ptr<glitch::scene::IMesh> createCubeMesh(unsigned int, glitch::video::IVideoDriver *, float); // 0x39e7eb
}}
namespace glitch { namespace scene { namespace {
glitch::collada::SMeshBuffer *addStream(glitch::video::IVideoDriver *, glitch::collada::SMesh &, glitch::collada::SMeshBuffer &, char, glitch::video::SVertexStreamData *, unsigned char, const glitch::collada::SBufferConfig &); // 0x39bb41
int createMeshBuffer(unsigned int, glitch::video::IVideoDriver *, unsigned int, unsigned int); // 0x39c425
void mapMeshBuffer(const boost::intrusive_ptr<glitch::scene::CMeshBuffer> &, glitch::video::SVertexStream::SMapBuffer<glitch::core::vector3df> *, glitch::video::SVertexStream::SMapBuffer<glitch::core::vector2df> *, glitch::video::SVertexStream::SMapBuffer<glitch::core::vector3df> *, glitch::video::SVertexStream::SMapBuffer<glitch::video::SColor> *, glitch::video::E_BUFFER_MAP_ACCESS); // 0x39c599
}}}
namespace glitch { namespace video {
int A1R5G5B5toSColor(unsigned short); // 0x36a0fd
int R5G6B5toSColor(unsigned short); // 0x36a17d
glitch::video::CImageLoaderBMP *createImageLoaderBMP(); // 0x36a2a1
glitch::video::CImageLoaderPng *createImageLoaderPNG(); // 0x36af02
void user_read_data_fcn(png_struct_def *, unsigned char *, unsigned long); // 0x36b056
glitch::video::CImageLoaderTGA *createImageLoaderTGA(); // 0x36b626
glitch::video::CNullDriver *createNullDriver(glitch::IDevice *); // 0x37fb98
glitch::video::COpenGLNoFixedPipelineDriver *createOpenGLNoFixedDriver(glitch::IDevice *); // 0x3804ed
const char *const *getStringsInternal(glitch::video::E_SHADER_PARAMETER_TYPE *); // 0x38bf34
const char *const *getStringsInternal(glitch::video::E_SHADER_PARAMETER_VALUE_TYPE *); // 0x38bf41
const char *const *getStringsInternal(glitch::video::E_LIGHT_TYPE *); // 0x38bfbc
glitch::video::E_SHADER_PARAMETER_TYPE guessShaderParameterType(const char *); // 0x38c147
const char *const *getStringsInternal(glitch::video::E_VERTEX_ATTRIBUTE *); // 0x391099
int guessShaderVertexAttribute(const char *); // 0x3910cc
unsigned char *makeDefaultAttributeMap(const glitch::video::CVertexStreams *, unsigned char *); // 0x398a40
template<typename M0> boost::intrusive_ptr<glitch::video::IBuffer> releaseProcessBuffer(unsigned int, unsigned int, const boost::intrusive_ptr<glitch::video::CVertexStreams> &, M0); // 0x39937c
template<typename M0> boost::intrusive_ptr<glitch::video::IBuffer> allocateProcessBuffer(unsigned int, unsigned int, unsigned int, const boost::intrusive_ptr<glitch::video::CVertexStreams> &, M0, unsigned short &); // 0x3993fa
const char *const *getStringsInternal(glitch::video::E_MATERIAL_TYPE *); // 0x39b72e
unsigned short sortParameters(glitch::video::SShaderParameterDef *, unsigned short); // 0x3a6144
glitch::core::SSharedString getLightParameterName(const char *); // 0x3a627b
int guessSubIdFromName(const char *, const char *); // 0x3a63cc
bool guessSubIdFromName(const char *, glitch::video::E_SHADER_PARAMETER_TYPE); // 0x3a64d9
glitch::video::CImageLoaderPVR *createImageLoaderPVR(glitch::video::IVideoDriver *); // 0x3a6d83
void copyVertex(unsigned short, const boost::intrusive_ptr<const glitch::video::CVertexStreams> &, const boost::intrusive_ptr<glitch::video::CVertexStreams> &, const unsigned char *, unsigned char *&, bool); // 0x3a9427
void spatialGridClustering(std::map<unsigned long, std::vector<unsigned int> > &, const std::vector<std::pair<unsigned int, glitch::core::aabbox3df>, glitch::core::SAllocator<std::pair<unsigned int, glitch::core::aabbox3df> > > &, const glitch::core::vector3df &); // 0x3a951c
void kdTreeClustering(std::map<unsigned long, std::vector<unsigned int> > &, const std::vector<std::pair<unsigned int, glitch::core::aabbox3df>, glitch::core::SAllocator<std::pair<unsigned int, glitch::core::aabbox3df> > > &, unsigned int, const glitch::core::aabbox3df &); // 0x3a97f8
const char *const *getStringsInternal(glitch::video::E_TEXTURE_TYPE *); // 0x3af808
const char *const *getStringsInternal(glitch::video::E_TEXTURE_LAYOUT *); // 0x3af812
const char *const *getStringsInternal(glitch::video::E_GL_EXTENSION *); // 0x3af853
const char *const *getStringsInternal(glitch::video::E_PIXEL_FORMAT *); // 0x3b264c
void setColorMask(const boost::intrusive_ptr<glitch::video::CMaterial> &, unsigned char, bool, bool, bool, bool); // 0x4392bf
void setPolygonModeBack(const boost::intrusive_ptr<glitch::video::CMaterial> &, glitch::video::E_POLYGON_MODE); // 0x43950b
void setPolygonModeFront(const boost::intrusive_ptr<glitch::video::CMaterial> &, glitch::video::E_POLYGON_MODE); // 0x43955f
void setDepthMask(const boost::intrusive_ptr<glitch::video::CMaterial> &, bool); // 0x4395b3
void setDepthFunc(const boost::intrusive_ptr<glitch::video::CMaterial> &, glitch::video::E_COMPARE_FUNC); // 0x439614
void setDepthTestEnable(const boost::intrusive_ptr<glitch::video::CMaterial> &, bool); // 0x439669
void setColorMask(const boost::intrusive_ptr<glitch::video::CMaterial> &, bool, bool, bool, bool); // 0x4396ca
void setBlendEnable(const boost::intrusive_ptr<glitch::video::CMaterial> &, bool); // 0x439736
}}
namespace glitch { namespace video { namespace {
void png_cpexcept_error(png_struct_def *, const char *); // 0x36af98
void setGLEnable(unsigned int, bool); // 0x37fd85
int registerNextTypeStringsBankInit(); // 0x38c06b
void init(bool); // 0x38c0f5
bool readPVRHeader(glitch::io::IReadFile *, glitch::video::SPVRHeader &, bool &); // 0x3a66d9
}}}
namespace glitch { namespace video { namespace detail {
void getMatrixParameter(const glitch::core::matrix4 *const *, glitch::core::matrix4 &); // 0x37345e
template<typename M0> void grabParameter(M0 *, unsigned int); // 0x373495
void setMatrixParameter(glitch::core::matrix4 **, const glitch::core::matrix4 &, glitch::core::SAllocator<glitch::core::matrix4>); // 0x373d69
template<typename M0> bool drawPrimitives(const glitch::video::CPrimitiveStream &, glitch::video::E_POLYGON_MODE, const unsigned char *); // 0x382459
template<typename M0> void applyDriverRenderState(const typename M0::SRenderState &, M0 *); // 0x384116
template<bool M0, typename M1, typename M2> void apply(const M1 &, M2 *); // 0x384c6f
template<typename M0> void applyRenderStates(glitch::video::CMaterial *, unsigned char, unsigned char, M0 *); // 0x384dbf
boost::intrusive_ptr<glitch::video::ITexture> getTextureParameter(const unsigned char *, const glitch::video::SShaderParameterDef &, const glitch::video::IVideoDriver *); // 0x384eca
void setArrayParameter(const glitch::video::SShaderParameterDef *, boost::intrusive_ptr<glitch::video::ITexture> *, const boost::intrusive_ptr<glitch::video::ITexture> *, int); // 0x3a7f06
unsigned short getStrides(unsigned int, const boost::intrusive_ptr<glitch::video::CVertexStreams> &); // 0x3ad3a4
void assignBuffer(const boost::intrusive_ptr<glitch::video::IBuffer> &, unsigned int, int, unsigned int, const boost::intrusive_ptr<glitch::video::CVertexStreams> &); // 0x3ad3f5
boost::intrusive_ptr<glitch::video::IBuffer> clearBuffer(unsigned int, unsigned int, const boost::intrusive_ptr<glitch::video::CVertexStreams> &); // 0x3ad55b
}}}
namespace glitch { namespace video { namespace pixel_format {
bool unpackPalettized(const void *, unsigned char, glitch::video::E_PIXEL_FORMAT, const void *, void *, unsigned int, unsigned int, bool); // 0x36ae34
unsigned char *computeRelativeSwizzleTable(glitch::video::E_PIXEL_FORMAT, glitch::video::E_PIXEL_FORMAT, unsigned char *); // 0x3b265a
glitch::video::E_PIXEL_FORMAT getFormat(unsigned int, unsigned int, unsigned int, unsigned int); // 0x3b26f3
int computePitch(glitch::video::E_PIXEL_FORMAT, unsigned int); // 0x3b272b
bool swapBytes(glitch::video::E_PIXEL_FORMAT, const void *, unsigned int, bool, void *); // 0x3b2867
bool unpackPalettized(const void *, unsigned int, unsigned char, glitch::video::E_PIXEL_FORMAT, const void *, void *, unsigned int, unsigned int, unsigned int, bool); // 0x3b2c71
int computeSizeInBytes(glitch::video::E_PIXEL_FORMAT, unsigned int, unsigned int); // 0x3b3f8c
int computeMipmapSizeInBytes(glitch::video::E_PIXEL_FORMAT, unsigned int, unsigned int, unsigned int, unsigned char, bool); // 0x3b402e
int computeMipmapSizeInBytes(glitch::video::E_PIXEL_FORMAT, unsigned int, unsigned int, unsigned char, bool); // 0x3b40b9
bool convert(glitch::video::E_PIXEL_FORMAT, const void *, unsigned int, glitch::video::E_PIXEL_FORMAT, void *, unsigned int, unsigned int, unsigned int, bool); // 0x3be640
}}}
namespace glitch { namespace video { namespace pixel_format { namespace {
bool convertRGBtoLuminance(glitch::video::E_PIXEL_FORMAT, const void *, unsigned int, glitch::video::E_PIXEL_FORMAT, void *, unsigned int, unsigned int, unsigned int, bool); // 0x3b2f33
bool copy(glitch::video::E_PIXEL_FORMAT, const void *, unsigned int, void *, unsigned int, unsigned int, unsigned int, bool); // 0x3b4131
template<typename M0, typename M1> bool convertPackedImpl(glitch::video::E_PIXEL_FORMAT, const M0 *, unsigned int, glitch::video::E_PIXEL_FORMAT, M1 *, unsigned int, unsigned int, unsigned int, bool); // 0x3b4848
bool convertPacked(glitch::video::E_PIXEL_FORMAT, const void *, unsigned int, glitch::video::E_PIXEL_FORMAT, void *, unsigned int, unsigned int, unsigned int, bool); // 0x3ba75f
bool decompress(glitch::video::E_PIXEL_FORMAT, const void *, unsigned int, glitch::video::E_PIXEL_FORMAT, void *, unsigned int, unsigned int, unsigned int, bool); // 0x3c0e0a
}}}}
namespace vox {
void closeStdIO(void *); // 0x1cceff
bool openStdIO(const char *, vox::VoxFileAccessMode); // 0x1ccf08
void tellStdIO(void *); // 0x1ccf94
void seekStdIO(void *, int, vox::VoxFileSeekOrigin); // 0x1ccf9d
void writeStdIO(const void *, int, int, void *); // 0x1ccfcc
void readStdIO(void *, int, int, void *); // 0x1ccfd5
vox::FileSystemStdio *VoxNewFileSystem(); // 0x1ccfde
bool funcUpdate(void *); // 0x1dcf41
vox::StreamCFile *StreamCFileFactory(void *); // 0x1dd307
vox::StreamMemoryBuffer *StreamMemoryBufferFactory(void *); // 0x1dd6c1
vox::DecoderMPC8 *DecoderMPC8Factory(void *); // 0x1e067f
void DecoderMSWavFactory(void *); // 0x1e1237
vox::DecoderNative *DecoderNativeFactory(void *); // 0x1e1b78
vox::DecoderRaw *DecoderRawFactory(void *); // 0x1e3ecc
void DecoderStbVorbisFactory(void *); // 0x1e4406
vox::DriverMacOSXAudioUnit *CreateDriver(); // 0x1fa209
}

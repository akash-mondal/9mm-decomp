#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/CGameObject.h"
#include "game/CPVSCellSpace.h"
#include "game/DroppableItemsManager.h"
#include "game/FingerSlideTrace.h"
#include "game/ILevelPool.h"
#include "game/PickupManager.h"
#include "game/ReplicatedObject.h"
#include "game/SReloadTask.h"
#include "glitch/core/vector3d.h"
#include "glitch/video/SColor.h"
#include "glitch/video/SColorf.h"
#include <queue>

// size 0x39C
struct CLevel : ILevelPool {
    struct Constants {
        float m_unk_0[19]; // +0x0
        float m_cinematicLineHeight; // +0x4C
        float m_unk_50; // +0x50
        int m_cinematicTime; // +0x54
        float m_unk_58[16]; // +0x58
    };

    virtual ~CLevel(); // slot +0x00 0xd3c4

    CLevel(bool); // 0xb646
    static CLevel *GetLevel(); // 0x91a0
    void UpdateFadeAlpha(int); // 0x91aa
    void RequestEndLevel(bool); // 0x9236
    void StartCinematicEffect(int time) { m_unk_94 = 1.0f; m_unk_98 = time; }
    void EndCinematicEffect(int); // 0x924e
    int GetCinematicLineHeight(); // 0x926a
    int GetCinematicAlpha(); // 0x9288
    void UpdateCinematcTimer(int); // 0x92ac
    CZonesManager *GetZonesManager(); // 0x9338
    void SetFirstWaypoint(CWayPointObject *); // 0x9346
    PlayerComponent *GetPlayerComponent(); // 0x9358
    void SetDownScale(float); // 0x9364
    float GetDownScale(); // 0x9376
    void StartPostEffect(int); // 0x9384
    void SetEffectDesaturateParams(float); // 0x93aa
    void SetEffectBrightnessParams(float); // 0x93ce
    void RemoveTarget(); // 0x940c
    float GetFadeNear() const; // 0x941c
    float GetFadeFar() const; // 0x943a
    const std::deque<ReplicatedObject> &GetReplicatedObjects() const; // 0x9458
    CGameObject *GetPlayer(); // 0x9466
    bool IsRestarting(); // 0x9472
    void SetRestarting(bool); // 0x947e
    void SetTarget(const glitch::core::vector3df &); // 0x948c
    int getLightsCount(); // 0x94b8
    CLightComponent *getLight(int); // 0x94d0
    bool LoadInterface(glitch::io::IReadFile *); // 0x94e4
    void SetFogDistance(float, float); // 0x9582
    void SetFogColor(const glitch::video::SColor &); // 0x95d8
    void StopPostEffect(bool, int); // 0x961a
    IComponent *GetPlayerBaseComponent(); // 0x966a
    void HideFingerSlideTrace(); // 0x968e
    void StartFade(int, int); // 0x969e
    void StartAlphaFadeing(glitch::video::SColorf, int); // 0x96d2
    void ShowAllControls(bool); // 0x971a
    bool CollisionCheck(glitch::core::vector3df, CZone *, glitch::core::vector3df, glitch::core::vector3df &, glitch::core::triangle3df &, ECollisionTypes &, bool); // 0x9752
    void UpdateLensFlare(int); // 0x98ac
    bool RayCollision(const glitch::core::vector3df &, const glitch::core::vector3df &, glitch::core::vector3df &, glitch::core::triangle3df &, ECollisionTypes &, bool, bool); // 0x9b9e
    void FailLevel(); // 0x9bee
    CGameObject *FindObjectInRoom(int, CZone *); // 0x9c88
    glitch::core::vector3df GenDirectionToSun(); // 0x9c98
    void ShowStatusMessage(const char *); // 0x9d0a
    void EnableSkybox(int, bool); // 0x9d86
    glitch::core::recti GetDownScaleViewport(); // 0x9de6
    bool VisibilityCheck(glitch::core::vector3df, CZone *, glitch::core::vector3df, CZone *, bool, bool); // 0x9e48
    void HideMessages(); // 0xa030
    void ShowInteractButton(bool, int); // 0xa090
    int AddReplicatedObject(CGameObject *); // 0xa0c8
    void addLight(CLightComponent *); // 0xa13c
    void removeLight(CLightComponent *); // 0xa15c
    void EndCinematic(bool); // 0xa1aa
    void ResetFog(); // 0xa326
    void RemoveReplicatedObjectFromQueue(int); // 0xa3ca
    void StopCurrentMessage(); // 0xa46c
    void SkipCinematic(); // 0xa4e0
    void RestartLevel(bool); // 0xa588
    CSpawnPointObject *FindSpawnPointInRooms(int); // 0xa71a
    CGameObject *FindObjectInRooms(int); // 0xa782
    CGameObject *FindObject(int); // 0xa7ea
    void StartCinematic(const glitch::core::vector3df &, float, bool); // 0xa89c
    void ProecessEndLevelRequest(); // 0xac8c
    void QuitToMainMenu(bool); // 0xaf72
    void UpdatePostEffect_Flash(float); // 0xb028
    void UpdatePostEffect_Hurt(float, bool); // 0xb0de
    void StartFlash(int); // 0xb274
    void UpdatePostEffect_Shock(float); // 0xb2f6
    void UpdatePostEffect(int); // 0xb396
    void Reset(); // 0xb510
    void UpdateAmbientSounds(int); // 0xbdd8
    int GetNoPlayers(); // 0xc34a
    CGameObject *GetPlayerWithIndex(int); // 0xc3da
    void UpdateReplicatedObjects(); // 0xc468
    int FormatMessage(int, char *); // 0xc576
    void ShowMessageEx(const char *, int, bool, bool); // 0xcde8
    void ShowMessage(const char *, int, glitch::core::vector3df, bool); // 0xcfae
    void GetSpawnPointAtADistance(int, int, int, std::vector<int> &); // 0xd130
    int GetRandomSpawnPoint(int, bool); // 0xd256
    void CreatePlayers(int); // 0xdcb0
    void StartNextLevel(); // 0xe740
    bool GetTargetHitByRay(TTarget &, TTarget &, const Capsule &, const CGameObject *, bool, int); // 0xea4a
    void Update(); // 0xecec
    void Init(); // 0xf364
    void OpenIngameMenu(); // 0x100da
    bool IsReloading(); // 0x1a7ee
    void RunSpawnScript(int); // 0x1a7fe
    bool ShouldLoadZone(int); // 0x1a810
    void SetCheckpoint(int spawnPointId) { m_unk_84 = spawnPointId; }
    void SetStartPoint(int spawnPointId) { m_unk_88 = spawnPointId; }
    void ReloadRequest(bool); // 0x1a89a
    int LoadRawLvl(const char *); // 0x1a90a
    static bool ReloadDone(); // 0x1aa62
    void ReloadInit(); // 0x1aa86
    void ObjectLoadingFinished(); // 0x1aefa
    void SetZoneGroup(int, bool, bool); // 0x1b032
    int InitLoading(const char *); // 0x1b1c2
    bool LoadNextObject(); // 0x1b3ee
    bool ReloadStep(); // 0x1c31c
    bool LoadStep(); // 0x1c42a
    void RenderActiveCollisions(); // 0x22842
    void RenderDebug(); // 0x22864
    void Render2DInterface(int); // 0x228e6
    void Render2D(); // 0x22938
    void UpdateSceneManager(); // 0x22c78
    void Render(); // 0x22ce2
    bool GetScreenCoordinatesFrom3DPosition(const glitch::core::vector3df &, int &, int &); // 0x22d46
    char Load(CMemoryStream *); // 0x2619a
    char Save(CMemoryStream *); // 0x2647c
    void InitRespawnStep(); // 0x28dde
    void RespawnInit(); // 0x28dfa
    unsigned long long PackLOMAP(unsigned int, unsigned int); // 0x15ac24
    void updateCell(glitch::core::vector3df); // 0x15ac3c
    void UpdatePVS(); // 0x15acdc
    bool isCurrentCellValid(); // 0x15ad28
    bool isSceneNodePresent(unsigned long long); // 0x15ad70
    void UnloadPVS(); // 0x15ae44
    void LoadPVS(); // 0x15aeb6

    static CLevel *m_instance; // 0x5165d4
    static bool s_bDebugCol; // 0x5165e9
    static bool s_bDebugInfo; // 0x5165e8
    static unsigned char s_bDebugPlayer[295]; // 0x475159
    static bool m_bNoSaveToDisk; // 0x5165d8
    static bool s_bDebugNavMesh; // 0x5165e7
    static bool s_bDebugTrigger; // 0x5165ea
    static bool s_bDebugEntities; // 0x5165e4
    static bool s_bHideInterface; // 0x5165e6
    static bool s_bThirdPersonCamera; // 0x475158
    static int s_iDebugInfoCollTris0; // 0x5165ec
    static int s_iDebugInfoCollTris1; // 0x5165f0
    static int s_iDebugInfoCollTris2; // 0x5165f4
    static int s_iDebugInfoCollTris3; // 0x5165f8
    static std::vector<int> s_iDebugInfoActiveZones; // 0x58dba8
    static int s_iDebugInfoActiveEnemies; // 0x5165fc
    static std::vector<int> s_iDebugInfoActiveMetaZones; // 0x58dbb4
    static Constants consts; // 0x516600
    static bool s_bNoClip; // 0x5165e5

    int m_unk_30; // +0x30
    bool m_isRestarting; // +0x34
    std::string m_unk_38; // +0x38
    int m_unk_3C; // +0x3C
    char pad_40[4]; // +0x40
    int m_unk_44; // +0x44
    char pad_48[8]; // +0x48
    bool m_unk_50; // +0x50
    bool m_unk_51; // +0x51
    bool m_unk_52; // +0x52
    int m_unk_54; // +0x54
    bool m_unk_58; // +0x58
    bool m_unk_59; // +0x59
    bool m_unk_5A; // +0x5A
    bool m_unk_5B; // +0x5B
    int m_unk_5C; // +0x5C
    glitch::video::SColor m_fogColor; // +0x60
    float m_unk_64; // +0x64
    float m_unk_68; // +0x68
    glitch::core::stringc m_unk_6C; // +0x6C
    bool m_unk_70; // +0x70
    bool m_unk_71; // +0x71
    CGameObject *m_player; // +0x74
    PlayerComponent *m_playerComponent; // +0x78
    CGameCamera *m_gameCamera; // +0x7C
    CWayPointObject *m_firstWaypoint; // +0x80
    int m_unk_84; // +0x84
    int m_unk_88; // +0x88
    CZone *m_zone; // +0x8C
    float m_unk_90; // +0x90
    float m_unk_94; // +0x94
    int m_unk_98; // +0x98
    CCollisionManager *m_collisionManager; // +0x9C
    int m_unk_A0; // +0xA0
    int m_unk_A4; // +0xA4
    int m_unk_A8; // +0xA8
    CZonesManager *m_zonesManager; // +0xAC
    CWeaponManager *m_weaponManager; // +0xB0
    PickupManager m_pickupManager; // +0xB4
    bool m_unk_CC; // +0xCC
    int m_unk_D0; // +0xD0
    int m_unk_D4; // +0xD4
    char pad_D8[8]; // +0xD8
    int m_unk_E0[16]; // +0xE0
    int m_unk_120; // +0x120
    int m_unk_124; // +0x124
    int m_unk_128; // +0x128
    const char *m_unk_12C; // +0x12C
    int m_unk_130[4]; // +0x130
    int m_unk_140; // +0x140
    int m_unk_144; // +0x144
    int m_unk_148; // +0x148
    int m_unk_14C; // +0x14C
    glitch::video::SColorf m_unk_150; // +0x150
    float m_unk_160; // +0x160
    int m_unk_164; // +0x164
    bool m_unk_168; // +0x168
    bool m_unk_169; // +0x169
    bool m_unk_16A; // +0x16A
    CComponentLevelProperties *m_componentLevelProperties; // +0x16C
    float m_downScale; // +0x170
    CMemoryStream *m_memoryStream; // +0x174
    PostEffects *m_postEffects; // +0x178
    int m_unk_17C; // +0x17C
    int m_unk_180; // +0x180
    int m_unk_184; // +0x184
    int m_unk_188; // +0x188
    bool m_unk_18C; // +0x18C
    boost::intrusive_ptr<glitch::video::CMaterial> m_unk_190; // +0x190
    boost::intrusive_ptr<glitch::video::CMaterial> m_unk_194; // +0x194
    boost::intrusive_ptr<glitch::video::CMaterial> m_unk_198; // +0x198
    bool m_unk_19C; // +0x19C
    glitch::core::vector3df m_unk_1A0; // +0x1A0
    CGameObjectManager *m_gameObjectManager; // +0x1AC
    std::deque<ReplicatedObject> m_replicatedObjects; // +0x1B0
    int m_unk_1D8; // +0x1D8
    LensFlareSceneNode *m_lensFlareSceneNode; // +0x1DC
    int m_unk_1E0; // +0x1E0
    char pad_1E4[4]; // +0x1E4
    std::vector<std::pair<int, glitch::scene::ISceneNode *> > m_unk_1E8; // +0x1E8
    bool m_unk_1F4; // +0x1F4
    FingerSlideTrace m_fingerSlideTrace; // +0x1F8
    std::list<CGameObject *> m_unk_22C; // +0x22C
    DroppableItemsManager m_unk_234; // +0x234
    std::vector<CLightComponent *> m_unk_244; // +0x244
    int m_unk_250; // +0x250
    int m_unk_254; // +0x254
    CPVSCellSpace m_cpvsCellSpace; // +0x258
    std::vector<unsigned long long> m_unk_2DC; // +0x2DC
    std::vector<unsigned int> m_unk_2E8; // +0x2E8
    std::vector<unsigned int> m_unk_2F4; // +0x2F4
    std::map<unsigned long long, unsigned int> m_unk_300; // +0x300
    unsigned int m_unk_318; // +0x318
    int m_unk_31C; // +0x31C
    bool m_unk_320; // +0x320
    std::vector<glitch::core::position2d<int> > m_unk_324; // +0x324
    bool m_unk_330; // +0x330
    int m_unk_334; // +0x334
    bool m_isReloading; // +0x338
    std::vector<int> m_unk_33C; // +0x33C
    std::vector<int> m_unk_348; // +0x348
    std::vector<int> m_unk_354; // +0x354
    std::vector<std::vector<int> > m_unk_360; // +0x360
    std::queue<SReloadTask> m_unk_36C; // +0x36C
    int m_unk_394; // +0x394
    int m_unk_398; // +0x398
};
SIZE_IS(CLevel, 0x39C);
AT(CLevel, m_unk_30, 0x30);
AT(CLevel, m_downScale, 0x170);
AT(CLevel, m_unk_398, 0x398);

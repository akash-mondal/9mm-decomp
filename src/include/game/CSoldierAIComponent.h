#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/CStateAutomatComponent.h"
#include "game/IEventRecv.h"
#include "game/StateAutomat.h"
#include "game/CCoverPoint.h"
#include "game/CGameObject.h"
#include "game/CMotionComponent.h"

// size 0x130
struct CSoldierAIComponent : CStateAutomatComponent, IEventRecv {
    virtual ~CSoldierAIComponent(); // slot +0x00 0xdf0e4
    virtual void OnEvent(int, const void *); // slot +0x08 0xde58a
    HEADER_INLINE virtual int GetType() const; // slot +0x0C 0xe006a
    virtual void Load(CMemoryStream *); // slot +0x10 0xdc732
    virtual void Init(); // slot +0x14 0xddd1a
    virtual void ReInit(); // slot +0x18 0xdee04
    virtual void ResetComponent(); // slot +0x1C 0xdc69e
    virtual void Update(int); // slot +0x20 0xdeb38
    virtual void SaveSave(CMemoryStream *); // slot +0x2C 0xdc810
    virtual void SaveLoad(CMemoryStream *); // slot +0x30 0xdc990
    virtual void EnableAutomat(bool); // slot +0x3C 0xdc5f0
    virtual Structs::GameObjectState *SA_CreateStateData(int, CMemoryStream *); // slot +0x40 0xdc5a0
    virtual GameObjectState *SA_CreateState(StateAutomat &, const Structs::SA_State &); // slot +0x44 0xdc512
    virtual int SA_CheckCondition(const StateAutomat::State &, int); // slot +0x48 0xdd686
    virtual void SA_ProcessScriptInstruction(int, int); // slot +0x4C 0xdf62e
    virtual void SA_OnFocusGain(StateAutomat::State &); // slot +0x50 0xdc4fe
    virtual void SA_OnUpdate(StateAutomat::State &, int); // slot +0x54 0xdc4ea
    virtual void SA_OnFocusLost(StateAutomat::State &); // slot +0x58 0xdc4d6
    virtual void onEvent(const IEvent *, const EventManager *); // slot +0x5C 0xde4a0

    CSoldierAIComponent(CGameObject *); // 0xdd376
    int GetTeam(); // 0xdb83a
    void SetHitByExplosive(bool); // 0xdb848
    void DropBloodDecal(); // 0xdb85a
    void DropBloodStain(); // 0xdb876
    void SetWeaponVisisble(bool); // 0xdb892
    int GetMood(); // 0xdb8d2
    void SetForceCover(bool); // 0xdb8e0
    bool CanFall(); // 0xdb8f2
    bool ShouldCheckHitFrom(CGameObject *); // 0xdb902
    void SwitchToSecondaryWeapon(); // 0xdb958
    void InitGloves(); // 0xdb9b0
    bool CanSprint(); // 0xdbacc
    bool CheckCoverIsBehind(const CCoverPoint *); // 0xdbae8
    bool CheckCoverIsSafe(const CCoverPoint *); // 0xdbb7e
    void ReinitWeapons(); // 0xdbc68
    void ReplaceWeaponsWithRandomWeapons(); // 0xdbd62
    void RemoveBleedingEffect(); // 0xdbe4a
    void UpdateBleedingEffect(); // 0xdbeb0
    void StartBleedingEffect(); // 0xdbefc
    bool CheckFriendlyFire(); // 0xdc0e2
    void UpdateRandomTalkSounds(int); // 0xdc230
    void GetNewPosition(glitch::core::vector3df &, bool); // 0xdc2a8
    void StopShootSound(); // 0xdc4aa
    void NotifyAllForMeleeFight(bool); // 0xdcb3e
    void DoDropBloodDecal(); // 0xdcbea
    bool IsNearCover(const CCoverPoint *); // 0xdcdc4
    bool CheckCanJumpToCover(const CCoverPoint *); // 0xdce48
    int CheckJumpZones(); // 0xdcfd6
    void PushHitTaken(CGameObject *); // 0xdd248
    void UpdateHitsTaken(); // 0xdd2e4
    bool IsEnemy(int); // 0xdda46
    void AttackedByTeam(int, bool); // 0xdda82
    void InitWeapons(); // 0xddbd6
    void Fire(CGameObject *, int); // 0xddef2
    void StarRunningToWaypoint(int); // 0xdf300
    bool ChooseCover(); // 0xdf4f8

    void LeaveCover()
    {
        if (m_coverPoint) {
            m_coverPoint->m_unk_0 = NULL;
            m_coverPoint = NULL;
        }
        m_unk_74 = 0;
        if (m_unk_78)
            m_gameObject->m_motionComponent->StopMotion(false);
        m_unk_78 = false;
    }

    CComponentSoldierAI *m_componentSoldierAI; // +0x38
    CWayPointObject *m_wayPointObject; // +0x3C
    bool m_unk_40; // +0x40
    int m_unk_44; // +0x44
    std::vector<CGameObject *> m_unk_48; // +0x48
    glitch::scene::ISceneNode *m_unk_54; // +0x54
    glitch::scene::ISceneNode *m_unk_58; // +0x58
    glitch::scene::ISceneNode *m_unk_5C; // +0x5C
    glitch::scene::ISceneNode *m_unk_60; // +0x60
    int m_unk_64; // +0x64
    int m_unk_68; // +0x68
    bool m_unk_6C; // +0x6C
    bool m_unk_6D; // +0x6D
    bool m_unk_6E; // +0x6E
    bool m_unk_6F; // +0x6F
    CCoverPoint *m_coverPoint; // +0x70
    int m_unk_74; // +0x74
    bool m_unk_78; // +0x78
    bool m_unk_79; // +0x79
    int m_unk_7C; // +0x7C
    int m_unk_80; // +0x80
    bool m_unk_84; // +0x84
    const char *m_unk_88; // +0x88
    bool m_unk_8C; // +0x8C
    bool m_unk_8D; // +0x8D
    int m_unk_90; // +0x90
    bool m_unk_94; // +0x94
    bool m_unk_95; // +0x95
    bool m_unk_96; // +0x96
    int m_unk_98; // +0x98
    int m_unk_9C; // +0x9C
    int m_unk_A0; // +0xA0
    std::vector<int> m_unk_A4; // +0xA4
    int m_unk_B0; // +0xB0
    bool m_unk_B4; // +0xB4
    int m_team; // +0xB8
    std::vector<int> m_unk_BC; // +0xBC
    bool m_unk_C8; // +0xC8
    CGameObject *m_unk_CC; // +0xCC
    int m_unk_D0; // +0xD0
    int m_unk_D4; // +0xD4
    CGameObject *m_unk_D8; // +0xD8
    int m_unk_DC; // +0xDC
    bool m_unk_E0; // +0xE0
    bool m_hitByExplosive; // +0xE1
    char pad_E2[6]; // +0xE2
    CFpsParticleSizeAffector *m_fpsParticleSizeAffector; // +0xE8
    std::deque<std::pair<CGameObject *, int> > m_unk_EC; // +0xEC
    int m_unk_114; // +0x114
    CGameObject *m_unk_118; // +0x118
    CGameObject *m_unk_11C; // +0x11C
    CWeaponComponent *m_weaponComponent; // +0x120
    glitch::scene::ISceneNode *m_unk_124; // +0x124
    glitch::scene::ISceneNode *m_unk_128; // +0x128
    glitch::scene::ISceneNode *m_unk_12C; // +0x12C
};
SIZE_IS(CSoldierAIComponent, 0x130);
AT(CSoldierAIComponent, m_componentSoldierAI, 0x38);
AT(CSoldierAIComponent, m_unk_95, 0x95);
AT(CSoldierAIComponent, m_unk_12C, 0x12C);

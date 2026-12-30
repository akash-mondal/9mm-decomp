#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/CComponentListenerArray.h"
#include "game/IComponent.h"
#include "glitch/core/vector3d.h"

// size 0x1A0
struct CMotionComponent : IComponent {
    virtual ~CMotionComponent(); // slot +0x00 0xac2a8
    virtual void OnEvent(int, const void *); // slot +0x08 0xb0f84
    virtual int GetType() const; // slot +0x0C 0xab618
    virtual void Load(CMemoryStream *); // slot +0x10 0xac22c
    virtual void Init(); // slot +0x14 0xabf3a
    virtual void ReInit(); // slot +0x18 0xac312
    virtual void ResetComponent(); // slot +0x1C 0xabe96
    virtual IComponentBase *Update(int); // slot +0x20 0xb0b1c
    virtual void SaveSave(CMemoryStream *); // slot +0x2C 0xabadc
    virtual void SaveLoad(CMemoryStream *); // slot +0x30 0xab7b0
    virtual void RenderDebug(); // slot +0x34 0xac404

    CMotionComponent(CGameObject *); // 0xac57c
    void LockTarget(CGameObject *); // 0xab622
    void ReleaseTarget(); // 0xab63a
    void RotateYawByAngle(float, float); // 0xab654
    void RotatePitchByAngle(float, float); // 0xab6b8
    void RotateRollByAngle(float, float); // 0xab71c
    bool IsOneHandAiming(); // 0xab780
    void UpdateDinamicCollision(); // 0xabe10
    void StopMotion(bool); // 0xabe3c
    void LookInDirection(const glitch::core::vector3df &); // 0xabf9e
    void UnpauseRotation(); // 0xabff2
    void UnpauseMotion(); // 0xac062
    void PauseRotation(); // 0xac0d2
    void PauseMotion(); // 0xac14e
    float GetForwardJumpLen(); // 0xac1ca
    static bool IsRotationFinished(void *); // 0xac548
    static bool IsMotionFinished(void *); // 0xac7bc
    void UpdateRotation(int); // 0xac7d8
    bool HorizontalAim(CGameObject *); // 0xacdd2
    void UpdateMoveIntensity(glitch::core::vector2df); // 0xacee8
    void RunAimedWalkAnimation(CGameObject *); // 0xad028
    bool SetNextPointOnPath(); // 0xad16c
    bool StartRunPath(); // 0xad2d6
    bool StartWalkPath(); // 0xad356
    void LookAtYaw(const glitch::core::vector3df &, float); // 0xad3b0
    void LookAtPitch(CGameObject *, float); // 0xad438
    void LookAtRoll(CGameObject *, float); // 0xad4ac
    void LookAtYaw(CGameObject *, float); // 0xad520
    void StartExplosionDeath(const glitch::core::vector3df &); // 0xad594
    void StartDying(CDamage *); // 0xad62e
    void StartWalkToPosition(const glitch::core::vector3df &); // 0xad952
    void JumpForward(); // 0xada0e
    void JumpRight(); // 0xade0a
    void JumpLeft(); // 0xae298
    void StartRunToPosition(const glitch::core::vector3df &); // 0xae744
    void StartRunToPositionUsingNavMesh(const glitch::core::vector3df &, CZone *); // 0xae800
    bool StepBackFromMC(const CGameObject *); // 0xae970
    void UpdateMotion(); // 0xaeadc
    void UpdateIdle(int); // 0xb089e
    void StartStrafeRight(int); // 0xb0bb8
    void StartStrafeLeft(int); // 0xb0d92
    void StartWalkToPositionUsingNavMesh(const glitch::core::vector3df &, CZone *); // 0xb136e

    CComponentMotion *m_componentMotion; // +0x10
    int m_unk_14; // +0x14
    int m_unk_18; // +0x18
    int m_unk_1C; // +0x1C
    bool m_unk_20; // +0x20
    int m_unk_24; // +0x24
    glitch::core::vector3df m_unk_28; // +0x28
    float m_unk_34; // +0x34
    glitch::core::vector3df m_unk_38; // +0x38
    float m_unk_44; // +0x44
    glitch::core::vector3df m_unk_48; // +0x48
    glitch::core::vector3df m_unk_54; // +0x54
    glitch::core::vector3df m_unk_60; // +0x60
    float m_unk_6C; // +0x6C
    glitch::core::vector3df m_unk_70; // +0x70
    glitch::core::vector3df m_unk_7C; // +0x7C
    float m_unk_88; // +0x88
    CGameObject *m_gameObject; // +0x8C
    glitch::core::vector3df m_unk_90; // +0x90
    float m_unk_9C; // +0x9C
    float m_unk_A0; // +0xA0
    float m_unk_A4; // +0xA4
    float m_unk_A8; // +0xA8
    float m_unk_AC; // +0xAC
    float m_unk_B0; // +0xB0
    float m_unk_B4; // +0xB4
    glitch::core::vector3df m_unk_B8; // +0xB8
    int m_unk_C4; // +0xC4
    int m_unk_C8; // +0xC8
    float m_unk_CC; // +0xCC
    bool m_unk_D0; // +0xD0
    CComponentListenerArray m_componentListenerArray; // +0xD4
    CNavPath *m_navPath; // +0x108
    int m_unk_10C; // +0x10C
    int m_unk_110; // +0x110
    bool m_unk_114; // +0x114
    bool m_unk_115; // +0x115
    int m_unk_118; // +0x118
    bool m_unk_11C; // +0x11C
    float m_unk_120; // +0x120
    float m_unk_124; // +0x124
    float m_unk_128; // +0x128
    float m_unk_12C; // +0x12C
    float m_unk_130; // +0x130
    float m_unk_134; // +0x134
    bool m_unk_138; // +0x138
    glitch::core::vector3df m_unk_13C; // +0x13C
    float m_unk_148; // +0x148
    float m_unk_14C; // +0x14C
    float m_unk_150; // +0x150
    bool m_unk_154; // +0x154
    int m_unk_158; // +0x158
    bool m_unk_15C; // +0x15C
    bool m_unk_15D; // +0x15D
    bool m_unk_15E; // +0x15E
    bool m_unk_15F; // +0x15F
    bool m_unk_160; // +0x160
    int m_unk_164; // +0x164
    bool m_unk_168; // +0x168
    bool m_unk_169; // +0x169
    int m_unk_16C; // +0x16C
    int m_unk_170; // +0x170
    float m_unk_174; // +0x174
    glitch::core::vector3df m_unk_178; // +0x178
    glitch::core::vector3df m_unk_184; // +0x184
    glitch::core::vector3df m_unk_190; // +0x190
    char pad_19C[1]; // +0x19C
    bool m_unk_19D; // +0x19D
};
SIZE_IS(CMotionComponent, 0x1A0);
AT(CMotionComponent, m_componentMotion, 0x10);
AT(CMotionComponent, m_unk_10C, 0x10C);
AT(CMotionComponent, m_unk_19D, 0x19D);

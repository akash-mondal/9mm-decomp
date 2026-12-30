#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/PlayerAnimationComponent.h"

// size 0x1B8
struct NPCAnimationComponent : PlayerAnimationComponent {
    virtual ~NPCAnimationComponent(); // slot +0x00 0xb1e64
    virtual int GetType() const; // slot +0x0C 0xb198a
    virtual void Load(CMemoryStream *); // slot +0x10 0xb4fa8
    virtual void ResetComponent(); // slot +0x1C 0xb1dca
    virtual IComponentBase *Update(int); // slot +0x20 0xb1d1a
    virtual void SaveSave(CMemoryStream *); // slot +0x2C 0xb236a
    virtual void SaveLoad(CMemoryStream *); // slot +0x30 0xb219c
    virtual void ShootAnimStart(const char *, bool, float, float); // slot +0x3C 0xb211a
    virtual void ShootAnimStop(); // slot +0x40 0xb20f0

    NPCAnimationComponent(CGameObject *); // 0xb259c
    int GetCurrentAnimationLength(); // 0xb1956
    const char *GetLeftJumpAnim(); // 0xb1994
    const char *GetRightJumpAnim(); // 0xb19ac
    void SetCurrentAnimationLoop(bool); // 0xb19c4
    bool IsCurrentAnimFinished(); // 0xb1a26
    int StateAnimStop(int); // 0xb1aaa
    void StateAnimStart(int, float, int); // 0xb1b34
    void PlayAnimation(int, int, bool, float); // 0xb1b84
    void CustomAnimStop(int, int); // 0xb1c50
    static void CustomAnim2FinishedCallback(glitch::scene::ITimelineController *, void *); // 0xb1ca6
    static void CustomAnim1FinishedCallback(glitch::scene::ITimelineController *, void *); // 0xb1ce0
    void EnableCurrentAnimationMotionUpdate(bool, int); // 0xb1d68
    int GetAnimnationIdFromName(const char *); // 0xb1e28
    void SetCurrentAnimationSpeed(float); // 0xb1e84
    void StartHurtAnim(int); // 0xb1ea4
    bool ShootAnimRunning(); // 0xb1f28
    void SetMoveSpeed(float); // 0xb1f5e
    void SetMoveIntensities(float *, float *, float *, float *, float *, float *); // 0xb1fd8
    void SetMoveAnimations(int); // 0xb2282
    void GetMotionVector(int, glitch::core::vector3df &); // 0xb243c
    void PlayAnimation(const char *, int, bool); // 0xb2544
    void ConstructAnimators(); // 0xb25c2

    CComponentNPCAnimated *m_componentNPCAnimated; // +0x1B4
};
SIZE_IS(NPCAnimationComponent, 0x1B8);
AT(NPCAnimationComponent, m_componentNPCAnimated, 0x1B4);

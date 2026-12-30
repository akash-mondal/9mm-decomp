#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/collada/CAnimationSet.h"
#include "game/CComponentListenerArray.h"
#include "game/IComponent.h"

// size 0x1B4
struct PlayerAnimationComponent : IComponent {
    virtual int GetType() const; // slot +0x0C 0xb71a4
    virtual void Load(CMemoryStream *); // slot +0x10 0xbdbda
    virtual void Init(); // slot +0x14 0xb71ae
    virtual void ReInit(); // slot +0x18 0xb71b4
    virtual void ResetComponent(); // slot +0x1C 0xb8208
    virtual void Update(int); // slot +0x20 0xb8d34
    virtual void SaveSave(CMemoryStream *); // slot +0x2C 0xb751c
    virtual void SaveLoad(CMemoryStream *); // slot +0x30 0xb7522
    virtual void ShootAnimStart(const char *, bool, float, float); // slot +0x3C 0xb8038
    virtual void ShootAnimStop(); // slot +0x40 0xb7ede
    virtual ~PlayerAnimationComponent(); // slot +0x00 0xb9580

    PlayerAnimationComponent(CGameObject *); // 0xb9a90
    static void StateAnimFinishedCallback(glitch::scene::ITimelineController *, void *); // 0xb714c
    static void ShootAnimFinishedCallback(glitch::scene::ITimelineController *, void *); // 0xb716e
    void SetHeadRotationTarget(CGameObject *); // 0xb71ba
    void StateAnimStart(int, float, int); // 0xb71da
    float *StateAnimStop(int); // 0xb724a
    bool StateAnimFinished(); // 0xb72ae
    void SetShootAnimScale(float); // 0xb72be
    void TorsoAnimStop(int); // 0xb72e8
    static void TorsoAnimFinishedCallback(glitch::scene::ITimelineController *, void *); // 0xb7346
    bool TorsoAnimFinished(); // 0xb7380
    void CustomAnimStop(int, int); // 0xb7390
    static void CustomAnim2FinishedCallback(glitch::scene::ITimelineController *, void *); // 0xb7400
    static void CustomAnim1FinishedCallback(glitch::scene::ITimelineController *, void *); // 0xb743a
    int GetCommonAnimDuration(); // 0xb7474
    int GetShootingAnimDuration(); // 0xb74a8
    float GetReloadingAnimDuration(); // 0xb74c8
    void SetReloadingAnimScale(float); // 0xb74f2
    void SetCommonAnimMotionParam(int); // 0xb7528
    void PlayAnimation(int, int, bool, float); // 0xb7564
    void SetRotationNode(const char *); // 0xb7630
    void addToFlatTree(CustomSceneNodeAnimatorSet *, float); // 0xb76c4
    void updateFlatTree(glitch::scene::ISceneNodeAnimator *, float); // 0xb7766
    void SetFreeLookJumpIntensities(float *, float *, float *, float *, float *); // 0xb78be
    void SetRollIntensities(float *, float *, float *, float *); // 0xb7910
    void SetMoveIntensities(float *, float *, float *, float *, float *, float *); // 0xb7954
    void SetFreeLookJumpAnimations(const char *, const char *, const char *, const char *, const char *); // 0xb7a14
    bool IsNotReloading(); // 0xb7b08
    bool IsReadyToShoot(); // 0xb7b2e
    bool TorsoAnimRunning(); // 0xb7b6a
    bool HurtAnimRunning(); // 0xb7b8c
    bool ShootAnimRunning(); // 0xb7bbe
    bool CommonAnimFinished(); // 0xb7bf0
    void RotateHead(float, float); // 0xb7c6c
    void SetMotionNode(const char *); // 0xb7d6a
    void SetJumpShootRollTransitionDuration(int); // 0xb7dfe
    void TorsoAnimStart(const char *, bool, float, int); // 0xb7e50
    static void HurtAnimFinishedCallback(glitch::scene::ITimelineController *, void *); // 0xb7f10
    void CommonAnimStart(const char *, bool, float, int); // 0xb7f50
    void HurtAnimStart(const char *, bool, float, float); // 0xb7fba
    void SetCurrentWeaponAnimationGroup(int); // 0xb8178
    void StateAnimSetSpeed(int, float); // 0xb8268
    static void AnimationEventCallback(const glitch::collada::STriggeredEvent &, void *); // 0xb861e
    void HandleEvents(const char *); // 0xb869c
    void updateAnimationTree(int); // 0xb8b7c
    void SetupCustomEvents(); // 0xb93b4
    void ConstructFilters(); // 0xba1e4
    void ConstructAnimators(); // 0xbac86

    glitch::scene::ISceneNode *m_unk_10; // +0x10
    boost::intrusive_ptr<glitch::collada::CAnimationSet> m_animationSet; // +0x14
    CustomSceneNodeAnimatorMixer *m_customSceneNodeAnimatorMixer; // +0x18
    std::vector<CustomSceneNodeAnimatorSet *> m_unk_1C; // +0x1C
    std::vector<CustomSceneNodeAnimatorBlender *> m_unk_28; // +0x28
    std::vector<CustomSceneNodeAnimatorMixer *> m_unk_34; // +0x34
    std::vector<glitch::collada::CSceneNodeAnimatorAdditive *> m_unk_40; // +0x40
    std::vector<glitch::collada::CSceneNodeAnimatorDelta *> m_unk_4C; // +0x4C
    CustomSceneNodeAnimatorBlender *m_customSceneNodeAnimatorBlender; // +0x58
    std::vector<CustomSceneNodeAnimatorSet *> m_unk_5C; // +0x5C
    std::vector<CustomSceneNodeAnimatorSet *> m_unk_68; // +0x68
    CustomSceneNodeAnimatorSet *m_unk_74; // +0x74
    CustomSceneNodeAnimatorSet *m_unk_78; // +0x78
    std::vector<BlendController *> m_unk_7C; // +0x7C
    std::vector<CContainerFilterNode> m_unk_88; // +0x88
    std::vector<CContainerFilterNode> m_unk_94; // +0x94
    CComponentListenerArray m_unk_A0; // +0xA0
    CComponentListenerArray m_unk_D4; // +0xD4
    CComponentListenerArray m_unk_108; // +0x108
    glitch::scene::ISceneNode *m_unk_13C; // +0x13C
    int m_unk_140; // +0x140
    glitch::scene::ISceneNode *m_unk_144; // +0x144
    int m_unk_148; // +0x148
    int m_unk_14C; // +0x14C
    float m_unk_150; // +0x150
    float m_unk_154; // +0x154
    float m_unk_158; // +0x158
    std::vector<std::string> m_unk_15C; // +0x15C
    unsigned int m_unk_168; // +0x168
    bool m_unk_16C; // +0x16C
    bool m_unk_16D; // +0x16D
    bool m_unk_16E; // +0x16E
    bool m_unk_16F; // +0x16F
    int m_unk_170; // +0x170
    int m_unk_174; // +0x174
    glitch::scene::ISceneNode *m_unk_178; // +0x178
    float m_unk_17C; // +0x17C
    float m_unk_180; // +0x180
    float m_unk_184; // +0x184
    CGameObject *m_gameObject; // +0x188
    CustomSceneNodeAnimatorSet *m_unk_18C; // +0x18C
    CustomSceneNodeAnimatorSet *m_unk_190; // +0x190
    int m_unk_194; // +0x194
    bool m_unk_198; // +0x198
    bool m_unk_199; // +0x199
    int m_unk_19C; // +0x19C
    int m_unk_1A0; // +0x1A0
    bool m_unk_1A4; // +0x1A4
    int m_unk_1A8; // +0x1A8
    int m_unk_1AC; // +0x1AC
    CComponentPlayerAnimation *m_componentPlayerAnimation; // +0x1B0
};
SIZE_IS(PlayerAnimationComponent, 0x1B4);
AT(PlayerAnimationComponent, m_unk_10, 0x10);
AT(PlayerAnimationComponent, m_unk_154, 0x154);
AT(PlayerAnimationComponent, m_componentPlayerAnimation, 0x1B0);

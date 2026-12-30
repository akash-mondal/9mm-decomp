#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/CComponentListenerArray.h"
#include "game/CSoundInfo.h"
#include "game/EventManager.h"
#include "game/IEventRecv.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/core/vector3d.h"

// size 0x20C
struct CGameObject : EventManager, IEventRecv {
    struct TMaterialNode;
    struct TMaterialPack;
    // size 0x18
    struct TMaterialNode {

        int m_unk_0; // +0x0
        int m_unk_4; // +0x4
        int m_unk_8; // +0x8
        std::vector<std::vector<CGameObject::TMaterialPack> > m_unk_C; // +0xC
    };
    // size 0x8
    struct TMaterialPack {
        HEADER_IMPLICIT(HEADER_INLINE ~TMaterialPack();) // 0xee7d4
        HEADER_INLINE CGameObject::TMaterialPack &operator=(const CGameObject::TMaterialPack &); // 0xeec2e

        boost::intrusive_ptr<glitch::video::CMaterial> m_unk_0; // +0x0
        boost::intrusive_ptr<glitch::video::CMaterialVertexAttributeMap> m_unk_4; // +0x4
    };
    virtual ~CGameObject(); // slot +0x00 0xe9c14
    virtual void OnReceiverAttached(unsigned int, bool); // slot +0x08 0xe8cfe
    virtual void OnReceiverDetached(unsigned int, bool); // slot +0x0C 0xe93ce
    virtual void Update(int); // slot +0x10 0xeb8ec
    virtual bool ForceUpdate(); // slot +0x14 0xe8426
    virtual void Draw(); // slot +0x18 0xe8e20
    virtual void Init(CZone *); // slot +0x1C 0xec870
    virtual void ReInit(CZone *); // slot +0x20 0xec552
    virtual void ResetObject(); // slot +0x24 0xe8330
    virtual void SetVisible(bool); // slot +0x28 0xe8d92
    HEADER_INLINE virtual bool IsVisible(); // slot +0x2C 0xed3ec
    virtual void SaveSave(CMemoryStream *); // slot +0x30 0xe8e7e
    virtual void SaveLoad(CMemoryStream *); // slot +0x34 0xec5a8
    virtual void ReceiveDamage(CDamage &); // slot +0x38 0xe8b66
    virtual void ReceiveFlash(int); // slot +0x3C 0xe8b2a
    virtual void onEvent(const IEvent *, const EventManager *); // slot +0x40 0xe88c6

    CGameObject(short); // 0xecbe6
    IComponent *GetComponent(int); // 0xe82f2
    const glitch::core::vector3df &GetScale() const { return m_scale; }
    void SetScale(const glitch::core::vector3df &); // 0xe8452
    void SetSceneNode(glitch::scene::ISceneNode *); // 0xe848a
    glitch::scene::ISceneNode *GetSceneNode(); // 0xe849c
    const glitch::core::vector3df &GetPosition() const { return m_unk_58; }
    bool IsTargetable() const; // 0xe84aa
    bool IsTargetVisible() const; // 0xe84c8
    float GetHealth() const; // 0xe84e6
    void SetHealth(float); // 0xe8500
    bool HasActorsCollision() const; // 0xe851c
    void GiveUp(); // 0xe8532
    void SwitchMaterials(int); // 0xe8538
    CAIGroup *GetGroup(); // 0xe8616
    void Validate(); // 0xe863c
    void SetTeam(char); // 0xe865c
    void ResetOldPosition(); // 0xe866e
    int GetTeam(); // 0xe8692
    bool IsEnemy(CGameObject *); // 0xe86ca
    void ReqInvalidate(); // 0xe8710
    void RemoveComponent(IComponent *); // 0xe8734
    void DetachAllEventsFromZone(CZone *); // 0xe8870
    int GetCurrentAnimationLength(); // 0xe88e4
    void PlayAnimation(const char *, int); // 0xe8910
    void PlayAnimation(const char *, bool, bool, int); // 0xe899c
    float GetHeight() const; // 0xe8a94
    float GetRadius() const; // 0xe8ab2
    bool IsDead() const; // 0xe8ad0
    float GetMaxHealth() const; // 0xe8b0c
    void AddComponent(IComponent *); // 0xe8bbe
    bool CheckCollisionWithRay(const Capsule &, TTarget &, bool) const; // 0xe8f64
    void SetMaterialsParamf(int, const char *, float); // 0xe8fb0
    static bool SetMaterialParamsFromRTT(boost::intrusive_ptr<glitch::video::CMaterial> &); // 0xe9080
    void SetOrientation(const glitch::core::vector3df &, const glitch::core::vector3df &); // 0xe91ae
    void DetachEventsFromGlobalEventManager(); // 0xe9462
    void DetachPlayerEventsFromGlobalEventManager(); // 0xe94e8
    void AttachAllEventsFromZone(CZone *); // 0xe956e
    void SetZone(CZone *); // 0xe95ba
    void Invalidate(); // 0xe966e
    void ChangeZone(CZone *); // 0xe96a2
    void SetPositionInternal(const glitch::core::vector3df &); // 0xe9730
    void SetPosition(const glitch::core::vector3df &); // 0xe9840
    void SnapToCollision(); // 0xe9888
    void OnEvent(int, const void *); // 0xe9982
    void Enable(bool); // 0xe99c0
    void BindParamsFromRTT(glitch::scene::ISceneNode *); // 0xe9ae0
    void CollectNodesWithMaterial_(glitch::scene::ISceneNode *); // 0xea238
    int AddMaterialToAllNodes(const char *, const char *); // 0xea4c8
    void InitMaterials(glitch::scene::ISceneNode *); // 0xea7ac
    void GetQuaternionRotation(glitch::core::quaternion &) const; // 0xead20
    void SetNode(glitch::scene::ISceneNode *); // 0xeae00
    void SetRotationQauternion(const glitch::core::quaternion &); // 0xeae8e
    void InitComponentCover(CComponentBuiltinCover *); // 0xeb048
    void SetRotationInternal(const glitch::core::vector3df &); // 0xeb230
    void AttachToObject(CGameObject *, const char *); // 0xeb488
    void SetRotation(const glitch::core::vector3df &); // 0xeb59c
    void UpdateAttachToObject(); // 0xeb83c
    void DetachFromObject(); // 0xec4c6
    void InitComponentBase(CComponentBase *, bool); // 0xec7c2
    void UpdateRotation(); // 0xec96e
    void RotateRoll(float); // 0xecaf6
    void RotatePitch(float); // 0xecb46
    void RotateYaw(float); // 0xecb96
    void InitComponentMesh(CComponentMesh *); // 0xecfce

    int m_unk_44; // +0x44
    int m_unk_48; // +0x48
    CPool *m_pool; // +0x4C
    bool m_unk_50; // +0x50
    int m_unk_54; // +0x54
    glitch::core::vector3df m_unk_58; // +0x58
    glitch::core::vector3df m_unk_64; // +0x64
    glitch::core::vector3df m_scale; // +0x70
    short m_unk_7C; // +0x7C
    bool m_isVisible; // +0x7E
    int m_team; // +0x80
    glitch::scene::ISceneNode *m_sceneNode; // +0x84
    glitch::core::stringc m_unk_88; // +0x88
    std::vector<glitch::scene::ISceneNode *> m_unk_8C; // +0x8C
    int m_unk_98; // +0x98
    glitch::core::vector3df m_unk_9C; // +0x9C
    glitch::core::vector3df m_unk_A8; // +0xA8
    glitch::core::vector3df m_unk_B4; // +0xB4
    glitch::core::vector3df m_unk_C0; // +0xC0
    CZone *m_unk_CC; // +0xCC
    CZone *m_unk_D0; // +0xD0
    std::vector<IComponent *> m_unk_D4; // +0xD4
    CAnimationComponent *m_animationComponent; // +0xE0
    PlayerAnimationComponent *m_playerAnimationComponent; // +0xE4
    NPCAnimationComponent *m_npcAnimationComponent; // +0xE8
    CSoldierAIComponent *m_unk_EC; // +0xEC
    CSoldierAIComponent *m_unk_F0; // +0xF0
    CEnemySpawnPointComponent *m_enemySpawnPointComponent; // +0xF4
    CMotionComponent *m_motionComponent; // +0xF8
    CTargetableComponent *m_targetableComponent; // +0xFC
    CHealthComponent *m_healthComponent; // +0x100
    CActorsCollisionComponent *m_actorsCollisionComponent; // +0x104
    CAwarenessComponent *m_awarenessComponent; // +0x108
    IComponent *m_unk_10C; // +0x10C
    CInteractiveComponent *m_interactiveComponent; // +0x110
    CDebugDrawComponent *m_debugDrawComponent; // +0x114
    IComponent *m_unk_118; // +0x118
    CDestroyableComponent *m_destroyableComponent; // +0x11C
    CAffectableComponent *m_affectableComponent; // +0x120
    CComponentBase *m_componentBase; // +0x124
    bool m_unk_128; // +0x128
    std::vector<TMaterial> m_unk_12C; // +0x12C
    int m_unk_138; // +0x138
    bool m_unk_13C; // +0x13C
    CComponentListenerArray m_componentListenerArray; // +0x140
    bool m_unk_174; // +0x174
    bool m_unk_175; // +0x175
    std::vector<CCoverPoint *> m_unk_178; // +0x178
    std::list<CSoundInfo> m_unk_184; // +0x184
    std::vector<int> m_unk_18C; // +0x18C
    CGameObject *m_gameObject; // +0x198
    glitch::scene::ISceneNode *m_unk_19C; // +0x19C
    glitch::core::matrix4 m_unk_1A0; // +0x1A0
    bool m_unk_1E4; // +0x1E4
    std::vector<void *> m_unk_1E8; // +0x1E8
    std::vector<CGameObject::TMaterialNode> m_unk_1F4; // +0x1F4
    bool m_unk_200; // +0x200
    int m_unk_204; // +0x204
    int m_unk_208; // +0x208
};
SIZE_IS(CGameObject, 0x20C);
AT(CGameObject, m_unk_44, 0x44);
AT(CGameObject, m_enemySpawnPointComponent, 0xF4);
AT(CGameObject, m_unk_208, 0x208);
SIZE_IS(CGameObject::TMaterialNode, 0x18);
AT(CGameObject::TMaterialNode, m_unk_0, 0x0);
AT(CGameObject::TMaterialNode, m_unk_C, 0xC);
SIZE_IS(CGameObject::TMaterialPack, 0x8);
AT(CGameObject::TMaterialPack, m_unk_0, 0x0);
AT(CGameObject::TMaterialPack, m_unk_4, 0x4);

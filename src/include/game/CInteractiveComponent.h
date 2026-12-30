#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponent.h"

// size 0x60
struct CInteractiveComponent : IComponent {
    enum EInteractiveIconState { EINTERACTIVE_ICON_STATE_2 = 2 }; // values seen in the code, names unknown
    virtual ~CInteractiveComponent(); // slot +0x00 0xa6ef2
    virtual void OnEvent(int, const void *); // slot +0x08 0xa6e02
    virtual int GetType() const; // slot +0x0C 0xa6d10
    virtual void Load(CMemoryStream *); // slot +0x10 0xa75b4
    virtual void Init(); // slot +0x14 0xa6e82
    virtual void ReInit(); // slot +0x18 0xa6d1a
    virtual void ResetComponent(); // slot +0x1C 0xa6cfc
    virtual IComponentBase *Update(int); // slot +0x20 0xa71b0
    virtual void SaveSave(CMemoryStream *); // slot +0x2C 0xa6f4a
    virtual void SaveLoad(CMemoryStream *); // slot +0x30 0xa7016
    virtual void Enable(bool); // slot +0x38 0xa72a6

    CInteractiveComponent(CGameObject *); // 0xa6c9c
    void SetState(CInteractiveComponent::EInteractiveIconState); // 0xa6d20
    void UpdateIconAnimation(); // 0xa6d2e
    Capsule GetInteractCapsule(); // 0xa6f82
    void ShowInteractInterface(bool); // 0xa6fc8
    bool CheckAngle(CGameObject *); // 0xa7056
    void Unavailable(); // 0xa73a8
    void Deactivate(); // 0xa7416
    void Activate(); // 0xa7484
    void Interact(CGameObject *); // 0xa74f2
    void CheckKeyboardInteract(CGameObject *); // 0xa75a0

    CComponentInteractive *m_componentInteractive; // +0x10
    int m_unk_14; // +0x14
    int m_unk_18; // +0x18
    int m_unk_1C; // +0x1C
    int m_unk_20; // +0x20
    int m_unk_24; // +0x24
    int m_unk_28; // +0x28
    int m_unk_2C; // +0x2C
    float m_unk_30; // +0x30
    float m_unk_34; // +0x34
    float m_unk_38; // +0x38
    float m_unk_3C; // +0x3C
    int m_unk_40; // +0x40
    int m_unk_44; // +0x44
    int m_unk_48; // +0x48
    int m_unk_4C; // +0x4C
    int m_state; // +0x50
    glitch::scene::ISceneNode *m_sceneNode; // +0x54
    glitch::scene::ISceneNodeAnimator *m_sceneNodeAnimator; // +0x58
    int m_unk_5C; // +0x5C
};
SIZE_IS(CInteractiveComponent, 0x60);
AT(CInteractiveComponent, m_componentInteractive, 0x10);
AT(CInteractiveComponent, m_unk_38, 0x38);
AT(CInteractiveComponent, m_unk_5C, 0x5C);

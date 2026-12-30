#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponent.h"

// size 0x28
struct CPickableComponent : IComponent {
    virtual ~CPickableComponent(); // slot +0x00 0xb61d4
    HEADER_INLINE virtual int GetType() const; // slot +0x0C 0xb6cde
    virtual void Load(CMemoryStream *); // slot +0x10 0xb6234
    virtual void Init(); // slot +0x14 0xb644a
    virtual void ReInit(); // slot +0x18 0xb5ed0
    virtual void ResetComponent(); // slot +0x1C 0xb5ede
    virtual void Update(int); // slot +0x20 0xb688c
    virtual void SaveSave(CMemoryStream *); // slot +0x2C 0xb6118
    virtual void SaveLoad(CMemoryStream *); // slot +0x30 0xb60aa
    HEADER_INLINE virtual void Enable(bool); // slot +0x38 0xb6ce8

    CPickableComponent(CGameObject *); // 0xb640e
    void ShowBillboardIcon(bool); // 0xb5eec
    bool IsInPlayerRadius() const; // 0xb5f6c
    void PlayPickUpWeaponSound() const; // 0xb5fe2
    void UpdateBillboardVisibility(); // 0xb62ee
    void PlayPickUpAmmoSound() const; // 0xb639c
    void Remove(); // 0xb658e
    void ForcePickupAsWeapon(); // 0xb666e

    CComponentPickableItem *m_componentPickableItem; // +0x10
    bool m_unk_14; // +0x14
    int m_unk_18; // +0x18
    glitch::scene::ISceneNode *m_sceneNode; // +0x1C
    int m_unk_20; // +0x20
    int m_unk_24; // +0x24
};
SIZE_IS(CPickableComponent, 0x28);
AT(CPickableComponent, m_componentPickableItem, 0x10);
AT(CPickableComponent, m_sceneNode, 0x1C);
AT(CPickableComponent, m_unk_24, 0x24);

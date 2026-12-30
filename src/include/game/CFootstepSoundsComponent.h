#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponent.h"

// size 0xF8
struct CFootstepSoundsComponent : IComponent {
    virtual ~CFootstepSoundsComponent(); // slot +0x00 0x9c676
    virtual void OnEvent(int, const void *); // slot +0x08 0x9c9bc
    virtual int GetType() const; // slot +0x0C 0x9c9c2
    virtual void Load(CMemoryStream *); // slot +0x10 0x9c92a
    virtual void Init(); // slot +0x14 0x9c8ea
    virtual void ReInit(); // slot +0x18 0x9c592
    virtual void ResetComponent(); // slot +0x1C 0x9c9b6
    virtual IComponentBase *Update(int); // slot +0x20 0x9c7e4

    CFootstepSoundsComponent(CGameObject *); // 0x9c516
    const char *GetRandomSoundId(ECollisionTypes) const; // 0x9c5bc
    void RegisterSounds(); // 0x9c5f4
    void PlayRandomSound(ECollisionTypes); // 0x9c710

    CComponentFootStepSoundsComponent *m_componentFootStepSoundsComponent; // +0x10
    int m_unk_14; // +0x14
    int m_unk_18; // +0x18
    char pad_1C[208]; // +0x1C
    ECollisionTypes m_unk_EC; // +0xEC
    bool m_unk_F0; // +0xF0
    bool m_unk_F1; // +0xF1
    int m_unk_F4; // +0xF4
};
SIZE_IS(CFootstepSoundsComponent, 0xF8);
AT(CFootstepSoundsComponent, m_componentFootStepSoundsComponent, 0x10);
AT(CFootstepSoundsComponent, m_unk_EC, 0xEC);
AT(CFootstepSoundsComponent, m_unk_F4, 0xF4);

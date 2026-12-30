#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponent.h"

// size 0x24
struct CEffectComponent : IComponent {
    virtual ~CEffectComponent(); // slot +0x00 0x9aa1e
    virtual void OnEvent(int, const void *); // slot +0x08 0x9a2c4
    HEADER_INLINE virtual int GetType() const; // slot +0x0C 0x9ab9e
    virtual void Load(CMemoryStream *); // slot +0x10 0x9a360
    virtual void Init(); // slot +0x14 0x9a8d6
    virtual void ReInit(); // slot +0x18 0x9a2be
    virtual void ResetComponent(); // slot +0x1C 0x9a2a2
    virtual void Update(int); // slot +0x20 0x9a334
    virtual void SetVisible(bool); // slot +0x24 0x9a402
    virtual void SaveSave(CMemoryStream *); // slot +0x2C 0x9a30c
    virtual void SaveLoad(CMemoryStream *); // slot +0x30 0x9a5ec

    CEffectComponent(CGameObject *); // 0x9a254
    bool IsAlive(); // 0x9a2ca
    void AddAffector(IFpsParticleAffector *); // 0x9a3c4
    void UnLoop(); // 0x9a43e
    void Loop(int); // 0x9a49c
    void RemoveAffector(IFpsParticleAffector *); // 0x9a51e
    void Restart(bool); // 0x9a55c
    void Deserialize(CMemoryStream &); // 0x9a646

    CComponentBuiltinEffect *m_componentBuiltinEffect; // +0x10
    std::vector<IFpsParticleSystemSceneNode *> m_unk_14; // +0x14
    glitch::core::stringc m_unk_20; // +0x20
};
SIZE_IS(CEffectComponent, 0x24);
AT(CEffectComponent, m_componentBuiltinEffect, 0x10);
AT(CEffectComponent, m_unk_20, 0x20);

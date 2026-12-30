#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponent.h"
#include "game/StateAutomat.h"

// size about 0x34 (never allocated alone)
struct CStateAutomatComponent : IComponent, StateAutomat::Interface {
    virtual ~CStateAutomatComponent(); // slot +0x00 0xe1064
    virtual void OnEvent(int, const void *); // slot +0x08 0xe114c
    HEADER_INLINE virtual void Load(CMemoryStream *); // slot +0x10 0xe19d4
    virtual void ResetComponent(); // slot +0x1C 0xe1248
    virtual void Update(int); // slot +0x20 0xe1180
    virtual void SaveSave(CMemoryStream *); // slot +0x2C 0xe1210
    virtual void SaveLoad(CMemoryStream *); // slot +0x30 0xe11da
    virtual void EnableAutomat(bool); // slot +0x3C 0xe0f9a
    virtual Structs::GameObjectState *SA_CreateStateData(int, CMemoryStream *); // slot +0x40 0xe10ea
    virtual GameObjectState *SA_CreateState(StateAutomat &, const Structs::SA_State &); // slot +0x44 0xe0fde
    virtual int SA_CheckCondition(const StateAutomat::State &, int); // slot +0x48 0xe13e8
    virtual void SA_ProcessScriptInstruction(int, int); // slot +0x4C 0xe1276
    virtual void SA_OnFocusGain(StateAutomat::State &); // slot +0x50 0xe16bc
    virtual void SA_OnUpdate(StateAutomat::State &, int); // slot +0x54 0xe0fbe
    virtual void SA_OnFocusLost(StateAutomat::State &); // slot +0x58 0xe0fce

    CStateAutomatComponent(CGameObject *); // 0xe0f36
    bool IsAutomatEnabled(); // 0xe0fa8
    void Load(glitch::core::stringc &); // 0xe1816

    StateAutomat *m_stateAutomat; // +0x14
    bool m_unk_8; // +0x18
    bool m_isAutomatEnabled; // +0x19
    char pad_1A[2]; // +0x1A
    std::vector<int> m_unk_1C; // +0x1C
    std::vector<const void *> m_unk_28; // +0x28
};
SIZE_IS(CStateAutomatComponent, 0x34); // estimated
AT(CStateAutomatComponent, m_stateAutomat, 0x14);
AT(CStateAutomatComponent, m_isAutomatEnabled, 0x19);
AT(CStateAutomatComponent, m_unk_1C, 0x1C);
AT(CStateAutomatComponent, m_unk_28, 0x28);

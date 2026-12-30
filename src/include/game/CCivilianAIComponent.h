#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/CStateAutomatComponent.h"
#include "game/IEventRecv.h"
#include "game/StateAutomat.h"

// size 0x40
struct CCivilianAIComponent : CStateAutomatComponent, IEventRecv {
    virtual ~CCivilianAIComponent(); // slot +0x00 0x135632
    virtual void OnEvent(int, const void *); // slot +0x08 0x135304
    virtual int GetType() const; // slot +0x0C 0x1356ac
    virtual void Load(CMemoryStream *); // slot +0x10 0x135588
    virtual void Init(); // slot +0x14 0x135568
    virtual void ReInit(); // slot +0x18 0x135182
    virtual void ResetComponent(); // slot +0x1C 0x13554c
    virtual IComponentBase *Update(int); // slot +0x20 0x13550a
    virtual void SaveSave(CMemoryStream *); // slot +0x2C 0x135542
    virtual void SaveLoad(CMemoryStream *); // slot +0x30 0x135538
    virtual Structs::GameObjectState *SA_CreateStateData(int, CMemoryStream *); // slot +0x40 0x1352fa
    virtual GameObjectState *SA_CreateState(StateAutomat &, const Structs::SA_State &); // slot +0x44 0x1352e6
    virtual bool SA_CheckCondition(const StateAutomat::State &, int); // slot +0x48 0x135288
    virtual CAwarenessComponent *SA_ProcessScriptInstruction(int, int); // slot +0x4C 0x1351de
    virtual void SA_OnFocusGain(StateAutomat::State &); // slot +0x50 0x1351ca
    virtual void SA_OnUpdate(StateAutomat::State &, int); // slot +0x54 0x1351b6
    virtual void SA_OnFocusLost(StateAutomat::State &); // slot +0x58 0x1351a2
    virtual unsigned int onEvent(const IEvent *, const EventManager *); // slot +0x5C 0x135192

    CCivilianAIComponent(CGameObject *); // 0x13566a
    void CheckJumpDir(); // 0x13530e

    CComponentCivilianAI *m_componentCivilianAI; // +0x38
    int m_unk_3C; // +0x3C
};
SIZE_IS(CCivilianAIComponent, 0x40);
AT(CCivilianAIComponent, m_componentCivilianAI, 0x38);
AT(CCivilianAIComponent, m_unk_3C, 0x3C);

#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0xC0
struct StateAutomat {
    struct Data;
    struct Interface;
    struct State;
    // size 0xC
    struct Data {
        ~Data(); // 0x7adde
        Data(glitch::core::stringc &, StateAutomat::Interface &); // 0x7b0c6

        int m_unk_0; // +0x0
        Structs::GameObjectState **m_unk_4; // +0x4
        int m_unk_8; // +0x8
    };
    // size about 0xC (never allocated alone)
    struct Interface {
        virtual Structs::GameObjectState *SA_CreateStateData(int, CMemoryStream *) = 0; // slot +0x00
        virtual GameObjectState *SA_CreateState(StateAutomat &, const Structs::SA_State &) = 0; // slot +0x04
        virtual bool SA_CheckCondition(const StateAutomat::State &, int) = 0; // slot +0x08
        virtual void SA_ProcessScriptInstruction(int, int) = 0; // slot +0x0C
        virtual void SA_OnFocusGain(StateAutomat::State &) = 0; // slot +0x10
        virtual void SA_OnUpdate(StateAutomat::State &, int) = 0; // slot +0x14
        virtual void SA_OnFocusLost(StateAutomat::State &) = 0; // slot +0x18

        StateAutomat *m_stateAutomat; // +0x4
        bool m_unk_8; // +0x8
        bool m_isAutomatEnabled; // +0x9
        char pad_A[2]; // +0xA
    };
    // size about 0x20 (never allocated alone)
    struct State {
        virtual ~State(); // slot +0x00 0x7a544
        virtual void FreeData(); // slot +0x08 0x7a5d8
        virtual void SaveSave(CMemoryStream *); // slot +0x0C 0x7a67a
        virtual void SaveLoad(CMemoryStream *); // slot +0x10 0x7a634

        State(StateAutomat &, const Structs::SA_State &); // 0x7b494

        const Structs::SA_State *m_sa_State; // +0x4
        StateAutomat *m_stateAutomat; // +0x8
        int m_unk_C; // +0xC
        int m_unk_10; // +0x10
        std::vector<int> m_unk_14; // +0x14
    };
    virtual ~StateAutomat(); // slot +0x00 0x7ae2c
    virtual void SaveSave(CMemoryStream *); // slot +0x08 0x7a8e2
    virtual void SaveLoad(CMemoryStream *); // slot +0x0C 0x7a80e
    virtual void OnFocusGain(StateAutomat::State &); // slot +0x10 0x7ac00
    virtual void OnUpdate(StateAutomat::State &, int); // slot +0x14 0x7ab18
    virtual void OnFocusLost(StateAutomat::State &); // slot +0x18 0x7a396
    virtual int CheckConditions(StateAutomat::State &, int *&, bool); // slot +0x1C 0x7a3aa
    virtual int CheckCondition(StateAutomat::State &, int); // slot +0x20 0x7a6c0

    StateAutomat(StateAutomat::Interface &, StateAutomat *); // 0x7ad44
    bool IsEntered(); // 0x7a382
    void ResetAllStates(); // 0x7a566
    void Update(int); // 0x7a9c8
    void Enter(); // 0x7ab58
    void Resume(); // 0x7abc0
    void Load(glitch::core::stringc *, int); // 0x7b282
    StateAutomat *GetSubAutomat(glitch::core::stringc *, int); // 0x7b3b2

    static std::map<glitch::core::stringc, StateAutomat::Data *> s_datas; // 0x58dc04

    std::vector<glitch::core::stringc> m_unk_4; // +0x4
    StateAutomat::Interface *m_interface; // +0x10
    StateAutomat::Data *m_data; // +0x14
    int m_unk_18; // +0x18
    StateAutomat::State **m_unk_1C; // +0x1C
    StateAutomat::State *m_state; // +0x20
    bool m_unk_24; // +0x24
    StateAutomat::State *m_unk_28; // +0x28
    StateAutomat *m_stateAutomat; // +0x2C
    int m_unk_30; // +0x30
    StateAutomat *m_unk_34[32]; // +0x34
    int m_unk_B4; // +0xB4
    int m_unk_B8; // +0xB8
    int m_unk_BC; // +0xBC
};
SIZE_IS(StateAutomat, 0xC0);
AT(StateAutomat, m_unk_4, 0x4);
AT(StateAutomat, m_state, 0x20);
AT(StateAutomat, m_unk_34, 0x34);
SIZE_IS(StateAutomat::Data, 0xC);
AT(StateAutomat::Data, m_unk_0, 0x0);
AT(StateAutomat::Data, m_unk_8, 0x8);
SIZE_IS(StateAutomat::Interface, 0xC); // estimated
AT(StateAutomat::Interface, m_stateAutomat, 0x4);
AT(StateAutomat::Interface, m_isAutomatEnabled, 0x9);
SIZE_IS(StateAutomat::State, 0x20); // estimated
AT(StateAutomat::State, m_sa_State, 0x4);
AT(StateAutomat::State, m_unk_C, 0xC);
AT(StateAutomat::State, m_unk_14, 0x14);

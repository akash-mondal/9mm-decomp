#include "game/StateAutomat.h"
#include "game/CMemoryStream.h"
#include "Structs/SA_State.h"

bool StateAutomat::IsEntered()
{
    return m_state != NULL;
}

void StateAutomat::OnFocusLost(StateAutomat::State &state)
{
    m_interface->SA_OnFocusLost(state);
}

void StateAutomat::ResetAllStates()
{
    if (m_unk_18 <= 0) {
        printf("assert %s failed(%d) %s\n", "m_numStates > 0", 0x2eb,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/AI/StateAutomat.cpp");
    }

    m_state = NULL;
    m_unk_28 = m_unk_1C[0];
    m_unk_24 = true;
    m_unk_B8 = 0;

    for (int i = 0; i < 32; ++i) {
        if (m_unk_34[i] != NULL)
            m_unk_34[i]->ResetAllStates();
    }
}

int StateAutomat::CheckCondition(StateAutomat::State &state, int condition)
{
    if (condition > 0x144)
        return condition - 0x145;

    switch (condition) {
    case 10:
        if (state.m_stateAutomat == NULL)
            return 1;
        return state.m_stateAutomat->m_state == NULL;
    case 12:
        if (m_unk_B8 < state.m_unk_C) {
            printf("assert %s failed(%d) %s\n", "m_time >= state.focusTime", 0x293,
                   "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/AI/StateAutomat.cpp");
        }
        return m_unk_B8 - state.m_unk_C;
    case 13:
        if (m_unk_B8 < state.m_unk_C) {
            printf("assert %s failed(%d) %s\n", "m_time >= state.focusTime", 0x298,
                   "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/AI/StateAutomat.cpp");
        }
        return (m_unk_B8 - state.m_unk_C) / 1000;
    case 14:
        return m_unk_B4;
    case 15:
        return m_unk_B4 * 10;
    case 16:
        return m_unk_BC;
    case 17:
        return 0;
    case 23:
        return m_state->m_unk_10;
    case -1:
        if (state.m_stateAutomat != NULL)
            return CheckCondition(state, 10);
        break;
    default:
        break;
    }

    return m_interface->SA_CheckCondition(state, condition);
}

void StateAutomat::SaveLoad(CMemoryStream *stream)
{
    int stateId = stream->ReadInt();
    if (stateId >= 0 && stateId < m_unk_18)
        m_state = m_unk_1C[stateId];
    else
        m_state = NULL;

    int nextStateId = stream->ReadInt();
    if (nextStateId >= 0 && nextStateId < m_unk_18)
        m_unk_28 = m_unk_1C[nextStateId];
    else
        m_unk_28 = NULL;

    stream->Read(m_unk_24);
    stream->Read(m_unk_B4);
    stream->Read(m_unk_B8);
    stream->Read(m_unk_BC);

    for (int i = 0; i < m_unk_18; ++i)
        m_unk_1C[i]->SaveLoad(stream);

    for (int i = 0; i < 32; ++i) {
        if (m_unk_34[i] != NULL)
            m_unk_34[i]->SaveLoad(stream);
    }
}

void StateAutomat::SaveSave(CMemoryStream *stream)
{
    int stateId = -1;
    for (int i = 0; i < m_unk_18; ++i) {
        if (m_state == m_unk_1C[i]) {
            stateId = i;
            break;
        }
    }
    stream->WriteInt(stateId);

    int nextStateId = -1;
    for (int i = 0; i < m_unk_18; ++i) {
        if (m_unk_28 == m_unk_1C[i]) {
            nextStateId = i;
            break;
        }
    }
    stream->WriteInt(nextStateId);

    stream->Write(m_unk_24);
    stream->Write(m_unk_B4);
    stream->Write(m_unk_B8);
    stream->Write(m_unk_BC);

    for (int i = 0; i < m_unk_18; ++i)
        m_unk_1C[i]->SaveSave(stream);

    for (int i = 0; i < 32; ++i) {
        if (m_unk_34[i] != NULL)
            m_unk_34[i]->SaveSave(stream);
    }
}

void StateAutomat::Update(int delta)
{
    while (true) {
        bool canRepeat = true;

        if (m_unk_24) {
            StateAutomat::State *previous = m_state;
            if (previous != NULL)
                OnFocusLost(*previous);

            m_state = m_unk_28;
            m_unk_24 = false;
            if (m_state == NULL)
                break;

            if (previous != m_state)
                m_state->m_unk_10 = 0;
            else
                m_state->m_unk_10++;

            canRepeat = m_state->m_unk_C != m_unk_B8;
            OnFocusGain(*m_state);
        }

        if (m_state != NULL) {
            OnUpdate(*m_state, delta);

            int index = 0;
            while (index < m_state->m_sa_State->m_unk_10) {
                int *condition = m_state->m_sa_State->m_unk_18[index];
                int targetStateId = condition[m_state->m_sa_State->m_unk_14[index] - 1];

                bool matched = CheckConditions(*m_state, condition, true);
                ++index;
                if (matched) {
                    if (targetStateId != -1) {
                        if (targetStateId < 0 || targetStateId >= m_unk_18) {
                            printf("assert %s failed(%d) %s\n",
                                   "0 <= stateId && stateId < m_numStates", 0x1d7,
                                   "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/AI/StateAutomat.cpp");
                        }
                        m_unk_28 = m_unk_1C[targetStateId];
                    } else {
                        m_unk_28 = NULL;
                    }
                    m_unk_24 = true;
                    break;
                }
            }
        }

        if (!canRepeat || !m_unk_24)
            break;
    }

    m_unk_B8 += delta;
}

void StateAutomat::OnUpdate(StateAutomat::State &state, int delta)
{
    StateAutomat *automat = state.m_stateAutomat;
    if (automat == NULL) {
        m_interface->SA_OnUpdate(state, delta);
        return;
    }

    if (automat->m_state != NULL)
        automat->Update(delta);
}

void StateAutomat::Enter()
{
    if (m_unk_18 <= 0) {
        printf("assert %s failed(%d) %s\n", "m_numStates > 0", 0x124,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/AI/StateAutomat.cpp");
    }

    m_state = NULL;
    m_unk_28 = m_unk_1C[0];
    m_unk_24 = true;
    m_unk_B8 = 0;
    Update(0);
}

void StateAutomat::Resume()
{
    StateAutomat *automat = this;
    for (;;) {
        StateAutomat::State *state = automat->m_state;
        if (state == NULL) {
            automat->Enter();
            return;
        }
        automat->m_interface->SA_OnFocusGain(*state);
        state = automat->m_state;
        automat = state->m_stateAutomat;
        if (automat == NULL)
            return;
    }
}

void StateAutomat::OnFocusGain(StateAutomat::State &state)
{
    m_interface->SA_OnFocusGain(state);
    m_unk_B4 = rand() % 100;
    state.m_unk_C = m_unk_B8;

    if (state.m_sa_State->m_unk_8 > 0) {
        if (state.m_unk_14.empty()) {
            for (int i = 0; i < state.m_sa_State->m_unk_8; ++i)
                state.m_unk_14.push_back(i);
            std::random_shuffle(state.m_unk_14.begin(), state.m_unk_14.end());
        }
        m_unk_BC = state.m_unk_14.back();
        state.m_unk_14.pop_back();
    } else {
        m_unk_BC = -1;
    }

    StateAutomat *automat = state.m_stateAutomat;
    if (automat == NULL)
        return;

    const char *stateName = state.m_sa_State->m_unk_4.c_str();
    const char *secondaryName = "SecondaryNoReenter";
    bool isSecondary = true;
    for (int i = 0; i < 19; ++i) {
        if (stateName[i] != secondaryName[i]) {
            isSecondary = false;
            break;
        }
    }

    if (isSecondary)
        automat->Resume();
    else
        automat->Enter();
}

__attribute__((optnone)) StateAutomat::StateAutomat(StateAutomat::Interface &interface, StateAutomat *parent)
    : m_interface(&interface)
    , m_data(NULL)
    , m_unk_18(0)
    , m_unk_1C(NULL)
    , m_state(NULL)
    , m_unk_24(false)
    , m_unk_28(NULL)
    , m_stateAutomat(parent)
    , m_unk_30(0)
    , m_unk_B4(0)
    , m_unk_B8(0)
{
    memset(m_unk_34, 0, 0x80);
}

__attribute__((optnone)) StateAutomat::~StateAutomat()
{
    if (m_data != NULL) {
        --m_data->m_unk_8;
        if (m_data->m_unk_8 == 0) {
            for (int i = 0; i < m_unk_18; ++i)
                m_unk_1C[i]->FreeData();

            std::map<glitch::core::stringc, StateAutomat::Data *>::iterator it =
                s_datas.find(m_unk_4[0]);
            if (it == s_datas.end()) {
                printf("assert %s failed(%d) %s\n", "it != s_datas.end()", 0xc1,
                       "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/AI/StateAutomat.cpp");
            }
            if (it->second != m_data) {
                printf("assert %s failed(%d) %s\n", "it->second == m_data", 0xc2,
                       "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/AI/StateAutomat.cpp");
            }
            s_datas.erase(it);
            delete m_data;
        }
    }

    for (int i = 0; i < m_unk_18; ++i)
        delete m_unk_1C[i];
    delete[] m_unk_1C;

    for (int i = 0; i < m_unk_30; ++i)
        delete m_unk_34[i];
}

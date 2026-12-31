// Gameplay/Core/AI/StateAutomat.cpp
#include "game/StateAutomat.h"
#include "game/GameObjectState.h"
#include "game/CMemoryStream.h"
#include "Structs/GameObjectState.h"
#include "Structs/SA_State.h"
#include "glitch/IDevice.h"
#include "glitch/io/IFileSystem.h"
#include "glitch/io/IReadFile.h"

#define STATE_AUTOMAT_FILE "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/AI/StateAutomat.cpp"

extern glitch::IDevice *g_device;

std::map<glitch::core::stringc, StateAutomat::Data *> StateAutomat::s_datas;

static inline bool IsFinished(const StateAutomat *automat)
{
    return automat == NULL || automat->m_state == NULL;
}

static inline int GetStateId(const StateAutomat &automat, StateAutomat::State *state)
{
    const int count = automat.m_unk_18;
    for (int i = 0; i < count; ++i) {
        if (automat.m_unk_1C[i] == state)
            return i;
    }
    return -1;
}

static inline StateAutomat::State *GetStateById(const StateAutomat &automat, int id)
{
    return id >= 0 && id < automat.m_unk_18 ? automat.m_unk_1C[id] : NULL;
}

bool StateAutomat::IsEntered()
{
    return m_state != NULL;
}

void StateAutomat::OnFocusLost(StateAutomat::State &state)
{
    m_interface->SA_OnFocusLost(state);
}

int StateAutomat::CheckConditions(StateAutomat::State &state, int *&expr, bool evaluate)
{
    int op = *expr;
    ++expr;

    if (op == 0) {
        return CheckConditions(state, expr, evaluate) == 0;
    }

    if (static_cast<unsigned int>(op - 1) <= 8) {
        int left = CheckConditions(state, expr, evaluate);
        if ((op == 1 && left == 0) || (op == 2 && left != 0)) {
            evaluate = false;
        }
        int right = CheckConditions(state, expr, evaluate);

        switch (op) {
        case 1:
            return left && right;
        case 2:
            return left || right;
        case 3:
            return (left && !right) || (!left && right);
        case 4:
            return left < right;
        case 5:
            return left <= right;
        case 6:
            return left > right;
        case 7:
            return left >= right;
        case 8:
            return left == right;
        case 9:
            return left != right;
        default:
            break;
        }
    }

    if (!evaluate) {
        return true;
    }
    return CheckCondition(state, op);
}

StateAutomat::State::~State()
{
}

void StateAutomat::ResetAllStates()
{
    if (m_unk_18 <= 0) {
        printf("assert %s failed(%d) %s\n", "m_numStates > 0", 0x2eb,
               STATE_AUTOMAT_FILE);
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

void StateAutomat::State::FreeData()
{
    for (int i = 0; i < m_sa_State->m_unk_10; ++i)
        delete[] m_sa_State->m_unk_18[i];

    delete[] m_sa_State->m_unk_18;
    delete[] m_sa_State->m_unk_14;
}

void StateAutomat::State::SaveLoad(CMemoryStream *stream)
{
    stream->Read(m_unk_C);
    stream->Read(m_unk_10);
    stream->Read(m_unk_14);
}

void StateAutomat::State::SaveSave(CMemoryStream *stream)
{
    stream->Write(m_unk_C);
    stream->Write(m_unk_10);
    stream->Write(m_unk_14);
}

int StateAutomat::CheckCondition(StateAutomat::State &state, int condition)
{
    if (condition > 0x144)
        return condition - 0x145;

    switch (condition) {
    case 10:
        return IsFinished(state.m_stateAutomat);
    case 12:
        if (m_unk_B8 < state.m_unk_C) {
            printf("assert %s failed(%d) %s\n", "m_time >= state.focusTime", 0x293,
                   STATE_AUTOMAT_FILE);
        }
        return m_unk_B8 - state.m_unk_C;
    case 13:
        if (m_unk_B8 < state.m_unk_C) {
            printf("assert %s failed(%d) %s\n", "m_time >= state.focusTime", 0x298,
                   STATE_AUTOMAT_FILE);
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
    m_state = GetStateById(*this, stream->ReadInt());
    m_unk_28 = GetStateById(*this, stream->ReadInt());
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
    stream->WriteInt(GetStateId(*this, m_state));
    stream->WriteInt(GetStateId(*this, m_unk_28));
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
    bool timeAdvanced;
    do {
        timeAdvanced = true;

        if (m_unk_24) {
            StateAutomat::State *previous = m_state;
            if (previous != NULL)
                OnFocusLost(*previous);

            m_state = m_unk_28;
            m_unk_24 = false;
            if (m_state == NULL)
                break;

            const int lastFocusTime = m_state->m_unk_C;
            const int now = m_unk_B8;
            if (previous != m_state)
                m_state->m_unk_10 = 0;
            else
                previous->m_unk_10++;

            timeAdvanced = lastFocusTime != now;
            OnFocusGain(*m_state);
        }

        if (m_state != NULL) {
            OnUpdate(*m_state, delta);

            for (int i = 0; i < m_state->m_sa_State->m_unk_10; ++i) {
                int *condition = m_state->m_sa_State->m_unk_18[i];
                const int stateId = condition[m_state->m_sa_State->m_unk_14[i] - 1];

                if (CheckConditions(*m_state, condition, true)) {
                    if (stateId != -1) {
                        if (!(0 <= stateId && stateId < m_unk_18)) {
                            printf("assert %s failed(%d) %s\n",
                                   "0 <= stateId && stateId < m_numStates", 0x1d7,
                                   STATE_AUTOMAT_FILE);
                        }
                        m_unk_28 = m_unk_1C[stateId];
                    } else {
                        m_unk_28 = NULL;
                    }
                    m_unk_24 = true;
                    break;
                }
            }
        }
    } while (timeAdvanced && m_unk_24);

    m_unk_B8 += delta;
}

void StateAutomat::OnUpdate(StateAutomat::State &state, int delta)
{
    if (state.m_stateAutomat != NULL) {
        if (state.m_stateAutomat->m_state != NULL)
            state.m_stateAutomat->Update(delta);
    } else {
        m_interface->SA_OnUpdate(state, delta);
    }
}

void StateAutomat::Enter()
{
    if (m_unk_18 <= 0) {
        printf("assert %s failed(%d) %s\n", "m_numStates > 0", 0x124,
               STATE_AUTOMAT_FILE);
    }

    m_state = NULL;
    m_unk_28 = m_unk_1C[0];
    m_unk_24 = true;
    m_unk_B8 = 0;
    Update(0);
}

void StateAutomat::Resume()
{
    if (m_state != NULL) {
        m_interface->SA_OnFocusGain(*m_state);
        if (m_state->m_stateAutomat != NULL)
            m_state->m_stateAutomat->Resume();
    } else {
        Enter();
    }
}

void StateAutomat::OnFocusGain(StateAutomat::State &state)
{
    m_interface->SA_OnFocusGain(state);
    m_unk_B4 = rand() % 100;
    state.m_unk_C = m_unk_B8;

    if (state.m_sa_State->m_unk_8 > 0) {
        if (state.m_unk_14.size() == 0) {
            for (int i = 0; i < state.m_sa_State->m_unk_8; ++i)
                state.m_unk_14.push_back(i);
            std::random_shuffle(state.m_unk_14.begin(), state.m_unk_14.end());
        }
        m_unk_BC = state.m_unk_14.back();
        state.m_unk_14.pop_back();
    } else {
        m_unk_BC = -1;
    }

    if (state.m_stateAutomat != NULL) {
        if (strcmp(state.m_sa_State->m_unk_4.c_str(), "SecondaryNoReenter") == 0)
            state.m_stateAutomat->Resume();
        else
            state.m_stateAutomat->Enter();
    }
}

StateAutomat::StateAutomat(StateAutomat::Interface &interface, StateAutomat *parent)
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
    bzero(m_unk_34, sizeof(m_unk_34));
}

StateAutomat::Data::~Data()
{
    for (int i = 0; i < m_unk_0; ++i)
    {
        Structs::SA_State *state =
            reinterpret_cast<Structs::SA_State *>(m_unk_4[i]);
        if (state)
            delete state;
    }

    delete[] m_unk_4;
}

StateAutomat::~StateAutomat()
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
                       STATE_AUTOMAT_FILE);
            }
            if (it->second != m_data) {
                printf("assert %s failed(%d) %s\n", "it->second == m_data", 0xc2,
                       STATE_AUTOMAT_FILE);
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

StateAutomat::Data::Data(glitch::core::stringc &filename, StateAutomat::Interface &interface)
    : m_unk_0(0), m_unk_4(NULL), m_unk_8(0)
{
    glitch::core::stringc path = filename;
    path.append(".graphml");

    glitch::io::IReadFile *file = g_device->m_fileSystem->createAndOpenFile(path.c_str());
    if (!file)
        return;

    const unsigned int size = file->getSize();
    char *data = new char[size];
    file->read(data, size);
    file->drop();

    CMemoryStream *stream = new CMemoryStream(data, size, true);

    m_unk_0 = stream->ReadInt();
    m_unk_4 = new Structs::GameObjectState *[m_unk_0];
    int i = 0;
    while (i < m_unk_0) {
        const int type = stream->ReadInt();
        stream->m_unk_C -= 4;
        if (stream->m_unk_C > stream->m_unk_8)
            printf("assert %s failed(%d) %s\n", "m_pos <= m_length", 26,
                   "../../src/IO/Memory/MemoryStream.h");

        Structs::GameObjectState *state = interface.SA_CreateStateData(type, stream);
        if (!state)
            printf("assert %s failed(%d) %s\n", "data", 138,
                   STATE_AUTOMAT_FILE);
        m_unk_4[i] = state;
        ++i;
    }
}

void StateAutomat::Load(glitch::core::stringc *stateNames, int count)
{
    for (int i = 0; i < count; ++i)
        m_unk_4.push_back(stateNames[i]);

    glitch::core::stringc &name = m_unk_4[0];
    std::map<glitch::core::stringc, StateAutomat::Data *>::const_iterator it = s_datas.find(name);
    if (it != s_datas.end()) {
        m_data = it->second;
    } else {
        m_data = new StateAutomat::Data(name, *m_interface);
        s_datas[name] = m_data;
    }

    ++m_data->m_unk_8;
    m_unk_18 = m_data->m_unk_0;
    m_unk_1C = new StateAutomat::State *[m_unk_18];

    for (int i = 0; i < m_unk_18; ++i) {
        StateAutomat::State *state =
            m_interface->SA_CreateState(*this, *m_data->m_unk_4[i]);
        if (state == NULL) {
            printf("assert %s failed(%d) %s\n", "state", 0xf6,
                   STATE_AUTOMAT_FILE);
        }
        m_unk_1C[i] = state;
    }
}

StateAutomat *StateAutomat::GetSubAutomat(glitch::core::stringc *stateNames, int count)
{
    if (m_stateAutomat != NULL)
        return m_stateAutomat->GetSubAutomat(stateNames, count);

    if (count <= 0) {
        printf("assert %s failed(%d) %s\n", "count > 0", 0x106, STATE_AUTOMAT_FILE);
    }

    StateAutomat *subAutomat;
    const int subAutomatCount = m_unk_30;
    for (int i = 0; i < subAutomatCount; ++i) {
        subAutomat = m_unk_34[i];
        if (subAutomat->m_unk_4[0].compare(*stateNames) == 0)
            return subAutomat;
    }

    subAutomat = new StateAutomat(*m_interface, this);
    subAutomat->Load(stateNames, count);

    if (m_unk_30 >= 0x20) {
        printf("assert %s failed(%d) %s\n", "m_numSubAutomats < k_maxSubAutomats", 0x119,
               STATE_AUTOMAT_FILE);
    }

    m_unk_34[m_unk_30] = subAutomat;
    ++m_unk_30;
    return subAutomat;
}

StateAutomat::State::State(StateAutomat &stateAutomat, const Structs::SA_State &stateData)
    : m_sa_State(&stateData),
      m_stateAutomat(0),
      m_unk_C(-1),
      m_unk_10(0)
{
    glitch::core::stringc stateName(m_sa_State->m_unk_4);

    glitch::core::stringc *subAutomatNames = &stateName;
    int subAutomatCount = 1;

    if (!stateName.empty())
    {
        if (strncmp(stateName.c_str(), "Secondary", 9) == 0)
        {
            subAutomatCount = static_cast<int>(stateAutomat.m_unk_4.size()) - 1;
            if (subAutomatCount > 0)
                subAutomatNames = &stateAutomat.m_unk_4[1];
        }

        if (subAutomatCount > 0)
            m_stateAutomat = stateAutomat.GetSubAutomat(subAutomatNames, subAutomatCount);
    }
}

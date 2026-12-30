#include "game/StateAutomat.h"
#include "game/CMemoryStream.h"
#include "Structs/SA_State.h"
#include "functions.h"
#include "globals.h"

extern void *g_00520f18;

DEFINED_IN_HEADER(StateAutomat::State::~State() {})

StateAutomat::State::State(StateAutomat &stateAutomat, const Structs::SA_State &stateData)
    : m_sa_State(&stateData),
      m_stateAutomat(0),
      m_unk_C(-1),
      m_unk_10(0)
{
    glitch::core::stringc stateName(stateData.m_unk_4);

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

void StateAutomat::State::SaveSave(CMemoryStream *stream)
{
    stream->Write(m_unk_C);
    stream->Write(m_unk_10);
    stream->Write(m_unk_14);
}

void StateAutomat::State::SaveLoad(CMemoryStream *stream)
{
    stream->Read(m_unk_C);
    stream->Read(m_unk_10);
    stream->Read(m_unk_14);
}

void StateAutomat::State::FreeData()
{
    for (int i = 0; i < m_sa_State->m_unk_10; ++i)
        delete[] m_sa_State->m_unk_18[i];

    delete[] m_sa_State->m_unk_18;
    delete[] m_sa_State->m_unk_14;
}

StateAutomat::State::~State()
{
}

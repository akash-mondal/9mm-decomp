#include "game/CStateAutomatComponent.h"
#include "game/CMemoryStream.h"
#include "game/GameObjectState.h"
#include "Structs/GameObjectState.h"

namespace {

const char *const kStateAutomatComponentSource =
    "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Components/StateAutomat/StateAutomatComponent.cpp";

}

void CStateAutomatComponent::ResetComponent()
{
    if (m_stateAutomat != NULL)
        m_stateAutomat->ResetAllStates();

    m_isAutomatEnabled = true;
}

void CStateAutomatComponent::SaveSave(CMemoryStream *stream)
{
    m_stateAutomat->SaveSave(stream);
    stream->Write(m_isAutomatEnabled);
}

void CStateAutomatComponent::SaveLoad(CMemoryStream *stream)
{
    m_stateAutomat->SaveLoad(stream);
    stream->Read(m_isAutomatEnabled);
}

void CStateAutomatComponent::Update(int delta)
{
    if (m_stateAutomat != NULL && m_isAutomatEnabled) {
        if (!m_stateAutomat->IsEntered())
            m_stateAutomat->Enter();

        CStateAutomatComponent::m_unk_8 = true;
        m_stateAutomat->Update(delta);
        CStateAutomatComponent::m_unk_8 = false;
    }

    m_unk_1C.clear();
    m_unk_28.clear();
}

void CStateAutomatComponent::OnEvent(int eventType, const void *eventData)
{
    m_unk_1C.push_back(eventType);
    m_unk_28.push_back(eventData);
}

Structs::GameObjectState *CStateAutomatComponent::SA_CreateStateData(
    int type, CMemoryStream *stream)
{
    if (type == 1) {
        Structs::GameObjectState *state = new Structs::GameObjectState();
        state->Read(stream);
        return state;
    } else {
        printf("assert %s failed(%d) %s\n", "false", 0x9f,
               kStateAutomatComponentSource);
        return 0;
    }
}

CStateAutomatComponent::~CStateAutomatComponent()
{
    if (m_stateAutomat != NULL) {
        delete m_stateAutomat;
        m_stateAutomat = NULL;
    }
}

GameObjectState *CStateAutomatComponent::SA_CreateState(
    StateAutomat &stateAutomat, const Structs::SA_State &state)
{
    if (state.m_unk_0 == 1) {
        return new GameObjectState(
            stateAutomat,
            static_cast<const Structs::GameObjectState &>(state),
            IComponent::m_gameObject);
    } else {
        printf("assert %s failed(%d) %s\n", "false", 0xab,
               kStateAutomatComponentSource);
        return 0;
    }
}

void CStateAutomatComponent::SA_OnFocusLost(StateAutomat::State &)
{
}

void CStateAutomatComponent::SA_OnUpdate(StateAutomat::State &, int)
{
}

bool CStateAutomatComponent::IsAutomatEnabled()
{
    return m_isAutomatEnabled;
}

void CStateAutomatComponent::EnableAutomat(bool enabled)
{
    m_isAutomatEnabled = enabled;
}

CStateAutomatComponent::CStateAutomatComponent(CGameObject *gameObject)
    : IComponent(gameObject)
    , m_stateAutomat(NULL)
    , m_unk_8(false)
    , m_isAutomatEnabled(true)
{
}

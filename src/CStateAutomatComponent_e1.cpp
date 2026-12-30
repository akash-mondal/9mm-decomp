#include "game/CStateAutomatComponent.h"
#include "game/CMemoryStream.h"
#include "game/GameObjectState.h"
#include "Structs/GameObjectState.h"

extern char g_00522628[];
extern char g_0052268c[];

namespace {

const char *const kStateAutomatComponentSource =
    "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Components/StateAutomat/StateAutomatComponent.cpp";

}

extern "C" void __cxa_pure_virtual()
{
}

CStateAutomatComponent::CStateAutomatComponent(CGameObject *gameObject)
{
    IComponent::m_gameObject = gameObject;
    IComponent::m_unk_8 = NULL;
    IComponent::m_unk_C = false;
    IComponent::m_unk_D = true;
    StateAutomat::Interface::m_stateAutomat = NULL;
    StateAutomat::Interface::m_unk_8 = false;
    StateAutomat::Interface::m_isAutomatEnabled = true;
    *reinterpret_cast<void **>(this) = &g_00522628;
    StateAutomat::Interface *interfaceBase = this;
    *reinterpret_cast<void **>(interfaceBase) = &g_0052268c;
}

void CStateAutomatComponent::EnableAutomat(bool enabled)
{
    m_isAutomatEnabled = enabled;
}

bool CStateAutomatComponent::IsAutomatEnabled()
{
    return m_isAutomatEnabled;
}

__attribute__((noinline, optnone))
void CStateAutomatComponent::SA_OnUpdate(StateAutomat::State &, int)
{
}

__attribute__((noinline, optnone))
void CStateAutomatComponent::SA_OnFocusLost(StateAutomat::State &)
{
}

GameObjectState *CStateAutomatComponent::SA_CreateState(
    StateAutomat &stateAutomat, const Structs::SA_State &state)
{
    if (state.m_unk_0 != 1) {
        printf("assert %s failed(%d) %s\n", "false", 0xab,
               kStateAutomatComponentSource);
        return NULL;
    }

    return new GameObjectState(
        stateAutomat,
        static_cast<const Structs::GameObjectState &>(state),
        IComponent::m_gameObject);
}

CStateAutomatComponent::~CStateAutomatComponent()
{
    *reinterpret_cast<void **>(this) = &g_00522628;
    StateAutomat::Interface *interfaceBase = this;
    *reinterpret_cast<void **>(interfaceBase) = &g_0052268c;
    if (m_stateAutomat != NULL) {
        delete m_stateAutomat;
        m_stateAutomat = NULL;
    }
}

Structs::GameObjectState *CStateAutomatComponent::SA_CreateStateData(
    int type, CMemoryStream *stream)
{
    if (type != 1) {
        printf("assert %s failed(%d) %s\n", "false", 0x9f,
               kStateAutomatComponentSource);
        return NULL;
    }

    Structs::GameObjectState *state = new Structs::GameObjectState();
    state->Read(stream);
    return state;
}

void CStateAutomatComponent::OnEvent(int eventType, const void *eventData)
{
    m_unk_1C.push_back(eventType);
    m_unk_28.push_back(eventData);
}

void CStateAutomatComponent::Update(int delta)
{
    StateAutomat *stateAutomat = m_stateAutomat;
    if (stateAutomat != NULL && m_isAutomatEnabled) {
        if (!stateAutomat->IsEntered())
            stateAutomat->Enter();

        StateAutomat::Interface::m_unk_8 = true;
        stateAutomat->Update(delta);
        StateAutomat::Interface::m_unk_8 = false;
    }

    m_unk_1C.clear();
    m_unk_28.clear();
}

void CStateAutomatComponent::SaveLoad(CMemoryStream *stream)
{
    m_stateAutomat->SaveLoad(stream);
    stream->Read(m_isAutomatEnabled);
}

void CStateAutomatComponent::SaveSave(CMemoryStream *stream)
{
    m_stateAutomat->SaveSave(stream);
    stream->Write(m_isAutomatEnabled);
}

void CStateAutomatComponent::ResetComponent()
{
    if (m_stateAutomat != NULL)
        m_stateAutomat->ResetAllStates();

    m_isAutomatEnabled = true;
}

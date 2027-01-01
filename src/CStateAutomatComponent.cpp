#include "game/CStateAutomatComponent.h"
#include "Structs/GameObjectState.h"
#include "game/CGameObject.h"
#include "game/CMotionComponent.h"
#include "game/NPCAnimationComponent.h"
#include "game/CAwarenessComponent.h"
#include "game/CHealthComponent.h"
#include "game/CLevel.h"
#include "glitch/core/vector3d.h"
#include "game/CMemoryStream.h"
#include "game/GameObjectState.h"

namespace {

const char *const kStateAutomatComponentSource =
    "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Components/StateAutomat/StateAutomatComponent.cpp";

}

void CStateAutomatComponent::Load(CMemoryStream *)
{
}

void CStateAutomatComponent::Load(glitch::core::stringc &script)
{
    std::vector<glitch::core::stringc> tokens;
    int length = script.length();
    for (int start = script.find_first_not_of(" ,;", 0); start != -1 && start < length;
         start = script.find_first_not_of(" ,;", start)) {
        int end = script.find_first_of(" ,;", start);
        if (end == -1) {
            tokens.push_back(script.substr(start, script.length() - start));
            break;
        }

        tokens.push_back(script.substr(start, end - start));
        start = end;
    }

    if (tokens.size() != 0) {
        m_stateAutomat = new StateAutomat(*this, NULL);
        m_stateAutomat->Load(&tokens[0], tokens.size());
    }
}

void CStateAutomatComponent::SA_OnFocusGain(StateAutomat::State &state)
{
    if (!static_cast<const Structs::GameObjectState *>(state.m_sa_State)->m_unk_1C.empty()
        && !m_gameObject->m_motionComponent->m_unk_16C
        && m_gameObject->m_npcAnimationComponent) {
        if (!m_gameObject->IsDead())
            m_gameObject->m_motionComponent->StopMotion(true);

        m_gameObject->m_npcAnimationComponent->PlayAnimation(
            static_cast<const Structs::GameObjectState *>(state.m_sa_State)->m_unk_1C.c_str(),
            static_cast<const Structs::GameObjectState *>(state.m_sa_State)->m_unk_28,
            static_cast<const Structs::GameObjectState *>(state.m_sa_State)->m_unk_20 != 0);
        m_gameObject->m_npcAnimationComponent->SetCurrentAnimationSpeed(
            static_cast<float>(static_cast<const Structs::GameObjectState *>(state.m_sa_State)->m_unk_24) * 0.01f);
    }

    if (static_cast<const Structs::GameObjectState *>(state.m_sa_State)->m_unk_30 != -1) {
        SA_ProcessScriptInstruction(
            static_cast<const Structs::GameObjectState *>(state.m_sa_State)->m_unk_30,
            static_cast<const Structs::GameObjectState *>(state.m_sa_State)->m_unk_2C);
    }
}

int CStateAutomatComponent::SA_CheckCondition(const StateAutomat::State &, int condition)
{
    switch (condition) {
    case 0x13: {
        if (m_gameObject->m_npcAnimationComponent == NULL) {
            return 1;
            return m_gameObject->m_npcAnimationComponent->IsCurrentAnimFinished();
        }
        return m_gameObject->m_npcAnimationComponent->IsCurrentAnimFinished();
    }
    case 0x14: {
        if (m_gameObject->m_npcAnimationComponent == NULL) {
            return 1;
        }
        return m_gameObject->m_npcAnimationComponent->TorsoAnimFinished();
    }
    case 0x16:
        return m_gameObject->m_npcAnimationComponent != NULL;
    case 0x87: {
        if (m_gameObject->m_healthComponent == NULL) {
            return 0;
        }
        if (m_gameObject->IsDead()) {
            return 0;
        }
        return static_cast<int>(m_gameObject->m_healthComponent->m_unk_14) + 1;
    }
    case 0x1F: {
        if (m_gameObject->m_awarenessComponent == NULL) {
            return 0;
        }
        return m_gameObject->m_awarenessComponent->m_unk_54;
    }
    case 0x93: {
        if (NULL == m_gameObject->m_awarenessComponent) {
            return 0;
        }
        return m_gameObject->m_awarenessComponent->m_unk_56
            && m_gameObject->m_awarenessComponent->m_unk_55;
    }
    case 0x24: {
        if (m_gameObject->m_awarenessComponent == NULL) {
            return 0;
        }
        return m_gameObject->m_awarenessComponent->m_unk_58;
    }
    case 0x25: {
        if (m_gameObject->m_awarenessComponent == NULL) {
            return 0;
        }
        return m_gameObject->m_awarenessComponent->m_unk_59;
    }
    case 0x20: {
        return m_gameObject->m_awarenessComponent->IsFacingTarget(
            m_gameObject->m_awarenessComponent->m_unk_78);
    }
    case 0x76: {
        return m_gameObject->m_awarenessComponent->m_unk_78 != NULL;
    }
    case 0x3C: {
        CGameObject *player = CLevel::GetLevel()->GetPlayer();
        glitch::core::vector3df direction(
            m_gameObject->m_unk_58.X - player->m_unk_58.X,
            m_gameObject->m_unk_58.Y - player->m_unk_58.Y,
            m_gameObject->m_unk_58.Z - player->m_unk_58.Z);
        direction.normalize();
        return direction.X * player->m_unk_A8.X
            + direction.Y * player->m_unk_A8.Y
            + direction.Z * player->m_unk_A8.Z >= 0.0f;
    }
    case 0x1E:
        return CLevel::s_iDebugInfoActiveEnemies > 4;
    case 0x73: {
        if (m_gameObject->m_healthComponent == NULL) {
            return 0;
        }
        return static_cast<int>(100.0f * m_gameObject->m_healthComponent->m_unk_14
            / m_gameObject->m_healthComponent->GetMaxHealth());
    }
    case -1:
        return 1;
    default:
        return 0;
    }
}


void CStateAutomatComponent::SA_ProcessScriptInstruction(int instruction, int value)
{
    switch (instruction) {
    case 1:
        m_gameObject->Enable(false);
        return;
    case 2:
        m_gameObject->Enable(true);
        return;
    case 4: {
        CAwarenessComponent *awareness = m_gameObject->m_awarenessComponent;
        if (awareness != NULL)
            awareness->Alert(true, false);
        return;
    }
    case 0xB6: {
        CAwarenessComponent *awareness = m_gameObject->m_awarenessComponent;
        if (awareness != NULL)
            awareness->Alert(true, true);
        return;
    }
    case 6: {
        CAwarenessComponent *awareness = m_gameObject->m_awarenessComponent;
        if (awareness != NULL)
            awareness->Alert(false, false);
        return;
    }
    case 9: {
        CAwarenessComponent *awareness = m_gameObject->m_awarenessComponent;
        if (awareness == NULL)
            return;

        CMotionComponent *motion = m_gameObject->m_motionComponent;
        if (motion != NULL)
            motion->LookAtYaw(awareness->m_unk_78, static_cast<float>(value));
        return;
    }
    case 7: {
        CAwarenessComponent *awareness = m_gameObject->m_awarenessComponent;
        if (awareness == NULL)
            return;

        CMotionComponent *motion = m_gameObject->m_motionComponent;
        if (motion != NULL)
            motion->LockTarget(awareness->m_unk_78);
        return;
    }
    case 8:
        m_gameObject->m_motionComponent->ReleaseTarget();
        return;
    case 0x20:
        m_gameObject->m_motionComponent->StopMotion(false);
        return;
    }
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
    Structs::GameObjectState *result;
    if (type == 1) {
        Structs::GameObjectState *state = new Structs::GameObjectState();
        state->Read(stream);
        result = state;
    } else {
        printf("assert %s failed(%d) %s\n", "false", 0x9f,
               kStateAutomatComponentSource);
        result = 0;
    }
    return result;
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
    GameObjectState *result = 0;
    if (state.m_unk_0 == 1) {
        GameObjectState *obj = new GameObjectState(
            stateAutomat,
            static_cast<const Structs::GameObjectState &>(state),
            IComponent::m_gameObject);
        result = obj;
    } else {
        printf("assert %s failed(%d) %s\n", "false", 0xab,
               kStateAutomatComponentSource);
    }
    return result;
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

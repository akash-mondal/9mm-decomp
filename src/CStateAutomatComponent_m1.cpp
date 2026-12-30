#include "game/CStateAutomatComponent.h"
#include "game/CGameObject.h"
#include "game/CMotionComponent.h"
#include "game/CAwarenessComponent.h"
#include "game/CHealthComponent.h"
#include "game/NPCAnimationComponent.h"
#include "game/CLevel.h"
#include "glitch/core/vector3d.h"

extern int *g_005146cc;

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
    case 6: {
        CAwarenessComponent *awareness = m_gameObject->m_awarenessComponent;
        if (awareness != NULL)
            awareness->Alert(false, false);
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
    case 9: {
        CAwarenessComponent *awareness = m_gameObject->m_awarenessComponent;
        if (awareness == NULL)
            return;

        CMotionComponent *motion = m_gameObject->m_motionComponent;
        if (motion != NULL)
            motion->LookAtYaw(awareness->m_unk_78, static_cast<float>(value));
        return;
    }
    case 0x20:
        m_gameObject->m_motionComponent->StopMotion(false);
        return;
    case 0xB6: {
        CAwarenessComponent *awareness = m_gameObject->m_awarenessComponent;
        if (awareness != NULL)
            awareness->Alert(true, true);
        return;
    }
    }
}

int CStateAutomatComponent::SA_CheckCondition(const StateAutomat::State &, int condition)
{
    switch (condition) {
    case 0x13: {
        if (m_gameObject->m_npcAnimationComponent == NULL)
            return 1;
        return m_gameObject->m_npcAnimationComponent->IsCurrentAnimFinished();
    }
    case 0x14: {
        if (m_gameObject->m_npcAnimationComponent == NULL)
            return 1;
        return m_gameObject->m_npcAnimationComponent->TorsoAnimFinished();
    }
    case 0x16:
        return m_gameObject->m_npcAnimationComponent != NULL;
    case 0x87: {
        if (m_gameObject->m_healthComponent == NULL)
            return 0;
        if (m_gameObject->IsDead())
            return 0;
        return static_cast<int>(m_gameObject->m_healthComponent->m_unk_14) + 1;
    }
    case 0x1F: {
        if (m_gameObject->m_awarenessComponent == NULL)
            return 0;
        return m_gameObject->m_awarenessComponent->m_unk_54;
    }
    case 0x93: {
        if (m_gameObject->m_awarenessComponent == NULL)
            return 0;
        return m_gameObject->m_awarenessComponent->m_unk_56
            && m_gameObject->m_awarenessComponent->m_unk_55;
    }
    case 0x24: {
        if (m_gameObject->m_awarenessComponent == NULL)
            return 0;
        return m_gameObject->m_awarenessComponent->m_unk_58;
    }
    case 0x25: {
        if (m_gameObject->m_awarenessComponent == NULL)
            return 0;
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
            + direction.Z * player->m_unk_A8.Z >= 0.5f;
    }
    case 0x1E:
        return *g_005146cc > 4;
    case 0x73: {
        if (m_gameObject->m_healthComponent == NULL)
            return 0;
        return static_cast<int>(100.0f * m_gameObject->m_healthComponent->m_unk_14
            / m_gameObject->m_healthComponent->GetMaxHealth());
    }
    case -1:
        return 1;
    default:
        return 0;
    }
}

void CStateAutomatComponent::Load(glitch::core::stringc &script)
{
    std::vector<glitch::core::stringc> tokens;
    int length = script.length();
    int start = 0;

    while (true) {
        start = script.find_first_not_of(" ,;", start);
        if (start == -1 || start >= length)
            break;

        int end = script.find_first_of(" ,;", start);
        if (end == -1) {
            tokens.push_back(script.substr(start, length - start));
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

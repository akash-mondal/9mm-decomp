#define AI_CONTROLLER_FILE "../../src/Gameplay/Core/Ai/AiController.h"
#include "game/CAwarenessComponent.h"
#include "game/CAIController.h"
#include "game/CComponentAwareness.h"
#include "game/CDebugDrawComponent.h"
#include "game/CGameObject.h"
#include "game/CHealthComponent.h"
#include "game/CLevel.h"
#include "game/CTarget.h"
#include "game/CZone.h"
#include "game/CZonesManager.h"
#include "game/PlayerComponent.h"
#include "glitch/core/vector3d.h"
#include <algorithm>
#include <math.h>
#include <stdio.h>
#include <vector>

// state of a possible target, CTarget::m_unk_4
enum ETargetFlags {
    TARGET_CHECK = 0x1,         // has to be looked at
    TARGET_VISIBLE = 0x2,       // nothing between the eyes and the target
    TARGET_IN_VIEW = 0x4,       // within the view cone
    TARGET_HEARD = 0x8,         // near enough to be noticed from all sides
    TARGET_IN_MELEE = 0x10,
    TARGET_POSITION_KNOWN = 0x20,
    TARGET_NEW = 0x40,          // was neither seen nor heard before
    TARGET_IN_RANGE = 0x80,
    TARGET_WELL_IN_RANGE = 0x100
};
static const unsigned int TARGET_FLAGS_TO_CLEAR = 0x1DE;
static const int PLAYER_COMPONENT = 0x21;
static const int DEBUG_DRAW_COMPONENT = 0x24;
static const int EVENT_ALERTED = 0xF;

int CAwarenessComponent::GetType() const
{
    return 0x15;
}

void CAwarenessComponent::Init()
{
    ReInit();
}

void CAwarenessComponent::OnEvent(int value, const void *data)
{
}

float CAwarenessComponent::GetMeleeRange()
{
    return m_componentAwareness->m_unk_1C;
}

void CAwarenessComponent::SetCurrentTarget(CGameObject *value)
{
    if (!value) {
        m_unk_55 = 0;
        m_unk_56 = 0;
        m_unk_57 = 0;
        m_unk_58 = 0;
        m_unk_59 = 0;
        m_unk_5A = 0;
    }
    PlayerComponent *playerComponent;
    CGameObject *gameObject = m_unk_78;
    if (gameObject && (value != gameObject || !m_unk_56)) {
        playerComponent = static_cast<PlayerComponent *>(gameObject->GetComponent(PLAYER_COMPONENT));
        if (playerComponent) playerComponent->SetTargetedBy(m_gameObject, 0);
    }
    m_unk_78 = value;
    if (value && m_unk_56) {
        playerComponent = static_cast<PlayerComponent *>(value->GetComponent(PLAYER_COMPONENT));
        if (playerComponent) playerComponent->SetTargetedBy(m_gameObject, 1);
    }
}

void CAwarenessComponent::ResetComponent()
{
    m_unk_7C = 0;
    m_unk_78 = 0;
    SetCurrentTarget(0);
    m_unk_5C = 0.0f;
    m_unk_50 = 1;
    m_unk_54 = 0;
}

void CAwarenessComponent::Alert(bool isAlert, bool alertOthers)
{
    m_unk_54 = isAlert;
    if (isAlert) {
        m_unk_5C = cosf(0.5f * m_componentAwareness->m_unk_10 * glitch::core::DEGTORAD);
        m_unk_60 = m_componentAwareness->m_unk_C;
        if (alertOthers)
            CAIController::GetInstance()->AlertEnemies(m_gameObject);
        m_componentListenerArray.Notify(EVENT_ALERTED, NULL);
    } else {
        m_unk_5C = cosf(0.5f * m_componentAwareness->m_unk_8 * glitch::core::DEGTORAD);
        m_unk_60 = m_componentAwareness->m_unk_4;
    }

    CDebugDrawComponent *debugDraw = static_cast<CDebugDrawComponent *>(m_gameObject->GetComponent(DEBUG_DRAW_COMPONENT));
    if (debugDraw) {
        debugDraw->SetVisiblityCircle(m_unk_60, isAlert ? m_componentAwareness->m_unk_10 : m_componentAwareness->m_unk_8);
        debugDraw->SetMeleeCircle(m_componentAwareness->m_unk_1C, 360.0f);
    }
}

void CAwarenessComponent::ReInit()
{
    Alert(0, 0);
}

CAwarenessComponent::~CAwarenessComponent()
{
    if (m_componentAwareness && m_componentAwareness != m_unk_8)
        delete m_componentAwareness;
}

void CAwarenessComponent::Load(CMemoryStream *stream)
{
    if (stream) {
        m_componentAwareness = new CComponentAwareness();
        m_componentAwareness->Load(stream);
    } else {
        m_componentAwareness = static_cast<CComponentAwareness *>(m_unk_8);
    }
    if (!m_componentAwareness)
        printf("assert %s failed(%d) %s\n", "m_pLocalTemplate", 70,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Components/AwarenessComponent.cpp");
}

static inline bool IsInActiveZone(const CGameObject *object)
{
    if (object->m_unk_CC)
        return object->m_unk_CC->IsCollisionActive();
    return true;
}

bool CAwarenessComponent::IsFacingTarget(CGameObject *target)
{
    if (!(target && !target->IsDead()))
        return false;
    if (!IsInActiveZone(m_gameObject))
        return false;
    glitch::core::vector3df direction(target->m_unk_58.X - m_gameObject->m_unk_58.X,
                                      target->m_unk_58.Y - m_gameObject->m_unk_58.Y, 0.0f);
    direction.normalize();
    return m_gameObject->m_unk_A8.dotProduct(direction) > 0.99f;
}

void CAwarenessComponent::DetectTarget(CTarget &target)
{
    const unsigned int oldFlags = target.m_unk_4;
    if (!(oldFlags & TARGET_CHECK))
        return;

    target.m_unk_4 &= ~TARGET_FLAGS_TO_CLEAR;
    CGameObject *object = target.m_gameObject;
    if (object->IsDead()) {
        target.m_unk_4 = 0;
        target.m_unk_8 = 0;
        return;
    }
    if (!IsInActiveZone(m_gameObject))
        return;

    const bool wasNoticed = (oldFlags & (TARGET_HEARD | TARGET_VISIBLE)) != 0;
    glitch::core::vector3df direction = object->m_unk_58 - m_gameObject->m_unk_58;
    target.m_unk_C = direction.getLengthSQ();
    direction.Z = 0.0f;
    const float distanceSQ = direction.getLengthSQ();

    if (distanceSQ <= m_componentAwareness->m_unk_14 * m_componentAwareness->m_unk_14) {
        target.SetFlag(TARGET_HEARD);
        if (!wasNoticed)
            target.SetFlag(TARGET_NEW);
        m_unk_57 = true;
        m_unk_68 = object->m_unk_58;
        m_zone = object->m_unk_CC;
        CAIController::GetInstance()->RegisterLastPositionOfTarget(m_unk_68, m_gameObject, m_zone);
    }

    if (distanceSQ > m_unk_60 * m_unk_60)
        return;

    glitch::core::vector3df viewDirection = direction;
    viewDirection.normalize();
    if (m_gameObject->m_unk_A8.dotProduct(viewDirection) < m_unk_5C)
        return;

    const glitch::core::vector3df eyes = m_gameObject->m_unk_58
        + glitch::core::vector3df(0.0f, 0.0f, m_gameObject->GetHeight() * m_componentAwareness->m_unk_20 / 100.0f);
    const glitch::core::vector3df center = object->m_unk_58 + glitch::core::vector3df(0.0f, 0.0f, object->GetHeight() * 0.75f);
    if (CLevel::GetLevel()->VisibilityCheck(eyes, m_gameObject->m_unk_CC, center, target.m_gameObject->m_unk_CC, true, false))
        target.SetFlag(TARGET_VISIBLE);

    target.SetFlag(TARGET_IN_VIEW);
    if (distanceSQ < m_componentAwareness->m_unk_18 * m_componentAwareness->m_unk_18)
        target.SetFlag(TARGET_IN_RANGE);
    if (distanceSQ < (0.8f * m_componentAwareness->m_unk_18) * (0.8f * m_componentAwareness->m_unk_18))
        target.SetFlag(TARGET_WELL_IN_RANGE);
    if (!wasNoticed)
        target.SetFlag(TARGET_NEW);
    if (distanceSQ < m_componentAwareness->m_unk_1C * m_componentAwareness->m_unk_1C)
        target.SetFlag(TARGET_IN_MELEE);

    target.SetFlag(TARGET_POSITION_KNOWN);
    target.SetPosition(object->m_unk_58, object->m_unk_CC);
    CAIController::GetInstance()->RegisterLastPositionOfTarget(m_unk_68, m_gameObject, m_zone);
}

template<typename T, typename U> inline bool hIsDifferentRef(const T &a, const U &b) { return a != b; }

template<typename T> inline bool kIsSet(T a) { return a ? true : false; }

void CAwarenessComponent::DetectTarget()
{
    typedef std::vector<CZone *>::const_iterator ZoneIterator;
    typedef std::vector<CGameObject *>::const_iterator ObjectIterator;

    if (m_gameObject->m_healthComponent->m_unk_14 <= 0.0f)
        return;

    std::vector<CTarget> targets;
    CGameObject *player = CLevel::GetLevel()->GetPlayer();

    if (kIsSet(m_unk_7C)) {
        CTarget target;
        target.m_gameObject = m_unk_7C;
        target.m_unk_4 = TARGET_CHECK;
        target.m_unk_8 = 0;
        targets.push_back(target);
    } else {
        if (m_gameObject->IsEnemy(player)) {
            CTarget target;
            target.m_gameObject = player;
            target.m_unk_4 = TARGET_CHECK;
            target.m_unk_8 = 0;
            targets.push_back(target);
        }

        CZonesManager *zonesManager = CZonesManager::GetInstance();
        for (std::vector<CZone *>::iterator zoneIt = zonesManager->m_unk_24.begin(); ZoneIterator(zoneIt) != ZoneIterator(zonesManager->m_unk_24.end()); ++zoneIt) {
            CZone *zone = *zoneIt;
            if (zone->m_unk_8C > 0) {
                for (std::vector<CGameObject *>::iterator it = zone->m_unk_54.begin(); ObjectIterator(zone->m_unk_54.end()) != ObjectIterator(it); ++it) {
                    CGameObject *object = *it;
                    if (m_gameObject != object && object->GetTeam() != -1 && object->IsTargetable() && object->IsVisible()
                        && !object->IsDead() && m_gameObject->IsEnemy(object)) {
                        CTarget target;
                        target.m_gameObject = object;
                        target.m_unk_4 = TARGET_CHECK;
                        target.m_unk_8 = 0;
                        targets.push_back(target);
                    }
                }
            }
        }
    }

    const int count = targets.size();
    m_unk_50 = count * 5 + 5;
    if (hIsDifferentRef(count, 0)) {
        for (std::vector<CTarget>::iterator it = targets.begin(); hIsDifferentRef(targets.end(), it); ++it)
            DetectTarget(*it);
        std::sort(targets.begin(), targets.end());

        m_unk_55 = hIsDifferentRef((targets[0].m_unk_4 & TARGET_VISIBLE), 0);
        m_unk_56 = hIsDifferentRef((targets[0].m_unk_4 & TARGET_IN_VIEW), 0);
        m_unk_58 = hIsDifferentRef((targets[0].m_unk_4 & TARGET_IN_RANGE), 0);
        m_unk_59 = hIsDifferentRef((targets[0].m_unk_4 & TARGET_WELL_IN_RANGE), 0);
        m_unk_5A = hIsDifferentRef((targets[0].m_unk_4 & TARGET_IN_MELEE), 0);
        m_unk_68 = targets[0].m_unk_10;
        m_zone = targets[0].m_zone;
        m_unk_64 = targets[0].m_unk_C;
        SetCurrentTarget(targets[0].m_gameObject);
    } else {
        SetCurrentTarget(NULL);
    }
}

void CAwarenessComponent::Update(int value)
{
    int number = m_unk_50 - 1;
    m_unk_50 = number;
    if (!number) {
        DetectTarget();
    }
}

CAwarenessComponent::CAwarenessComponent(CGameObject *gameObject)
    : IComponent(gameObject)
{
    CAwarenessComponent::ResetComponent();
}

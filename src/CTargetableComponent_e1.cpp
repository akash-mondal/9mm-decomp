#include "game/CTargetableComponent.h"
#include "game/CCollisionBody.h"
#include "game/CComponentTargetable.h"
#include "game/CFpsParticleSizeAffector.h"
#include "game/CGameObject.h"
#include "game/CLevel.h"
#include "game/EvGeneric.h"
#include "game/GlobalEventManager.h"
#include "glitch/scene/ISceneNode.h"

const glitch::scene::ISceneNode *GetColladaNodeFromVisualScene(
    const char *, const glitch::scene::ISceneNode *);

template <size_t N>
static inline bool EventNameEquals(const char *name, const char (&expected)[N])
{
    for (size_t index = 0; index < N; ++index) {
        if (name[index] != expected[index])
            return false;
    }
    return true;
}

void CTargetableComponent::Update(int delta)
{
    for (std::vector<CCollisionBody *>::iterator it = m_unk_18.begin();
         it != m_unk_18.end(); ++it) {
        CCollisionBody *body = *it;
        body->Update(m_gameObject);
    }

    m_unk_34 -= delta;
}

void CTargetableComponent::OnEvent(int event, const void *data)
{
    if (event == 10) {
        EvGeneric raisedEvent;
        raisedEvent.m_unk_4 = 0x20;
        if (!GlobalEventManager::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b,
                   "../../src/Gameplay/Core/EventsManager/EventManager.h");
        }
        GlobalEventManager::Singleton->raiseSync(raisedEvent);
        return;
    }

    if (event != 0xE)
        return;

    const char *const *values = reinterpret_cast<const char *const *>(data);
    if (!EventNameEquals(values[0], "targetable"))
        return;

    if (EventNameEquals(values[1], "enable"))
        m_unk_24 = true;
    else if (EventNameEquals(values[1], "disable"))
        m_unk_24 = false;
}

CTargetableComponent::CTargetableComponent(CGameObject *gameObject)
    : IComponent(gameObject)
    , IEventRecv()
    , m_componentTargetable(0)
    , m_unk_24(false)
    , m_unk_26(false)
    , m_unk_27(false)
    , m_unk_28(-1)
    , m_sceneNode(0)
    , m_unk_30(-1)
    , m_unk_34(-1)
    , m_unk_44(0)
    , m_unk_48(0)
    , m_unk_4C(false)
    , m_unk_4D(false)
    , m_unk_50(0)
{
    m_unk_38.reserve(0x32);
}

CTargetableComponent::~CTargetableComponent()
{
    if (m_unk_48) {
        m_unk_48->drop();
        m_unk_48 = 0;
    }
    if (m_unk_44) {
        m_unk_44->drop();
        m_unk_44 = 0;
    }

    for (std::vector<CCollisionBody *>::iterator it = m_unk_18.begin();
         it != m_unk_18.end(); ++it) {
        CCollisionBody *body = *it;
        if (body)
            delete body;
    }
    m_unk_18.clear();

    if (m_componentTargetable && m_componentTargetable != m_unk_8)
        delete m_componentTargetable;
}

void CTargetableComponent::ReInit()
{
    m_unk_24 = m_componentTargetable->m_unk_4;
    Enable(true);
    CommonInit();
}

void CTargetableComponent::CommonInit()
{
    if (!m_componentTargetable->m_unk_20.empty()) {
        m_unk_27 = true;
        m_unk_30 = CLevel::GetLevel()->GetPoolIndexForEffect(
            m_componentTargetable->m_unk_20.c_str());
    }

    if (!m_componentTargetable->m_unk_18.empty()) {
        m_unk_26 = true;
        m_unk_28 = CLevel::GetLevel()->GetPoolIndexForEffect(
            m_componentTargetable->m_unk_18.c_str());
        if (m_gameObject->GetSceneNode()) {
            m_sceneNode = GetColladaNodeFromVisualScene(
                m_componentTargetable->m_unk_1C.c_str(),
                m_gameObject->GetSceneNode());
        } else {
            m_sceneNode = 0;
        }
    }

    m_unk_25 = m_componentTargetable->m_unk_5;
    m_unk_34 = -1;
    m_unk_4C = false;
}

bool CTargetableComponent::IsNonHumanEnemy() const
{
    return m_componentTargetable->m_unk_7;
}

unsigned char CTargetableComponent::IsTargetableForPlayer() const
{
    if (m_componentTargetable)
        return m_componentTargetable->m_unk_5;
    return 1;
}

bool CTargetableComponent::IsFriendly() const
{
    return m_componentTargetable->m_unk_6;
}

void CTargetableComponent::ReinitCollisionBodies(int, float)
{
}

int CTargetableComponent::GetType() const
{
    return 0x12;
}

void CTargetableComponent::ResetComponent()
{
}

#include "glitch/ps/PSConstants.h"
#include "game/CComponentEnemyGroup.h"
#include "game/CGroupComponent.h"
#include "game/CAIController.h"
#include "game/CAIGroup.h"
#include "game/CMemoryStream.h"



DEFINED_IN_HEADER(CComponentEnemyGroup::~CComponentEnemyGroup() {})

void CGroupComponent::ReInit()
{
    int oldGroupId = m_unk_14;
    if (oldGroupId >= 0) {
        if (!CAIController::Singleton)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 39, "../../src/Gameplay/Core/AI/AIController.h");
        m_caiGroup = CAIController::Singleton->GetGroupById(oldGroupId);
        if (m_caiGroup)
            m_caiGroup->RemoveMember(m_gameObject);
    }

    int groupId = m_componentEnemyGroup->m_unk_4;
    m_unk_14 = groupId;
    if (groupId >= 0) {
        if (!CAIController::Singleton)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 39, "../../src/Gameplay/Core/AI/AIController.h");
        m_caiGroup = CAIController::Singleton->GetGroupById(groupId);
        if (!m_caiGroup) {
            int createGroupId = m_unk_14;
            if (!CAIController::Singleton)
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 39, "../../src/Gameplay/Core/AI/AIController.h");
            m_caiGroup = CAIController::Singleton->CreateGroup(createGroupId);
        }
        m_caiGroup->AddMember(m_gameObject);
    } else {
        m_caiGroup = 0;
    }
}

void CGroupComponent::Load(CMemoryStream *stream)
{
    if (stream) {
        m_componentEnemyGroup = new CComponentEnemyGroup;
        m_componentEnemyGroup->m_unk_4 = stream->ReadInt();
    } else {
        m_componentEnemyGroup = static_cast<CComponentEnemyGroup *>(m_unk_8);
    }
}

CGroupComponent::~CGroupComponent()
{
    if (m_componentEnemyGroup && m_componentEnemyGroup != m_unk_8)
        delete m_componentEnemyGroup;
}

void CGroupComponent::Update(int)
{
}

void CGroupComponent::ResetComponent()
{
}

void CGroupComponent::Init()
{
    ReInit();
}

int CGroupComponent::GetType() const
{
    return 0x1b;
}

// place unknown
CGroupComponent::CGroupComponent(CGameObject *gameObject)
    : IComponent(gameObject), m_unk_14(-1), m_caiGroup(0)
{
}

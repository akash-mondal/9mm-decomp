#include "glitch/ps/PSConstants.h"
#include "game/CHighwayComponent.h"
#include "game/CComponentHighway.h"
#include "glitch/scene/ISceneNode.h"

CHighwayComponent::CHighwayComponent(CGameObject *gameObject)
    : IComponent(gameObject), m_componentHighway(NULL)
{
    m_unk_2C = 0;
    m_unk_30 = 0;
    m_unk_34 = 0.0f;
    m_unk_38 = 100.0f;
    m_unk_3C = 3.4028235e38f;
    m_unk_40 = -1;
    m_unk_44 = -1.0f;
}

void CHighwayComponent::ResetComponent()
{
    m_unk_2C = 0;
    m_unk_30 = 0;
    m_unk_34 = 0.0f;
    m_unk_38 = m_componentHighway->m_unk_14;
    m_unk_3C = 3.4028235e38f;
    m_unk_40 = -1;
    m_unk_44 = -1.0f;
}

int CHighwayComponent::GetType() const
{
    return 10;
}

void CHighwayComponent::WaitForSign(int signSeconds)
{
    m_unk_44 = static_cast<float>(signSeconds) * m_unk_38 * 0.02777778f;
}

void CHighwayComponent::Init()
{
}

void CHighwayComponent::ReInit()
{
}

void CHighwayComponent::OnEvent(int, const void *)
{
}

CHighwayComponent::~CHighwayComponent()
{
    if (m_componentHighway != NULL && m_componentHighway != m_unk_8) {
        delete m_componentHighway;
    }

    for (int i = 0; i < m_unk_14.size(); ++i) {
        for (int j = 0; j < m_unk_14[i].m_unk_4.size(); ++j) {
            m_unk_14[i].m_unk_4[j]->remove();
            m_unk_14[i].m_unk_4[j]->drop();
        }
    }
}

#include "game/CLightComponent.h"
#include "game/CComponentLight.h"
#include "game/CCustomLightSceneNode.h"
#include "game/CGameObject.h"
#include "game/CLevel.h"

CLightComponent::CLightComponent(CGameObject *gameObject)
    : IComponent(gameObject),
      m_customLightSceneNode(NULL),
      m_color(0.0f),
      m_unk_1C(0.0f),
      m_unk_20(0.0f)
{
    CLevel::GetLevel()->addLight(this);
}

CLightComponent::~CLightComponent()
{
    if (m_componentLight != NULL && m_componentLight != m_unk_8)
        delete m_componentLight;

    CLevel::GetLevel()->removeLight(this);

    if (m_gameObject->GetSceneNode() == m_customLightSceneNode)
        m_gameObject->SetNode(NULL);

    if (m_customLightSceneNode != NULL) {
        m_customLightSceneNode->remove();
        m_customLightSceneNode->drop();
        m_customLightSceneNode = NULL;
    }
}

int CLightComponent::GetType() const
{
    return 15;
}

void CLightComponent::ResetComponent()
{
}

void CLightComponent::ReInit()
{
}

void CLightComponent::Update(int)
{
}

glitch::core::vector3df *CLightComponent::GetPos()
{
    return &m_gameObject->m_unk_58;
}

float *CLightComponent::GetColor()
{
    return &m_color;
}

float CLightComponent::GetNear()
{
    return m_componentLight->m_unk_10;
}

float CLightComponent::GetFar()
{
    return m_componentLight->m_unk_14;
}

void CLightComponent::OnEvent(int event, const void *eventData)
{
    if (event != 0x15)
        return;

    if (*static_cast<const char *>(eventData))
        CLevel::GetLevel()->addLight(this);
    else
        CLevel::GetLevel()->removeLight(this);
}

void CLightComponent::Init()
{
    m_gameObject->m_componentListenerArray.AddComponent(this);
}

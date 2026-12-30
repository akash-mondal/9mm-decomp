#include "glitch/ps/PSConstants.h"
#include "game/CComponentLight.h"
#include "game/CMemoryStream.h"
#include "game/CLightComponent.h"
#include "game/CCustomLightSceneNode.h"
#include "game/CGameObject.h"
#include "glitch/video/SColorf.h"
#include "game/CLevel.h"

DEFINED_IN_HEADER(CComponentLight::~CComponentLight() {})

void CComponentLight::Load(CMemoryStream *stream)
{
    m_unk_4 = stream->ReadInt();
    m_unk_8 = static_cast<unsigned char>(stream->ReadChar());
    m_unk_9 = static_cast<unsigned char>(stream->ReadChar());
    m_unk_A = static_cast<unsigned char>(stream->ReadChar());
    m_unk_B = static_cast<unsigned char>(stream->ReadChar());
    m_unk_C = stream->ReadChar() != 0;
    m_unk_10 = stream->ReadFloat();
    m_unk_14 = stream->ReadFloat();
}

void CLightComponent::Load(CMemoryStream *stream)
{
    if (stream) {
        m_componentLight = new CComponentLight;
        m_componentLight->Load(stream);
    } else {
        m_componentLight = static_cast<CComponentLight *>(m_unk_8);
    }
    if (m_customLightSceneNode)
        printf("assert %s failed(%d) %s\n", "!m_pLightNode", 68,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Components/Light/LightComponent.cpp");

    const float channelScale = 1.0f / 255.0f;
    glitch::video::SColorf color;
    color.m_unk_0 = m_componentLight->m_unk_8 * channelScale;
    color.m_unk_4 = m_componentLight->m_unk_9 * channelScale;
    color.m_unk_8 = m_componentLight->m_unk_A * channelScale;
    color.m_unk_C = m_componentLight->m_unk_B * channelScale;
    m_customLightSceneNode = new CCustomLightSceneNode(-1, color);
    m_customLightSceneNode->setRenderingLayer(20000);
    m_customLightSceneNode->setAutomaticCulling(static_cast<glitch::scene::E_CULLING_TYPE>(0));
    if (m_gameObject->GetSceneNode())
        m_gameObject->GetSceneNode()->addChild(m_customLightSceneNode);
    else
        m_gameObject->SetNode(m_customLightSceneNode);
    m_color = m_componentLight->m_unk_8 * channelScale;
    m_unk_1C = m_componentLight->m_unk_9 * channelScale;
    m_unk_20 = m_componentLight->m_unk_A * channelScale;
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

CLightComponent::CLightComponent(CGameObject *gameObject)
    : IComponent(gameObject),
      m_customLightSceneNode(NULL),
      m_color(0.0f),
      m_unk_1C(0.0f),
      m_unk_20(0.0f)
{
    CLevel::GetLevel()->addLight(this);
}

void CLightComponent::Init()
{
    m_gameObject->m_componentListenerArray.AddComponent(this);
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

float CLightComponent::GetFar()
{
    return m_componentLight->m_unk_14;
}

float CLightComponent::GetNear()
{
    return m_componentLight->m_unk_10;
}

float *CLightComponent::GetColor()
{
    return &m_color;
}

glitch::core::vector3df *CLightComponent::GetPos()
{
    return &m_gameObject->m_unk_58;
}

void CLightComponent::Update(int)
{
}

void CLightComponent::ReInit()
{
}

void CLightComponent::ResetComponent()
{
}

int CLightComponent::GetType() const
{
    return 15;
}

#include "game/CLightComponent.h"
#include "game/CComponentLight.h"
#include "game/CCustomLightSceneNode.h"
#include "game/CGameObject.h"
#include "glitch/video/SColorf.h"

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

#include "game/CEffectComponent.h"
#include "game/CFpsParticleSystemSceneNode.h"
#include "game/CGameObject.h"
#include "game/CMemoryStream.h"
#include "game/CZone.h"
#include "game/CZoneSceneNode.h"
#include "game/C9mmSceneManager.h"
#include "game/CGlobalRootSceneNode.h"
#include "glitch/core/vector3d.h"
#include "glitch/scene/ISceneNode.h"

extern C9mmSceneManager *g_sceneManager;

void CEffectComponent::Deserialize(CMemoryStream &stream)
{
    glitch::core::stringc name;
    stream.ReadString(name);
    if (m_unk_20.compare(name) != 0) {
        printf("assert %s failed(%d) %s\n", "m_effectName == name", 0xfe,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Components/EffectComponent.cpp");
    }

    for (unsigned int i = 0; i < m_unk_14.size(); ++i) {
        m_unk_14[i]->remove();
        m_unk_14[i]->drop();
    }
    m_unk_14.clear();

    const int effectCount = stream.ReadInt();
    for (int i = 0; i != effectCount; ++i) {
        const glitch::core::vector3df position(0.0f, 0.0f, 0.0f);
        const glitch::core::vector3df rotation(0.0f, 0.0f, 0.0f);
        const glitch::core::vector3df scale(1.0f, 1.0f, 1.0f);

        CFpsParticleSystemSceneNode *node =
            new CFpsParticleSystemSceneNode(true, -1, position, rotation, scale);

        if (m_gameObject->GetSceneNode() == 0) {
            glitch::scene::ISceneNode *emptyNode = g_sceneManager->addSceneNode("empty", 0);
            g_sceneManager->m_globalRootSceneNode->addChild(emptyNode);
            m_gameObject->SetNode(emptyNode);
            glitch::intrusive_ptr_add_ref(m_gameObject->GetSceneNode());
            if (m_gameObject->m_unk_CC != 0) {
                m_gameObject->m_unk_CC->m_zoneSceneNode->addChild(m_gameObject->GetSceneNode());
            }
        }

        m_gameObject->GetSceneNode()->addChild(node);
        node->Init();
        node->Deserialize(stream);
        node->setVisible(true);
        m_unk_14.push_back(node);
    }
}

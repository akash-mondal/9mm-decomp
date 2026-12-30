#include "glitch/scene/CSceneManager.h"
#include "functions.h"
#include "globals.h"
#include "glitch/scene/ISceneNode.h"
#include "glitch/scene/ISceneNodeFactory.h"
#include "glitch/io/CAttributes.h"
#include "glitch/video/IVideoDriver.h"

bool glitch::scene::CSceneManager::createMeshWriter(glitch::scene::EMESH_WRITER_TYPE eMESH_WRITER_TYPE)
{
    return 0;
}

glitch::scene::ISceneNode *glitch::scene::CSceneManager::getSceneNodeFromUID(const char *text, glitch::scene::ISceneNode *sceneNode)
{
    if (!sceneNode) {
        sceneNode = m_name;
    }
    return sceneNode->getSceneNodeFromUID(text);
}

void glitch::scene::CSceneManager::registerSceneNodeFactory(glitch::scene::ISceneNodeFactory *sceneNodeFactory)
{
    if (sceneNodeFactory) {
        sceneNodeFactory->m_unk_4 = sceneNodeFactory->m_unk_4 + 1;
        m_unk_CC.push_back(sceneNodeFactory);
    }
}

glitch::scene::ISceneNode *glitch::scene::CSceneManager::getNextRenderedNode(void **data, int *values) const
{
    if (data) {
        *data = m_unk_A8.m_meshLoader;
    }
    if (values) {
        *values = m_unk_B0;
    }
    return m_unk_A8.m_sceneNode;
}

void glitch::scene::CSceneManager::drawInit(glitch::video::IVideoDriver *videoDriver)
{
    m_unk_14 = videoDriver;
    m_attributes.glitch::io::CAttributes::setAttribute("drawn", 0);
    videoDriver->setOption(0x80, m_attributes.glitch::io::CAttributes::getBool("Allow_ZWrite_On_Transparent"));
}

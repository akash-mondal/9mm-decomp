#include "glitch/scene/CLightSceneNode.h"
#include "glitch/video/IVideoDriver.h"
#include "functions.h"
#include "globals.h"
#include "glitch/scene/ISceneNode.h"
#include "glitch/core/aabbox3d.h"

void glitch::scene::CLightSceneNode::render(void *data)
{
    glitch::video::IVideoDriver *videoDriver = m_sceneManager->m_unk_14;
    if (videoDriver) {
        videoDriver->addDynamicLight(m_unk_11C);
    }
}

glitch::scene::E_SCENE_NODE_TYPE glitch::scene::CLightSceneNode::getType() const
{
    return static_cast<glitch::scene::E_SCENE_NODE_TYPE>(0x7468676c);
}

const glitch::core::aabbox3df &glitch::scene::CLightSceneNode::getBoundingBox() const
{
    if (m_unk_120 != static_cast<unsigned int>(reinterpret_cast<unsigned short *>(m_unk_11C.get())[0x2c])) {
        doLightRecalc();
    }
    return *reinterpret_cast<const glitch::core::aabbox3d<float> *>(&m_unk_124);
}

glitch::scene::ISceneNode *glitch::scene::CLightSceneNode::clone()
{
    glitch::scene::CLightSceneNode *lightSceneNode = new glitch::scene::CLightSceneNode(*this);
    return lightSceneNode;
}

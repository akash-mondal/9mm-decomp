#include "glitch/scene/CLightSceneNode.h"
#include "glitch/video/IVideoDriver.h"
#include "functions.h"
#include "globals.h"

void glitch::scene::CLightSceneNode::render(void *data)
{
    glitch::video::IVideoDriver *videoDriver = m_sceneManager->m_unk_14;
    if (videoDriver) {
        videoDriver->addDynamicLight(m_unk_11C);
    }
}

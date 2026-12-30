#include "glitch/scene/CCameraSceneNode.h"
#include "glitch/scene/CSceneManager.h"
#include "glitch/scene/ISceneNode.h"
#include "functions.h"
#include "globals.h"
#include "glitch/video/IVideoDriver.h"

void glitch::scene::CCameraSceneNode::remove()
{
    glitch::scene::CSceneManager *sceneManager = m_sceneManager;
    if (sceneManager != 0 && sceneManager->m_cameraSceneNode == this) {
        sceneManager->setActiveCamera(0);
    }
    glitch::scene::ISceneNode::remove();
}

void glitch::scene::CCameraSceneNode::render(void *data)
{
    glitch::video::IVideoDriver *videoDriver = m_sceneManager->m_unk_14;
    if (videoDriver) {
        videoDriver->setTransform(static_cast<glitch::video::E_TRANSFORMATION_STATE>(2), *reinterpret_cast<const glitch::core::matrix4 *>(&m_viewFrustum.m_unk_10C));
        videoDriver->setTransform(static_cast<glitch::video::E_TRANSFORMATION_STATE>(0), *reinterpret_cast<const glitch::core::matrix4 *>(&m_viewFrustum.m_unk_84));
    }
}

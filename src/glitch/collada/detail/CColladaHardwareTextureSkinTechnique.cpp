#include "glitch/collada/detail/CColladaHardwareTextureSkinTechnique.h"
#include "functions.h"
#include "globals.h"
#include "glitch/scene/ISceneNode.h"
#include "glitch/collada/SSkinBuffer.h"
#include "glitch/scene/CMeshBuffer.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/video/IBuffer.h"
#include "glitch/video/STechnique.h"

bool glitch::collada::detail::CColladaHardwareTextureSkinTechnique::needOutputBuffer() const
{
    return 0;
}

void glitch::collada::detail::CColladaHardwareTextureSkinTechnique::attach(glitch::scene::ISceneNode *sceneNode)
{
    m_sceneNode = sceneNode;
}

int glitch::collada::detail::CColladaHardwareTextureSkinTechnique::onPrepareBufferForRendering(glitch::collada::E_PREPARE_BUFFER_STEP e_PREPARE_BUFFER_STEP, glitch::video::IVideoDriver *videoDriver, glitch::collada::SSkinBuffer &skinBuffer, glitch::scene::CMeshBuffer *meshBuffer)
{
    if (e_PREPARE_BUFFER_STEP == 1) {
        skin(skinBuffer, meshBuffer);
    }
    return 0x10;
}

bool glitch::collada::detail::CColladaHardwareTextureSkinTechnique::init(glitch::collada::SSkinBuffer &skinBuffer, glitch::scene::CMeshBuffer *meshBuffer, glitch::video::IVideoDriver *videoDriver, bool enabled)
{
    m_videoDriver = videoDriver;
    initProxyBuffer(meshBuffer, skinBuffer, *m_skin, videoDriver);
    m_skin->m_buffer->setUsage(static_cast<glitch::video::E_BUFFER_USAGE>(0));
    return 0;
}

bool glitch::collada::detail::CColladaHardwareTextureSkinTechnique::checkAvailability(const glitch::video::STechnique &technique) const
{
    glitch::video::IBuffer *buffer;
    unsigned int number = checkAvailabilityStatic(technique);
    if (static_cast<char>(number) && (buffer = m_skin->m_buffer.get()) != 0) {
        buffer->setUsage(static_cast<glitch::video::E_BUFFER_USAGE>(0));
    }
    return number & 0xff;
}

#include "glitch/collada/detail/CColladaHardwareQuatSkinTechnique.h"
#include "glitch/scene/ISceneNode.h"
#include "functions.h"
#include "globals.h"
#include "glitch/collada/SSkinBuffer.h"
#include "glitch/scene/CMeshBuffer.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/video/IBuffer.h"
#include "glitch/video/STechnique.h"

void glitch::collada::detail::CColladaHardwareQuatSkinTechnique::attach(glitch::scene::ISceneNode *sceneNode)
{
    m_sceneNode = sceneNode;
}

bool glitch::collada::detail::CColladaHardwareQuatSkinTechnique::needOutputBuffer() const
{
    return 0;
}

int glitch::collada::detail::CColladaHardwareQuatSkinTechnique::onPrepareBufferForRendering(glitch::collada::E_PREPARE_BUFFER_STEP e_PREPARE_BUFFER_STEP, glitch::video::IVideoDriver *videoDriver, glitch::collada::SSkinBuffer &skinBuffer, glitch::scene::CMeshBuffer *meshBuffer)
{
    if (e_PREPARE_BUFFER_STEP == 1) {
        skin(skinBuffer, meshBuffer);
    }
    return 0x10;
}

bool glitch::collada::detail::CColladaHardwareQuatSkinTechnique::init(glitch::collada::SSkinBuffer &skinBuffer, glitch::scene::CMeshBuffer *meshBuffer, glitch::video::IVideoDriver *videoDriver, bool enabled)
{
    initProxyBuffer(meshBuffer, skinBuffer, *m_skin, videoDriver);
    m_skin->m_buffer->setUsage(static_cast<glitch::video::E_BUFFER_USAGE>(0));
    return 0;
}

bool glitch::collada::detail::CColladaHardwareQuatSkinTechnique::checkAvailability(const glitch::video::STechnique &technique) const
{
    glitch::video::IBuffer *buffer;
    unsigned int number = checkAvailabilityStatic(technique);
    if (static_cast<char>(number) && (buffer = m_skin->m_buffer.get()) != 0) {
        buffer->setUsage(static_cast<glitch::video::E_BUFFER_USAGE>(0));
    }
    return number & 0xff;
}

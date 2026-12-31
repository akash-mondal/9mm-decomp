#include "glitch/collada/IMesh.h"
#include "glitch/video/IVideoDriver.h"
#include "functions.h"
#include "globals.h"

int glitch::collada::IMesh::onPrepareBufferForRendering(glitch::collada::E_PREPARE_BUFFER_STEP e_PREPARE_BUFFER_STEP, glitch::video::IVideoDriver *videoDriver, unsigned int value)
{
    return 0x10;
}

void glitch::collada::IMesh::init(glitch::video::IVideoDriver *videoDriver, bool enabled)
{
}

void glitch::collada::IMesh::releaseProcessBuffer(glitch::video::IVideoDriver *videoDriver, unsigned int value)
{
}

void glitch::collada::IMesh::onAnimate(unsigned int value)
{
}

void glitch::collada::IMesh::setTransform(glitch::video::IVideoDriver *driver, const glitch::core::matrix4 &matrix)
{
    driver->setTransform(static_cast<glitch::video::E_TRANSFORMATION_STATE>(1), matrix);
}

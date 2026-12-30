#include "glitch/video/CNullDriver.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/SColor.h"
#include "functions.h"
#include "globals.h"
#include "glitch/video/CDriverBinding.h"
#include "glitch/video/CPrimitiveStream.h"
#include "glitch/video/CVertexStreams.h"

void glitch::video::CNullDriver::onMaterialDestroyed(glitch::video::CMaterial *material)
{
}

void glitch::video::CNullDriver::draw2DRectangle(const glitch::core::recti &recti2, const glitch::core::recti &recti3, const glitch::video::SColor *color, const glitch::core::recti *recti4)
{
}

bool glitch::video::CNullDriver::drawImpl(const boost::intrusive_ptr<const glitch::video::CVertexStreams> &intrusive_ptr2, const glitch::video::CPrimitiveStream &primitiveStream, glitch::video::CDriverBinding **driverBinding)
{
    return 0;
}

void glitch::video::CNullDriver::restoreShadowState()
{
}

void glitch::video::CNullDriver::endCompile()
{
}

int glitch::video::CNullDriver::getMaxUserClipPlanes() const
{
    return 0;
}

int glitch::video::CNullDriver::getColorFormat() const
{
    return 5;
}

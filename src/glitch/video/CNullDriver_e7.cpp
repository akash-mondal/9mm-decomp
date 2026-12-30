#include "glitch/video/CNullDriver.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/SColor.h"
#include "functions.h"
#include "globals.h"
#include "glitch/video/CDriverBinding.h"
#include "glitch/video/CPrimitiveStream.h"
#include "glitch/video/CVertexStreams.h"
#include "glitch/core/position2d.h"
#include "glitch/video/CMaterialRenderer.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/video/ITexture.h"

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

void glitch::video::CNullDriver::beginCompile(glitch::video::IVideoDriver::ICompileData *compileData)
{
}

glitch::video::E_DRIVER_TYPE glitch::video::CNullDriver::getDriverType() const
{
    return static_cast<glitch::video::E_DRIVER_TYPE>(0);
}

void glitch::video::CNullDriver::draw2DLine(const glitch::core::position2d<int> &position2d2, const glitch::core::position2d<int> &position2d3, glitch::video::SColor color)
{
}

void glitch::video::CNullDriver::setViewportImpl(const glitch::core::recti &value)
{
}

bool glitch::video::CNullDriver::setRenderTarget(const boost::intrusive_ptr<glitch::video::ITexture> &intrusive_ptr2, int value)
{
    return 0;
}

void glitch::video::CNullDriver::commitMaterialRenderer(glitch::video::CMaterialRenderer *materialRenderer)
{
}

void glitch::video::CNullDriver::commitCurrentMaterial()
{
}

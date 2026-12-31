// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "glitch/video/C2DDriver.h"
#include "glitch/IDevice.h"
#include "glitch/core/position2d.h"
#include "glitch/core/rect.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/CMaterialRenderer.h"
#include "glitch/video/CMaterialRendererManager.h"
#include "glitch/video/ITexture.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/video/SColor.h"
#include "glitch/video/detail/IMaterialParameters.h"
#include "glitch/ps/PSHalf.h"
#include "functions.h"
#include "globals.h"
#include <cstdlib>

namespace glitch { namespace video {

// the values stand behind the object, IMaterialParameters works on them
static inline detail::IMaterialParameters<CMaterial, ISharedMemoryBlockHeader<CMaterial> > *getParameters(const boost::intrusive_ptr<CMaterial> &material)
{
    return reinterpret_cast<detail::IMaterialParameters<CMaterial, ISharedMemoryBlockHeader<CMaterial> > *>(material.get());
}

C2DDriver::C2DDriver(IVideoDriver *driver) : m_videoDriver(driver), m_unk_14(0), m_unk_1C(0), m_unk_1E(false)
{
}

C2DDriver::~C2DDriver()
{
}

void C2DDriver::draw2DImage(IVideoDriver *driver, const boost::intrusive_ptr<ITexture> &texture, const core::position2d<int> &position, const core::recti &source, const core::recti *clip,
                            SColor color, bool useAlpha)
{
    driver->m_device->m_c2DDriver->draw2DImage(texture, position, source, clip, color, useAlpha);
}

void C2DDriver::draw2DImage(const boost::intrusive_ptr<ITexture> &texture, const core::position2d<int> &position, const core::recti &source, const core::recti *clip, SColor color, bool useAlpha)
{
    set2DTexture(texture, useAlpha);
    const int width = __builtin_abs(source.getWidth());
    const int height = __builtin_abs(source.getHeight());
    const core::recti destination(position.X, position.Y, position.X + width, position.Y + height);
    const SColor colors[4] = {color, color, color, color};
    m_videoDriver->draw2DRectangle(destination, source, colors, clip);
}

void C2DDriver::draw2DImage(IVideoDriver *driver, const boost::intrusive_ptr<ITexture> &texture, const core::recti &destination, const core::recti &source, const core::recti *clip,
                            const SColor *colors, bool useAlpha)
{
    driver->m_device->m_c2DDriver->draw2DImage(texture, destination, source, clip, colors, useAlpha);
}

void C2DDriver::draw2DImage(const boost::intrusive_ptr<ITexture> &texture, const core::recti &destination, const core::recti &source, const core::recti *clip, const SColor *colors, bool useAlpha)
{
    set2DTexture(texture, useAlpha);
    if (colors) {
        m_videoDriver->draw2DRectangle(destination, source, colors, clip);
    } else {
        const SColor white[4] = {SColor(255, 255, 255, 255), SColor(255, 255, 255, 255), SColor(255, 255, 255, 255), SColor(255, 255, 255, 255)};
        m_videoDriver->draw2DRectangle(destination, source, white, clip);
    }
}

void C2DDriver::draw2DRectangle(IVideoDriver *driver, SColor color, const core::recti &position, const core::recti *clip)
{
    driver->m_device->m_c2DDriver->draw2DRectangle(color, position, clip);
}

void C2DDriver::draw2DRectangle(SColor color, const core::recti &position, const core::recti *clip)
{
    set2DTexture(boost::intrusive_ptr<ITexture>(), false);
    const SColor colors[4] = {color, color, color, color};
    const core::recti source;
    m_videoDriver->draw2DRectangle(position, source, colors, clip);
}

void C2DDriver::draw2DRectangle(IVideoDriver *driver, const core::recti &position, SColor colorLeftUp, SColor colorRightUp, SColor colorLeftDown, SColor colorRightDown, const core::recti *clip)
{
    driver->m_device->m_c2DDriver->draw2DRectangle(position, colorLeftUp, colorRightUp, colorLeftDown, colorRightDown, clip);
}

void C2DDriver::draw2DRectangle(const core::recti &position, SColor colorLeftUp, SColor colorRightUp, SColor colorLeftDown, SColor colorRightDown, const core::recti *clip)
{
    set2DTexture(boost::intrusive_ptr<ITexture>(), false);
    const SColor colors[4] = {colorLeftUp, colorRightUp, colorRightDown, colorLeftDown};
    const core::recti source;
    m_videoDriver->draw2DRectangle(position, source, colors, clip);
}

boost::intrusive_ptr<CMaterial> C2DDriver::set2DTexture(IVideoDriver *driver, const boost::intrusive_ptr<ITexture> &texture, bool useAlpha)
{
    return driver->m_device->m_c2DDriver->set2DTexture(texture, useAlpha);
}

boost::intrusive_ptr<CMaterial> C2DDriver::set2DTexture(const boost::intrusive_ptr<ITexture> &texture, bool useAlpha)
{
    const boost::intrusive_ptr<CMaterial> material = get2DMaterial(texture, useAlpha);
    m_videoDriver->setMaterial(material, static_cast<const boost::intrusive_ptr<CVertexAttributeMap> *>(0));
    return material;
}

boost::intrusive_ptr<CMaterial> C2DDriver::get2DMaterial(const boost::intrusive_ptr<ITexture> &texture, bool useAlpha)
{
    if (!m_unk_1E)
        init();

    if (!texture)
        return m_unk_C;
    if (useAlpha) {
        getParameters(m_unk_10)->setParameter(m_unk_14, 0u, texture);
        return m_unk_10;
    }
    getParameters(m_unk_18)->setParameter(m_unk_1C, 0u, texture);
    return m_unk_18;
}

void C2DDriver::init()
{
    if (m_unk_1E)
        return;

    m_unk_C = m_videoDriver->m_unk_B4->createMaterialInstance(EMT_UNLIT_NON_TEXTURED_BLEND_NO_DEPTH);
    m_unk_10 = m_videoDriver->m_unk_B4->createMaterialInstance(EMT_UNLIT_TEXTURED_BLEND_TEXTURE_ALPHA_NO_CULLING_NO_DEPTH);
    m_unk_14 = m_unk_10->m_unk_4->getParameterID(ESPT_TEXTURE, 0);
    m_unk_18 = m_videoDriver->m_unk_B4->createMaterialInstance(EMT_UNLIT_TEXTURED_BLEND_NO_DEPTH);
    m_unk_1C = m_unk_18->m_unk_4->getParameterID(ESPT_TEXTURE, 0);
    m_unk_1E = true;
}

void C2DDriver::freeTextures()
{
    m_videoDriver->flush();
    if (m_unk_10) {
        const boost::intrusive_ptr<ITexture> noTexture;
        getParameters(m_unk_10)->setParameter(m_unk_14, 0u, noTexture);
    }
    if (m_unk_18) {
        const boost::intrusive_ptr<ITexture> noTexture;
        getParameters(m_unk_18)->setParameter(m_unk_1C, 0u, noTexture);
    }
}

void C2DDriver::draw2DRectangle(IVideoDriver *driver, const core::recti &destination, const core::recti &source, const SColor *colors, const core::recti *clip)
{
    driver->draw2DRectangle(destination, source, colors, clip);
}

}}

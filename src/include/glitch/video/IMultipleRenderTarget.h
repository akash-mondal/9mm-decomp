#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/video/IRenderTarget.h"

namespace glitch { namespace video {
// size about 0x2C (never allocated alone)
struct IMultipleRenderTarget : glitch::video::IRenderTarget {
    IMultipleRenderTarget(glitch::video::IVideoDriver *driver, const glitch::core::dimension2di &size) : glitch::video::IRenderTarget(driver, size) {}
    HEADER_IMPLICIT(virtual ~IMultipleRenderTarget();) // slot +0x00 0x3844e2
    virtual unsigned char getColorFormat() const = 0; // slot +0x18
    virtual bool addTarget(glitch::video::IRenderTarget::E_ATTACHMENT_TYPE, const boost::intrusive_ptr<glitch::video::IRenderBuffer> &) = 0; // slot +0x1C
    virtual bool addTarget(glitch::video::IRenderTarget::E_ATTACHMENT_TYPE, const boost::intrusive_ptr<glitch::video::ITexture> &, glitch::video::E_TEXTURE_CUBE_MAP_FACE, unsigned int) = 0; // slot +0x20
    virtual bool setTarget(glitch::video::IRenderTarget::E_ATTACHMENT_TYPE, const boost::intrusive_ptr<glitch::video::IRenderBuffer> &, unsigned int) = 0; // slot +0x24
    virtual bool setTarget(glitch::video::IRenderTarget::E_ATTACHMENT_TYPE, const boost::intrusive_ptr<glitch::video::ITexture> &, glitch::video::E_TEXTURE_CUBE_MAP_FACE, unsigned int, unsigned int) = 0; // slot +0x28
    virtual unsigned int getTargetCount(glitch::video::IRenderTarget::E_ATTACHMENT_TYPE) const = 0; // slot +0x2C
    virtual bool removeTarget(glitch::video::IRenderTarget::E_ATTACHMENT_TYPE, unsigned int) = 0; // slot +0x30
};
}}
SIZE_IS(glitch::video::IMultipleRenderTarget, 0x2C); // estimated

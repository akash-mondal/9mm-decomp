#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/video/SColor.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/IReferenceCounted.h"

namespace glitch { namespace gui {
// size about 0x8 (never allocated alone)
struct IGUISpriteBank : glitch::IReferenceCounted {
    HEADER_IMPLICIT(HEADER_INLINE virtual ~IGUISpriteBank();) // slot +0x00 0x3119e2
    virtual std::vector<glitch::core::recti, glitch::core::SAllocator<glitch::core::recti> > &getPositions() = 0; // slot +0x0C
    virtual std::vector<glitch::gui::SGUISprite, glitch::core::SAllocator<glitch::gui::SGUISprite> > &getSprites() = 0; // slot +0x10
    virtual unsigned int getTextureCount() const = 0; // slot +0x14
    virtual boost::intrusive_ptr<glitch::video::ITexture> getTexture(unsigned int) const = 0; // slot +0x18
    virtual void addTexture(const boost::intrusive_ptr<glitch::video::ITexture> &) = 0; // slot +0x1C
    virtual void setTexture(unsigned int, const boost::intrusive_ptr<glitch::video::ITexture> &) = 0; // slot +0x20
    virtual void draw2DSprite(unsigned int, const glitch::core::position2d<int> &, const glitch::core::recti * = 0, const glitch::video::SColor & = video::SColor(255,255,255,255), unsigned int = 0, unsigned int = 0, bool = true, bool = false) = 0; // slot +0x24
};
}}
SIZE_IS(glitch::gui::IGUISpriteBank, 0x8); // estimated

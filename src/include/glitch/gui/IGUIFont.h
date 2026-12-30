#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/irrEnums.h"
#include "glitch/video/SColor.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/IReferenceCounted.h"

namespace glitch { namespace gui {
// size about 0x8 (never allocated alone)
struct IGUIFont : glitch::IReferenceCounted {
    HEADER_INLINE virtual ~IGUIFont() HEADER_EMPTY_BODY // slot +0x00 0x306766
    virtual void draw(const wchar_t *, const glitch::core::recti &, glitch::video::SColor, bool = false, bool = false, const glitch::core::recti * = 0) = 0; // slot +0x0C
    virtual void draw(const char *, const glitch::core::recti &, glitch::video::SColor, bool = false, bool = false, const glitch::core::recti * = 0) = 0; // slot +0x10
    virtual void drawInTexture(const wchar_t *, const boost::intrusive_ptr<glitch::video::ITexture> &, glitch::core::recti, glitch::video::SColor, bool, bool) = 0; // slot +0x14
    virtual void drawInTexture(const char *, const boost::intrusive_ptr<glitch::video::ITexture> &, glitch::core::recti, glitch::video::SColor, bool, bool) = 0; // slot +0x18
    virtual glitch::core::dimension2d<int> getDimension(const wchar_t *) const = 0; // slot +0x1C
    virtual bool getDimension(const char *) const = 0; // slot +0x20
    virtual int getCharacterFromPos(const wchar_t *, int) const = 0; // slot +0x24
    HEADER_INLINE virtual glitch::gui::EGUI_FONT_TYPE getType() const; // slot +0x28 0x30609c
    virtual void setKerningWidth(int) = 0; // slot +0x2C
    virtual void setKerningHeight(int) = 0; // slot +0x30
    virtual void setBorder(unsigned int, glitch::video::SColor) = 0; // slot +0x34
    virtual int getKerningWidth(const wchar_t * = 0, const wchar_t * = 0) const = 0; // slot +0x38
    virtual int getKerningHeight() const = 0; // slot +0x3C
    virtual void setTracking(int) = 0; // slot +0x40
    virtual bool getTracking() const = 0; // slot +0x44
};
}}
SIZE_IS(glitch::gui::IGUIFont, 0x8); // estimated

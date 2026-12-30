#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/video/SColor.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/gui/IGUISpriteBank.h"

namespace glitch { namespace gui {
// size 0x34
struct CGUISpriteBank : glitch::gui::IGUISpriteBank {
    virtual ~CGUISpriteBank(); // slot +0x00 0x311632
    virtual std::vector<glitch::core::recti, glitch::core::SAllocator<glitch::core::recti> > &getPositions(); // slot +0x0C 0x3115d0
    virtual std::vector<glitch::gui::SGUISprite, glitch::core::SAllocator<glitch::gui::SGUISprite> > &getSprites(); // slot +0x10 0x3115dc
    virtual unsigned int getTextureCount() const; // slot +0x14 0x3115e8
    virtual boost::intrusive_ptr<glitch::video::ITexture> getTexture(unsigned int) const; // slot +0x18 0x3115fa
    virtual void addTexture(const boost::intrusive_ptr<glitch::video::ITexture> &); // slot +0x1C 0x311958
    virtual void setTexture(unsigned int, const boost::intrusive_ptr<glitch::video::ITexture> &); // slot +0x20 0x3118e8
    virtual void draw2DSprite(unsigned int, const glitch::core::position2d<int> &, const glitch::core::recti * = 0, const glitch::video::SColor & = video::SColor(255,255,255,255), unsigned int = 0, unsigned int = 0, bool = true, bool = false); // slot +0x24 0x3116b6

    CGUISpriteBank(glitch::gui::IGUIEnvironment *); // 0x311546

    std::vector<glitch::gui::SGUISprite, glitch::core::SAllocator<glitch::gui::SGUISprite> > m_sprites; // +0x8
    std::vector<glitch::core::recti, glitch::core::SAllocator<glitch::core::recti> > m_positions; // +0x14
    std::vector<boost::intrusive_ptr<glitch::video::ITexture>, glitch::core::SAllocator<boost::intrusive_ptr<glitch::video::ITexture> > > m_unk_20; // +0x20
    glitch::gui::IGUIEnvironment *m_iguiEnvironment; // +0x2C
    glitch::video::IVideoDriver *m_videoDriver; // +0x30
};
}}
SIZE_IS(glitch::gui::CGUISpriteBank, 0x34);
AT(glitch::gui::CGUISpriteBank, m_sprites, 0x8);
AT(glitch::gui::CGUISpriteBank, m_unk_20, 0x20);
AT(glitch::gui::CGUISpriteBank, m_videoDriver, 0x30);

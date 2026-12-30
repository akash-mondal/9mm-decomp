#include "glitch/gui/CGUISpriteBank.h"
#include "functions.h"
#include "globals.h"
#include "glitch/core/SAllocator.h"
#include "glitch/gui/SGUISprite.h"
#include "glitch/video/ITexture.h"

unsigned int glitch::gui::CGUISpriteBank::getTextureCount() const
{
    return (reinterpret_cast<int>(&*m_unk_20.end()) - reinterpret_cast<int>(&*m_unk_20.begin())) >> 2;
}

std::vector<glitch::gui::SGUISprite, glitch::core::SAllocator<glitch::gui::SGUISprite> > &glitch::gui::CGUISpriteBank::getSprites()
{
    return m_sprites;
}

void glitch::gui::CGUISpriteBank::addTexture(const boost::intrusive_ptr<glitch::video::ITexture> &intrusive_ptr2)
{
    m_unk_20.push_back(intrusive_ptr2);
}

std::vector<glitch::core::recti, glitch::core::SAllocator<glitch::core::recti> > &glitch::gui::CGUISpriteBank::getPositions()
{
    return m_positions;
}

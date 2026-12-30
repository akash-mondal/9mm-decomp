#include "glitch/gui/CGUISpriteBank.h"
#include "functions.h"
#include "globals.h"
#include "glitch/core/SAllocator.h"
#include "glitch/gui/SGUISprite.h"

unsigned int glitch::gui::CGUISpriteBank::getTextureCount() const
{
    return (reinterpret_cast<int>(&*m_unk_20.end()) - reinterpret_cast<int>(&*m_unk_20.begin())) >> 2;
}

std::vector<glitch::gui::SGUISprite, glitch::core::SAllocator<glitch::gui::SGUISprite> > &glitch::gui::CGUISpriteBank::getSprites()
{
    return m_sprites;
}

#include "glitch/io/CTextureAttribute.h"
#include "functions.h"
#include "globals.h"
#include "glitch/video/ITexture.h"

const wchar_t *glitch::io::CTextureAttribute::getTypeString() const
{
    return L"texture";
}

glitch::io::E_ATTRIBUTE_TYPE glitch::io::CTextureAttribute::getType() const
{
    return static_cast<glitch::io::E_ATTRIBUTE_TYPE>(0x1a);
}

boost::intrusive_ptr<glitch::video::ITexture> glitch::io::CTextureAttribute::getTexture()
{
    glitch::video::ITexture *texture = m_texture.get();
    return texture;
}

bool glitch::io::CTextureAttribute::getBool()
{
    return m_texture;
}

glitch::core::stringc glitch::io::CTextureAttribute::getString()
{
    return glitch::io::toString(m_texture, m_videoDriver);
}

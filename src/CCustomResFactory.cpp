#include "game/CCustomResFactory.h"
#include "glitch/IDevice.h"
#include "glitch/video/CNullDriver.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/video/CTextureManager.h"
#include "glitch/video/ITexture.h"

extern glitch::IDevice **g_00514658;

bool CCustomResFactory::skipTopMipmaps(const char *)
{
    return true;
}

CCustomResFactory::~CCustomResFactory()
{
}

boost::intrusive_ptr<glitch::video::ITexture> CCustomResFactory::getTexture(const char *name)
{
    glitch::core::stringc hashedName;
    {
        glitch::core::stringc textureName(name);
        GetHashName(textureName, hashedName);
    }

    return (*g_00514658)->m_nullDriver->m_textureManager->getTexture(name, hashedName.c_str());
}

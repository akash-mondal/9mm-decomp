#include "glitch/ps/PSConstants.h"
#include "game/CCustomResFactory.h"
#include "glitch/IDevice.h"
#include "glitch/video/CNullDriver.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/video/CTextureManager.h"
#include "glitch/video/ITexture.h"
#include "glitch/collada/CResFile.h"
#include "glitch/collada/SImage.h"
#include "glitch/io/IReadFile.h"
#include <algorithm>

extern glitch::IDevice **g_00514658;

DEFINED_IN_HEADER(CCustomResFactory::~CCustomResFactory() {})

boost::intrusive_ptr<glitch::video::ITexture> CCustomResFactory::getTexture(const char *name)
{
    glitch::core::stringc hashedName;
    {
        glitch::core::stringc textureName(name);
        GetHashName(textureName, hashedName);
    }

    return (*g_00514658)->m_nullDriver->m_textureManager->getTexture(name, hashedName.c_str());
}

boost::intrusive_ptr<glitch::video::ITexture> CCustomResFactory::getTexture(
    glitch::collada::CResFile *,
    const glitch::core::stringc &name,
    glitch::io::IReadFile *readFile,
    glitch::video::CTextureManager *textureManager,
    glitch::collada::SImage *image)
{
    glitch::core::stringc hashedName;
    {
        glitch::core::stringc textureName(image->m_unk_8);
        GetHashName(textureName, hashedName);
    }

    boost::intrusive_ptr<glitch::video::ITexture> texture =
        getTextureImpl(name, readFile, textureManager, image->m_unk_8, hashedName.c_str());

    if (texture) {
        if (((texture->m_unk_24 >> 15) & 7) != 1) {
            texture->m_unk_24 = (texture->m_unk_24 & ~(7u << 15)) | (1u << 15);
            texture->m_unk_2C |= 8;
        }

        if (texture->m_unk_2A <= 1) {
            if (((texture->m_unk_24 >> 12) & 7) != 1) {
                texture->m_unk_24 = (texture->m_unk_24 & ~(7u << 12)) | (1u << 12);
                texture->m_unk_2C |= 4;
            }
        } else {
            if (((texture->m_unk_24 >> 12) & 7) != 5) {
                texture->m_unk_24 = (texture->m_unk_24 & ~(7u << 12)) | (5u << 12);
                texture->m_unk_2C |= 4;
            }

            if (texture->m_unk_34 != 0.0f) {
                texture->m_unk_34 = 0.0f;
                texture->m_unk_2C |= 0x100;
            }
        }
    }

    return texture;
}

void CCustomResFactory::GetHashName(const glitch::core::stringc &name, glitch::core::stringc &hashName)
{
    int lastSlash = static_cast<int>(name.rfind('/'));
    int lastBackslash = static_cast<int>(name.rfind('\\'));
    int lastSep = std::max(lastSlash, lastBackslash);
    int size = static_cast<int>(name.size());
    int dotPos = static_cast<int>(name.rfind('.'));
    int extensionLength = dotPos != -1 ? size - dotPos : 0;

    if (lastSep >= size) {
        if (extensionLength != 0)
            hashName = name.substr(0, size - extensionLength);
        else
            hashName = name;
    } else {
        hashName = name.substr(lastSep + 1, size - lastSep - extensionLength - 1);
    }
}

unsigned int CCustomResFactory::skipTopMipmaps(const char *)
{
    return true;
}

#include "glitch/video/IImageLoader.h"
#include "glitch/io/IReadFile.h"
#include "glitch/video/STextureDesc.h"
#include "functions.h"
#include "globals.h"
#include "glitch/video/ITexture.h"

DEFINED_IN_HEADER(
bool glitch::video::IImageLoader::loadTextureHeader(glitch::io::IReadFile *readFile, glitch::video::STextureDesc &textureDesc) const
{
    return 0;
}

bool glitch::video::IImageLoader::hasTextureLoadInterface()
{
    return 0;
}

bool glitch::video::IImageLoader::loadTextureData(glitch::io::IReadFile *a1, const boost::intrusive_ptr<glitch::video::ITexture> &a2, const glitch::video::STextureDesc &a3) const
{
    return 0;
}
)

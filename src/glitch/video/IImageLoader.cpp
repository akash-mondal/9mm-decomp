#include "glitch/video/IImageLoader.h"
#include "glitch/io/IReadFile.h"
#include "glitch/video/STextureDesc.h"
#include "functions.h"
#include "globals.h"

bool glitch::video::IImageLoader::loadTextureHeader(glitch::io::IReadFile *readFile, glitch::video::STextureDesc &textureDesc) const
{
    return 0;
}

bool glitch::video::IImageLoader::hasTextureLoadInterface()
{
    return 0;
}

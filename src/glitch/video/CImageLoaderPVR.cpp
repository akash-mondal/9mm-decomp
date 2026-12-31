#include "glitch/video/CImageLoaderPVR.h"
#include "functions.h"
#include "globals.h"

bool glitch::video::CImageLoaderPVR::hasTextureLoadInterface()
{
    return 1;
}

bool glitch::video::CImageLoaderPVR::isALoadableFileExtension(const char *text) const
{
    return strstr(text, ".pvr") || strstr(text, ".btex");
}

glitch::video::CImageLoaderPVR::~CImageLoaderPVR()
{
}

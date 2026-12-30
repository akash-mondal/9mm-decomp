#include "glitch/video/CImageLoaderPVR.h"
#include "functions.h"
#include "globals.h"

bool glitch::video::CImageLoaderPVR::hasTextureLoadInterface()
{
    return 1;
}

bool glitch::video::CImageLoaderPVR::isALoadableFileExtension(const char *text) const
{
    char* tmp0, * tmp1 = text;
    tmp0 = tmp1;
    return !strstr(tmp0, ".pvr") ? strstr(text, ".btex") != 0 : 1;
}

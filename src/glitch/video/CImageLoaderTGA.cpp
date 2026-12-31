#include "glitch/video/CImageLoaderTGA.h"
#include "functions.h"
#include "globals.h"

bool glitch::video::CImageLoaderTGA::isALoadableFileExtension(const char *text) const
{
    return !strstr(text, ".tga") ? strstr(text, ".TGA") != 0 : 1;
}

glitch::video::CImageLoaderTGA::~CImageLoaderTGA()
{
}

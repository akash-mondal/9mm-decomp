#include "functions.h"
#include "globals.h"

bool glitch::video::CImageLoaderPVR::CDataInfo::needsFlip() const
{
    return 0;
}

bool glitch::video::CImageLoaderPVR::CDataInfo::isLittleEndian() const
{
    return 1;
}

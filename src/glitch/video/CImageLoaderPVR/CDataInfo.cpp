#include "functions.h"
#include "globals.h"
#include "glitch/video/CImageLoaderPVR.h"

bool glitch::video::CImageLoaderPVR::CDataInfo::needsFlip() const
{
    return 0;
}

bool glitch::video::CImageLoaderPVR::CDataInfo::isLittleEndian() const
{
    return 1;
}

int glitch::video::CImageLoaderPVR::CDataInfo::getFilePitch(unsigned char value) const
{
    return 0;
}

int glitch::video::CImageLoaderPVR::CDataInfo::getFileDataSize() const
{
    return m_fileDataSize;
}

glitch::video::CImageLoaderPVR::CDataInfo::~CDataInfo()
{
}

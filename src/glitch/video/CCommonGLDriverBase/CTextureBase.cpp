#include "functions.h"
#include "globals.h"
#include "glitch/video/CCommonGLDriverBase.h"

bool glitch::video::CCommonGLDriverBase::CTextureBase::getMappedPtr() const
{
    return 0;
}

void glitch::video::CCommonGLDriverBase::CTextureBase::unmapImpl() const
{
}

glitch::video::CCommonGLDriverBase::CTextureBase::~CTextureBase()
{
}

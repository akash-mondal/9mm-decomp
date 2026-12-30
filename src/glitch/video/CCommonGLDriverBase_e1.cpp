#include "glitch/video/CCommonGLDriverBase.h"
#include "functions.h"
#include "globals.h"

unsigned char glitch::video::CCommonGLDriverBase::getClearStencil() const
{
    return m_blendEnable.m_unk_35;
}

int glitch::video::CCommonGLDriverBase::getBlendColor() const
{
    return m_blendEnable.m_unk_40;
}

int glitch::video::CCommonGLDriverBase::getColorFormat() const
{
    return m_unk_22C[0xc];
}

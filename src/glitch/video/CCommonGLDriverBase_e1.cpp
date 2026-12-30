#include "glitch/video/CCommonGLDriverBase.h"
#include "functions.h"
#include "globals.h"
#include "glitch/video/detail/driver/SRenderState.h"

unsigned char glitch::video::CCommonGLDriverBase::getClearStencil() const
{
    return m_blendEnable.m_unk_35;
}

glitch::video::SColor glitch::video::CCommonGLDriverBase::getBlendColor() const
{
    return m_blendEnable.m_unk_40;
}

int glitch::video::CCommonGLDriverBase::getColorFormat() const
{
    return m_unk_24C[4];
}

unsigned char glitch::video::CCommonGLDriverBase::getStencilMask(bool *enabled) const
{
    return m_blendEnable.m_unk_34;
}

void glitch::video::CCommonGLDriverBase::getRenderState(glitch::video::detail::driver::SRenderState &renderState) const
{
    reinterpret_cast<const glitch::video::CCommonGLDriverBase::SShadowRenderState *>(reinterpret_cast<const glitch::video::detail::driver::SRenderState *>(&m_blendEnable))->getRenderState(renderState);
}

bool glitch::video::CCommonGLDriverBase::getBlendEnable() const
{
    return m_blendEnable.m_unk_0;
}

glitch::video::CCommonGLDriverBase::~CCommonGLDriverBase()
{
}

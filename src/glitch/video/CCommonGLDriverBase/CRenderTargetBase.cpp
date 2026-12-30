#include "functions.h"
#include "globals.h"
#include "glitch/video/IRenderTarget.h"
#include "glitch/video/ITexture.h"
#include "glitch/video/IRenderBuffer.h"

unsigned char glitch::video::CCommonGLDriverBase::CRenderTargetBase::getColorFormat() const
{
    return m_colorFormat;
}

bool glitch::video::CCommonGLDriverBase::CRenderTargetBase::addTarget(glitch::video::IRenderTarget::E_ATTACHMENT_TYPE e_ATTACHMENT_TYPE, const boost::intrusive_ptr<glitch::video::IRenderBuffer> &intrusive_ptr2)
{
    return setTargetInternal(static_cast<glitch::video::IRenderTarget::E_ATTACHMENT_TYPE>(e_ATTACHMENT_TYPE), intrusive_ptr2, 0xffffffff);
}

bool glitch::video::CCommonGLDriverBase::CRenderTargetBase::setTarget(glitch::video::IRenderTarget::E_ATTACHMENT_TYPE e_ATTACHMENT_TYPE, const boost::intrusive_ptr<glitch::video::IRenderBuffer> &intrusive_ptr2, unsigned int value)
{
    return setTargetInternal(static_cast<glitch::video::IRenderTarget::E_ATTACHMENT_TYPE>(e_ATTACHMENT_TYPE), intrusive_ptr2, value);
}

bool glitch::video::CCommonGLDriverBase::CRenderTargetBase::addTarget(glitch::video::IRenderTarget::E_ATTACHMENT_TYPE e_ATTACHMENT_TYPE, const boost::intrusive_ptr<glitch::video::ITexture> &intrusive_ptr2, glitch::video::E_TEXTURE_CUBE_MAP_FACE e_TEXTURE_CUBE_MAP_FACE, unsigned int value)
{
    return setTargetInternal(static_cast<glitch::video::IRenderTarget::E_ATTACHMENT_TYPE>(e_ATTACHMENT_TYPE), intrusive_ptr2, static_cast<glitch::video::E_TEXTURE_CUBE_MAP_FACE>(e_TEXTURE_CUBE_MAP_FACE), value, 0xffffffff);
}

bool glitch::video::CCommonGLDriverBase::CRenderTargetBase::setTarget(glitch::video::IRenderTarget::E_ATTACHMENT_TYPE e_ATTACHMENT_TYPE, const boost::intrusive_ptr<glitch::video::ITexture> &intrusive_ptr2, glitch::video::E_TEXTURE_CUBE_MAP_FACE e_TEXTURE_CUBE_MAP_FACE, unsigned int value, unsigned int value2)
{
    return setTargetInternal(static_cast<glitch::video::IRenderTarget::E_ATTACHMENT_TYPE>(e_ATTACHMENT_TYPE), intrusive_ptr2, static_cast<glitch::video::E_TEXTURE_CUBE_MAP_FACE>(e_TEXTURE_CUBE_MAP_FACE), value, value2);
}

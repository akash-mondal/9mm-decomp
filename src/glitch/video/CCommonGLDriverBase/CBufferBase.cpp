#include "functions.h"
#include "globals.h"
#include "glitch/video/CCommonGLDriverBase.h"
#include "glitch/video/IBuffer.h"

int glitch::video::CCommonGLDriverBase::CBufferBase::getMappedPtr() const
{
    return m_mappedPtr;
}

glitch::video::CCommonGLDriverBase::CBufferBase::CBufferBase(glitch::video::CCommonGLDriverBase *commonGLDriverBase, glitch::video::E_BUFFER_TYPE e_BUFFER_TYPE, glitch::video::E_BUFFER_USAGE e_BUFFER_USAGE, unsigned int value, void *data, bool enabled)
    : glitch::video::IBuffer(static_cast<glitch::video::E_BUFFER_TYPE>(e_BUFFER_TYPE), static_cast<glitch::video::E_BUFFER_USAGE>(e_BUFFER_USAGE), value, data, enabled)
{
    m_commonGLDriverBase = commonGLDriverBase;
    m_unk_18 = 0;
    m_mappedPtr = 0;
}

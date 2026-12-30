#include "glitch/video/CCommonGLDriverBase.h"
#include "functions.h"
#include "globals.h"

bool glitch::video::CCommonGLDriverBase::getDepthMask() const
{
    return m_blendEnable.m_unk_3;
}

float glitch::video::CCommonGLDriverBase::getLineWidth() const
{
    return m_blendEnable.m_unk_54;
}

glitch::video::E_COMPARE_FUNC glitch::video::CCommonGLDriverBase::getDepthFunc() const
{
    return static_cast<glitch::video::E_COMPARE_FUNC>(m_blendEnable.m_unk_1C);
}

float glitch::video::CCommonGLDriverBase::getClearDepth() const
{
    return m_blendEnable.m_unk_48;
}

float glitch::video::CCommonGLDriverBase::getPointSize() const
{
    return m_blendEnable.m_unk_58;
}

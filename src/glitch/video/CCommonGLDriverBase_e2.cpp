#include "glitch/video/CCommonGLDriverBase.h"
#include "functions.h"
#include "globals.h"

bool glitch::video::CCommonGLDriverBase::getStencilTestEnable() const
{
    return m_blendEnable.m_unk_10;
}

bool glitch::video::CCommonGLDriverBase::getSampleAlphaToCoverageEnable() const
{
    return m_blendEnable.m_unk_C;
}

int glitch::video::CCommonGLDriverBase::getStencilFunc() const
{
    return static_cast<unsigned int>(*reinterpret_cast<const unsigned char *>(&m_blendEnable.m_unk_2C));
}

int glitch::video::CCommonGLDriverBase::getStencilFuncMask(bool *enabled) const
{
    return static_cast<unsigned int>(reinterpret_cast<const unsigned char *>(&m_blendEnable.m_unk_2C)[2]);
}

bool glitch::video::CCommonGLDriverBase::getPolygonOffsetLineEnable() const
{
    return m_blendEnable.m_unk_9;
}

bool glitch::video::CCommonGLDriverBase::getScissorEnable() const
{
    return m_blendEnable.m_unk_F;
}

int *glitch::video::CCommonGLDriverBase::getScissor() const
{
    return &m_blendEnable.m_unk_68.m_unk_0;
}

float glitch::video::CCommonGLDriverBase::getSampleCoverageValue() const
{
    return m_blendEnable.m_unk_64;
}

bool glitch::video::CCommonGLDriverBase::getPolygonOffsetFillEnable() const
{
    return m_blendEnable.m_unk_8;
}

bool glitch::video::CCommonGLDriverBase::getPolygonOffsetPointEnable() const
{
    return m_blendEnable.m_unk_A;
}

bool glitch::video::CCommonGLDriverBase::getSampleCoverageEnable() const
{
    return m_blendEnable.m_unk_D;
}

bool glitch::video::CCommonGLDriverBase::getSampleCoverageInvert() const
{
    return m_blendEnable.m_unk_E;
}

void glitch::video::CCommonGLDriverBase::getPolygonOffset(float &value, float &value2) const
{
    value = m_blendEnable.m_unk_5C;
    value2 = m_blendEnable.m_unk_60;
}

glitch::video::CCommonGLDriverBase::~CCommonGLDriverBase()
{
}

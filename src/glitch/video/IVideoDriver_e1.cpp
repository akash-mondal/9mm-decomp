#include "glitch/video/IVideoDriver.h"
#include "glitch/video/CGLSLShader.h"
#include "glitch/video/IShader.h"
#include "functions.h"
#include "globals.h"
#include "glitch/video/CLight.h"

void glitch::video::IVideoDriver::onShaderDestroyed(glitch::video::IShader *shader)
{
    if (m_cglslShader == static_cast<glitch::video::CGLSLShader *>(shader)) {
        m_cglslShader = 0;
    }
}

bool glitch::video::IVideoDriver::checkDriverReset()
{
    return 0;
}

unsigned int glitch::video::IVideoDriver::getMaximalPrimitiveCount() const
{
    return 0xffffffff;
}

void glitch::video::IVideoDriver::setMaxTextureSize(const glitch::core::dimension2di &value)
{
    int number = value.Width;
    m_maxTextureSize.Height = value.Height;
    m_maxTextureSize.Width = number;
}

void glitch::video::IVideoDriver::setOption(unsigned int value, bool enabled)
{
    if (enabled) {
        m_unk_60 = m_unk_60 | value;
        return;
    }
    m_unk_60 = m_unk_60 & ~value;
    if (value & 0x100) {
        flush();
    }
}

bool glitch::video::IVideoDriver::beginScene()
{
    m_unk_50 = 0;
    m_unk_54 = 0;
    m_unk_58 = 0;
    m_unk_5C = 0;
    return 1;
}

void glitch::video::IVideoDriver::resetDefaultDynamicLight()
{
    glitch::video::CLight *light = m_unk_18.get();
    light->m_ambientColor_10 = 0.0f;
    light->m_ambientColor_C = 0.0f;
    light->m_ambientColor_8 = 0.0f;
    light->m_ambientColor = 0.0f;
    light = m_unk_18.get();
    light->m_diffuseColor.m_unk_C = 0.0f;
    light->m_diffuseColor.m_unk_8 = 0.0f;
    light->m_diffuseColor.m_unk_4 = 0.0f;
    light->m_diffuseColor.m_unk_0 = 0.0f;
    light = m_unk_18.get();
    light->m_specularColor_30 = 0.0f;
    light->m_specularColor_2C = 0.0f;
    light->m_specularColor_28 = 0.0f;
    light->m_specularColor = 0.0f;
    light = m_unk_18.get();
    light->m_unk_34.X = 1.0f;
    light->m_unk_34.Y = 0.0f;
    light->m_unk_34.Z = 0.0f;
    m_unk_18.get()->m_radius = 0.0f;
    light = m_unk_18.get();
    light->m_innerConeAngle = 0.0f;
    light->m_outerConeAngle = 0.0f;
    m_unk_18.get()->m_falloff = 0.0f;
    reinterpret_cast<unsigned short *>(m_unk_18.get())[0x2c] = 3;
    reinterpret_cast<char *>(m_unk_18.get())[0x5a] = 0;
}

#include "glitch/ps/PSConstants.h"
#include "glitch/video/CNullShader.h"
#include "functions.h"
#include "globals.h"
#include "glitch/io/IAttributes.h"
#include "glitch/video/IShader.h"
#include "glitch/video/CNullDriver.h"



glitch::video::CNullShader::CNullShader(glitch::video::CNullDriver *nullDriver)
    : glitch::video::IShader(0, "", nullDriver)
{
}

glitch::video::CNullShader::CNullShader(unsigned short value, const char *text, glitch::video::CNullDriver *nullDriver)
    : glitch::video::IShader(value, text, nullDriver)
{
    m_unk_30 = static_cast<unsigned int>(m_unk_2C);
    m_unk_34 = 0;
    m_unk_24 = 1;
}

int glitch::video::CNullShader::getHashValue() const
{
    if (m_unk_34) {
        m_unk_30 = m_unk_2C;
        m_unk_34 = false;
    }
    return m_unk_30;
}

int glitch::video::CNullShader::getShaderSize() const
{
    if (m_unk_34) {
        m_unk_30 = m_unk_2C;
        m_unk_34 = false;
    }
    return m_unk_38;
}

void glitch::video::CNullShader::deserializeAttributes(glitch::io::IAttributes *attributes)
{
    glitch::video::IShader::deserializeAttributes(attributes);
    m_unk_30 = static_cast<unsigned int>(m_unk_2C);
    m_unk_34 = 0;
}

glitch::video::CNullShader::~CNullShader()
{
}

void glitch::video::CNullShader::serializeAttributes(glitch::io::IAttributes *attributes) const
{
    glitch::video::IShader::serializeAttributes(attributes);
}

void glitch::video::CNullShader::bindShader() const
{
}

void glitch::video::CNullShader::releaseDriverSpecificResources()
{
}

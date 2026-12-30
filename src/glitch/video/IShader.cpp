#include "glitch/video/IShader.h"
#include "functions.h"
#include "globals.h"

void glitch::video::IShader::removeBatchBaker() const
{
    m_videoDriver->m_shaderManager->removeBatchBaker(m_unk_2C);
}

boost::intrusive_ptr<glitch::video::IBatchBaker> glitch::video::IShader::getBatchBaker() const
{
    return m_videoDriver->m_shaderManager->getBatchBaker(m_unk_2C);
}

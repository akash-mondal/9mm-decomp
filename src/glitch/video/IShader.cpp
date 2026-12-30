#include "glitch/video/IShader.h"
#include "functions.h"
#include "globals.h"

void glitch::video::IShader::removeBatchBaker() const
{
    m_videoDriver->m_shaderManager->removeBatchBaker(*reinterpret_cast<const unsigned short *>(&this[1].m_videoDriver));
}

UnknownRet glitch::video::IShader::getBatchBaker() const
{
    return m_videoDriver->m_shaderManager->getBatchBaker(*reinterpret_cast<const unsigned short *>(&this[1].m_videoDriver));
}

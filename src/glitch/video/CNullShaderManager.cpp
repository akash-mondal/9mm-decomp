// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "glitch/video/CNullShaderManager.h"
#include "glitch/video/CGLSLShader.h"
#include "glitch/video/CNullDriver.h"
#include "glitch/video/CNullShader.h"
#include "functions.h"
#include "globals.h"
#include <iostream>

namespace glitch { namespace video {

boost::intrusive_ptr<IShader> CNullShaderManager::createShader(const char *name)
{
    const unsigned short id = getId(name);
    if (id != 0xffff) {
        return get(id);
    }
    const unsigned short newId = m_firstFree;
    boost::intrusive_ptr<IShader> shader(new CNullShader(newId, name, static_cast<CNullDriver *>(m_videoDriver)));
    addShader(shader);
    return shader;
}

unsigned short CNullShaderManager::removeUnusedShaders()
{
    return IShaderManager::removeUnusedShaders();
}

boost::intrusive_ptr<CGLSLShader> CNullShaderManager::createEmptyShader(const char *)
{
    return reinterpret_cast<CGLSLShader *>(new CNullShader(static_cast<CNullDriver *>(m_videoDriver)));
}

} }

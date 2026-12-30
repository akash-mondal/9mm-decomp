#include "glitch/video/IVideoDriver.h"
#include "glitch/video/CGLSLShader.h"
#include "glitch/video/IShader.h"
#include "functions.h"
#include "globals.h"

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

#include "glitch/video/CGLSLShaderHandler.h"
#include "functions.h"
#include "globals.h"
#include "glitch/video/IShaderManager.h"
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "glitch/os/Printer.h"
#include "glitch/core/SScopedProcessArray.h"


glitch::video::CGLSLShaderHandler::CGLSLShaderHandler()
{
    m_unk_0 = 0;
}

bool glitch::video::CGLSLShaderHandler::initShaderHandler(glitch::video::IShaderManager *shaderManager)
{
    return 1;
}

// glitch/video/CGLSLShaderHandler_m1.cpp


extern "C" const unsigned char *glGetString(unsigned int);

#include "glitch/core/fast_atof.h"

namespace glitch { namespace core {
const char *fast_atof_move(const char *, float &);
}}

namespace glitch { namespace video {

bool CGLSLShaderHandler::doVersionCheck(unsigned int)
{
    glitch::core::stringc versionString(
        reinterpret_cast<const char *>(glGetString(0x8B8C)));

    int dotPos = versionString.find('.');
    if (dotPos > 0) {
        int spacePos = versionString.find(' ', dotPos);
        if (dotPos < spacePos)
            versionString = versionString.substr(dotPos - 1, spacePos - dotPos + 1);
        else
            versionString = versionString.substr(dotPos - 1, versionString.length() - dotPos + 1);
    }

    const float version = glitch::core::fast_atof(versionString.c_str());

    unsigned int versionCode = static_cast<int>(version) * 100 +
                               static_cast<int>(ceilf((version - floorf(version)) * 10.0f));
    m_unk_0 = versionCode;

    if (versionCode < 100)
        return false;

    core::SScopedProcessArray<char> processBuffer(32);
    os::Printer::log("    GLSL version", versionString.c_str(), ELOGL_1);
    return true;
}

}}

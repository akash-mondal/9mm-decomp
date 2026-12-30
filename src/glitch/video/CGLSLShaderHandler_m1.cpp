// glitch/video/CGLSLShaderHandler_m1.cpp
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"

#include "glitch/video/CGLSLShaderHandler.h"
#include "glitch/os/Printer.h"

extern "C" const unsigned char *glGetString(unsigned int);

namespace glitch { namespace core {
void releaseProcessBuffer(void *);
glitch::collada::SMesh *allocProcessBuffer(int);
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

    float version;
    glitch::core::fast_atof_move(versionString.c_str(), version);

    unsigned int versionCode = static_cast<int>(version) * 100 +
                               static_cast<int>(ceilf((version - floorf(version)) * 10.0f));
    m_unk_0 = versionCode;

    bool supported = false;
    if (versionCode >= 100) {
        glitch::collada::SMesh *processBuffer = glitch::core::allocProcessBuffer(32);
        glitch::os::Printer::log("    GLSL version", versionString.c_str(), glitch::ELOGL_1);
        if (processBuffer != NULL)
            glitch::core::releaseProcessBuffer(processBuffer);
        processBuffer = NULL;
        supported = true;
    }

    return supported;
}

}}

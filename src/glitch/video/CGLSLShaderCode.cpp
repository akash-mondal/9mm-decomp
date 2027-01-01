#include "glitch/ps/PSConstants.h"
#include "glitch/video/CGLSLShaderCode.h"
#include "glitch/core/SScopedProcessArray.h"
#include "glitch/os/Printer.h"
#include "glitch/ps/PSHalf.h"
#include "functions.h"
#include "globals.h"
#include <cstring>

extern "C" {
int glCreateShader(unsigned int);
}
extern "C" {
void glDeleteShader(unsigned int);
}
extern "C" {
void glShaderSource(unsigned int, int, const char **, const int *);
}
extern "C" {
void glCompileShader(unsigned int);
}
extern "C" {
void glGetShaderiv(unsigned int, unsigned int, int *);
}
extern "C" {
void glGetShaderInfoLog(unsigned int, int, int *, char *);
}
extern "C" {
void glGetProgramInfoLog(unsigned int, int, int *, char *);
}
namespace glitch {
namespace video {
enum {
    GL_FRAGMENT_SHADER = 0x8b30,
    GL_VERTEX_SHADER = 0x8b31,
    GL_SHADER_TYPE = 0x8b4f,
    GL_COMPILE_STATUS = 0x8b81,
    GL_INFO_LOG_LENGTH = 0x8b84
};
}
}

namespace glitch {
namespace video {
CGLSLShaderCode::CGLSLShaderCode(const char *name, const char **sources, E_SHADER_TYPE type, CProgrammableGLDriver<CGLSLShaderHandler> *driver, bool compile)
    : IShaderCode(name), m_unk_C(driver), m_unk_10(0), m_unk_14(false)
{
    const char **end = sources;
    while (*end)
        ++end;
    createShader(type == EST_4 ? GL_VERTEX_SHADER : GL_FRAGMENT_SHADER, sources, end - sources);
    if (compile)
        compileShader();
}
}
}

namespace glitch {
namespace video {
bool CGLSLShaderCode::compileShader() const
{
    if (m_unk_14)
        return false;

    glCompileShader(m_unk_10);

    int compiled = 0;
    glGetShaderiv(m_unk_10, GL_COMPILE_STATUS, &compiled);
    int logSize = 0;
    glGetShaderiv(m_unk_10, GL_INFO_LOG_LENGTH, &logSize);
    if (!compiled) {
        core::SScopedProcessArray<char> log(logSize);
        int written;
        glGetShaderInfoLog(m_unk_10, logSize, &written, log.get());
        int type;
        glGetShaderiv(m_unk_10, GL_SHADER_TYPE, &type);
        os::Printer::logf(ELOGL_3, "GLSL %s shader failed to compile\n%s", type == GL_VERTEX_SHADER ? "vertex" : "fargment", log.get());
        return false;
    }

    if (logSize > 1) {
        int written;
        core::SScopedProcessArray<char> log(logSize);
        glGetProgramInfoLog(m_unk_10, logSize, &written, log.get());
        int type;
        glGetShaderiv(m_unk_10, GL_SHADER_TYPE, &type);
        if (strstr(log.get(), "WARNING"))
            os::Printer::logf(ELOGL_2, "GLSL %s shader program have warnings\n%s", type == GL_VERTEX_SHADER ? "vertex" : "fargment", log.get());
    }
    m_unk_14 = true;
    return true;
}
}
}

namespace glitch {
namespace video {
CGLSLShaderCode::~CGLSLShaderCode()
{
    glDeleteShader(m_unk_10);
}
}
}

namespace glitch {
namespace video {
void CGLSLShaderCode::createShader(int type, const char **sources, int count)
{
    if (!m_unk_10)
        m_unk_10 = glCreateShader(type);
    glShaderSource(m_unk_10, count, sources, 0);
}
}
}

namespace glitch {
namespace video {
void CGLSLShaderCode::deserializeAttributes(io::IAttributes *attributes)
{
}
}
}

namespace glitch {
namespace video {
void CGLSLShaderCode::serializeAttributes(io::IAttributes *attributes) const
{
}
}
}

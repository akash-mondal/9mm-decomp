// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "glitch/video/CGLSLShaderManager.h"
#include "glitch/IDevice.h"
#include "glitch/core/SScopedProcessArray.h"
#include "glitch/io/IFileSystem.h"
#include "glitch/io/IReadFile.h"
#include "glitch/os/Printer.h"
#include "glitch/video/CGLSLShader.h"
#include "glitch/video/CGLSLShaderCode.h"
#include "glitch/video/CGLSLShaderHandler.h"
#include "glitch/video/CProgrammableGLDriver.h"
#include "glitch/video/IVideoDriver.h"
#include "functions.h"
#include "globals.h"
#include <iostream>

namespace glitch { namespace video {
namespace {

const unsigned int OPTION_USE_HIGHP = 0x400;
const unsigned int OPTION_USE_BIAS = 0x800;
const unsigned int OPTION_FORCE_USE_BIAS = 0x1000;

const E_SHADER_TYPE VERTEX_SHADER = static_cast<E_SHADER_TYPE>(4);
const E_SHADER_TYPE FRAGMENT_SHADER = static_cast<E_SHADER_TYPE>(14);

typedef CProgrammableGLDriver<CGLSLShaderHandler> Driver;

}

CGLSLShaderManager::CGLSLShaderManager()
{
}

boost::intrusive_ptr<IShader> CGLSLShaderManager::createShader(const char *name, const char *vertexFileName, const char *vertexDefines,
                                                               const char *fragmentFileName, const char *fragmentDefines,
                                                               io::IReadFile *vertexFile, io::IReadFile *fragmentFile)
{
    const unsigned short id = getId(name);
    if (id != 0xffff) {
        return get(id);
    }
    boost::intrusive_ptr<CGLSLShaderCode> vertexCode = createShaderCode(vertexFileName, VERTEX_SHADER, vertexDefines, vertexFile);
    if (!vertexCode) {
        return 0;
    }
    boost::intrusive_ptr<CGLSLShaderCode> fragmentCode = createShaderCode(fragmentFileName, FRAGMENT_SHADER, fragmentDefines, fragmentFile);
    if (!fragmentCode) {
        return 0;
    }
    return createShaderInternal(name, vertexCode, fragmentCode);
}

boost::intrusive_ptr<CGLSLShaderCode> CGLSLShaderManager::createShaderCode(const char *fileName, E_SHADER_TYPE type, const char *defines, io::IReadFile *file)
{
    if (m_unk_6C == -1) {
        initAdditionalConfig("glsl.config");
    }
    core::SScopedProcessArray<char> codeName(makeShaderCodeName(fileName, 0, defines, 0));
    if (boost::intrusive_ptr<IShaderCode> existing = getShaderCode(codeName.get())) {
        return static_cast<CGLSLShaderCode *>(existing.get());
    }

    boost::intrusive_ptr<io::IFileSystem> fileSystem = m_videoDriver->m_device->m_fileSystem;
    io::IReadFile *source = file;
    if (!source) {
        source = fileSystem->createAndOpenFile(fileName);
        if (!source) {
            return 0;
        }
    }
    const int size = source->getSize();
    core::SScopedProcessArray<char> text(static_cast<char *>(core::allocProcessBuffer(source->getSize() + 1)));
    if (size != source->read(text.get(), size)) {
        os::Printer::logf(ELOGL_3, "error reading %s", fileName);
        return 0;
    }
    text.get()[size] = 0;
    if (source != file) {
        source->drop();
    }

    const char *lines[9] = {
        "#ifndef lowp\n#define lowp\n#endif\n#ifndef mediump\n#define mediump\n#endif\n#ifndef highp\n#define highp\n#endif\n#ifndef GL_ES\n#    define GL_ES 0\n#endif\n",
        m_videoDriver->getOption(OPTION_USE_HIGHP) ? "#define GLITCH_USE_HIGHP\n" : "",
        m_videoDriver->getOption(OPTION_USE_BIAS) ? "#define GLITCH_USE_BIAS\n" : "",
        m_videoDriver->getOption(OPTION_FORCE_USE_BIAS) ? "#define GLITCH_FORCE_USE_BIAS\n" : "",
        m_unk_68 ? m_unk_68 : "",
        defines ? defines : "",
        "\n",
        text.get()
    };
    boost::intrusive_ptr<CGLSLShaderCode> code = new CGLSLShaderCode(codeName.get(), lines, type, static_cast<Driver *>(m_videoDriver), true);
    if (!code->isCompiled()) {
        return 0;
    }
    return code;
}

boost::intrusive_ptr<CGLSLShader> CGLSLShaderManager::createEmptyShader(const char *)
{
    return new CGLSLShader(static_cast<Driver *>(m_videoDriver));
}

CGLSLShaderManager::~CGLSLShaderManager()
{
}

boost::intrusive_ptr<IShader> CGLSLShaderManager::createShaderInternal(const char *name, boost::intrusive_ptr<CGLSLShaderCode> vertexCode,
                                                                       boost::intrusive_ptr<CGLSLShaderCode> fragmentCode)
{
    const int id = m_firstFree;
    boost::intrusive_ptr<IShader> shader(new CGLSLShader(static_cast<unsigned short>(id), name, vertexCode, fragmentCode, static_cast<Driver *>(m_videoDriver), true));
    if (shader->m_unk_2C == 0xffff || !shader->m_unk_2A) {
        return 0;
    }
    addShader(shader);
    return shader;
}

} }

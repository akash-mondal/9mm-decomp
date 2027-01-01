// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "glitch/video/CGLSLShader.h"
#include "glitch/core/SScopedProcessArray.h"
#include "glitch/core/SSharedString.h"
#include "glitch/io/IAttributes.h"
#include "glitch/os/Printer.h"
#include "glitch/ps/PSHalf.h"
#include "functions.h"
#include "globals.h"
#include <cstring>
#include <new>

extern "C" {

unsigned int glCreateProgram();
void glDeleteProgram(unsigned int);
void glAttachShader(unsigned int, unsigned int);
void glLinkProgram(unsigned int);
void glGetProgramiv(unsigned int, unsigned int, int *);
void glGetProgramInfoLog(unsigned int, int, int *, char *);
void glGetActiveAttrib(unsigned int, unsigned int, int, int *, int *, unsigned int *, char *);
void glGetActiveUniform(unsigned int, unsigned int, int, int *, int *, unsigned int *, char *);
int glGetAttribLocation(unsigned int, const char *);
int glGetUniformLocation(unsigned int, const char *);
}

namespace glitch { namespace video {

enum {
    GL_INT = 0x1404,
    GL_FLOAT = 0x1406,
    GL_FLOAT_VEC2 = 0x8b50,
    GL_FLOAT_VEC3 = 0x8b51,
    GL_FLOAT_VEC4 = 0x8b52,
    GL_INT_VEC2 = 0x8b53,
    GL_INT_VEC3 = 0x8b54,
    GL_INT_VEC4 = 0x8b55,
    GL_BOOL = 0x8b56,
    GL_BOOL_VEC2 = 0x8b57,
    GL_BOOL_VEC3 = 0x8b58,
    GL_BOOL_VEC4 = 0x8b59,
    GL_FLOAT_MAT2 = 0x8b5a,
    GL_FLOAT_MAT3 = 0x8b5b,
    GL_FLOAT_MAT4 = 0x8b5c,
    GL_SAMPLER_2D = 0x8b5e,
    GL_SAMPLER_3D = 0x8b5f,
    GL_SAMPLER_CUBE = 0x8b60,
    GL_SAMPLER_2D_RECT = 0x8b63,
    GL_LINK_STATUS = 0x8b82,
    GL_INFO_LOG_LENGTH = 0x8b84,
    GL_ACTIVE_UNIFORMS = 0x8b86,
    GL_ACTIVE_UNIFORM_MAX_LENGTH = 0x8b87,
    GL_ACTIVE_ATTRIBUTES = 0x8b89,
    GL_ACTIVE_ATTRIBUTE_MAX_LENGTH = 0x8b8a
};

static inline E_SHADER_PARAMETER_VALUE_TYPE getParameterValueType(unsigned int glType)
{
    switch (glType) {
    case GL_INT:
    case GL_BOOL:
        return ESPVT_INT;
    case GL_INT_VEC2:
    case GL_BOOL_VEC2:
        return ESPVT_INT2;
    case GL_INT_VEC3:
    case GL_BOOL_VEC3:
        return ESPVT_INT3;
    case GL_INT_VEC4:
    case GL_BOOL_VEC4:
        return ESPVT_INT4;
    case GL_FLOAT:
        return ESPVT_FLOAT;
    case GL_FLOAT_VEC2:
        return ESPVT_FLOAT2;
    case GL_FLOAT_VEC3:
        return ESPVT_FLOAT3;
    case GL_FLOAT_VEC4:
        return ESPVT_FLOAT4;
    case GL_FLOAT_MAT2:
        return ESPVT_FLOAT2X2;
    case GL_FLOAT_MAT3:
        return ESPVT_FLOAT3X3;
    case GL_FLOAT_MAT4:
        return ESPVT_FLOAT4X4;
    case GL_SAMPLER_2D:
        return ESPVT_SAMPLER2_D;
    case GL_SAMPLER_3D:
        return ESPVT_SAMPLER3_D;
    case GL_SAMPLER_CUBE:
        return ESPVT_SAMPLER_CUBE;
    case GL_SAMPLER_2D_RECT:
        return ESPVT_SAMPLER_RECT;
    default:
        return ESPVT_255;
    }
}

CGLSLShader::CGLSLShader(unsigned short id, const char *name, const boost::intrusive_ptr<CGLSLShaderCode> &vertexCode, const boost::intrusive_ptr<CGLSLShaderCode> &fragmentCode,
                         CProgrammableGLDriver<CGLSLShaderHandler> *driver, bool link)
    : IShader(id, name, driver), m_unk_30(vertexCode), m_unk_34(fragmentCode), m_unk_38(0), m_unk_3C(false)
{
    m_unk_38 = glCreateProgram();
    glAttachShader(m_unk_38, m_unk_30->m_unk_10);
    glAttachShader(m_unk_38, m_unk_34->m_unk_10);
    if (link && !linkProgram()) {
        glDeleteProgram(m_unk_38);
        m_unk_38 = 0;
    }
}

CGLSLShader::CGLSLShader(CProgrammableGLDriver<CGLSLShaderHandler> *driver)
    : IShader(0, "", driver), m_unk_38(0), m_unk_3C(false)
{
}

void CGLSLShader::releaseDriverSpecificResources()
{
    if (m_unk_38) {
        glDeleteProgram(m_unk_38);
        m_unk_38 = 0;
    }
    releaseShaderCode();
}

void CGLSLShader::releaseShaderCode()
{
    m_unk_30 = 0;
    m_unk_34 = 0;
}

CGLSLShader::~CGLSLShader()
{
    if (m_unk_38) {
        glDeleteProgram(m_unk_38);
        m_unk_38 = 0;
    }
    deleteInfo();
}

bool CGLSLShader::linkProgram()
{
    glLinkProgram(m_unk_38);

    int linked = 0;
    glGetProgramiv(m_unk_38, GL_LINK_STATUS, &linked);
    if (!linked) {
        int logSize = 0;
        glGetProgramiv(m_unk_38, GL_INFO_LOG_LENGTH, &logSize);
        core::SScopedProcessArray<char> log(logSize);
        int written;
        glGetProgramInfoLog(m_unk_38, logSize, &written, log.get());
        os::Printer::logf(ELOGL_3, "%s : GLSL shader program failed to link\n%s", m_name.c_str(), log.get());
        m_unk_2A = false;
        return false;
    }

    {
    {
        int logSize = 0;
        glGetProgramiv(m_unk_38, GL_INFO_LOG_LENGTH, &logSize);
        if (logSize > 1) {
            core::SScopedProcessArray<char> log(logSize);
            int written;
            glGetProgramInfoLog(m_unk_38, logSize, &written, log.get());
            if (strstr(log.get(), "WARNING"))
                os::Printer::logf(ELOGL_2, "%s : GLSL shader program has warnings\n%s", m_name.c_str(), log.get());
        }
    }
    }

    int attributeCount = 0;
    glGetProgramiv(m_unk_38, GL_ACTIVE_ATTRIBUTES, &attributeCount);
    int uniformCount = 0;
    glGetProgramiv(m_unk_38, GL_ACTIVE_UNIFORMS, &uniformCount);
    deleteInfo();

    int attributeNameSize = 0;
    glGetProgramiv(m_unk_38, GL_ACTIVE_ATTRIBUTE_MAX_LENGTH, &attributeNameSize);
    if (uniformCount > 0 && attributeNameSize == 0) {
        os::Printer::log(m_name.c_str(), "failed to find attribute information", ELOGL_3);
        return false;
    }
    int uniformNameSize = 0;
    glGetProgramiv(m_unk_38, GL_ACTIVE_UNIFORM_MAX_LENGTH, &uniformNameSize);
    if (uniformNameSize == 0) {
        os::Printer::log(m_name.c_str(), "failed to find uniform information", ELOGL_3);
        return false;
    }

    // attributes and parameters share one block
    char *block = new char[uniformCount * sizeof(SShaderParameterDef) + attributeCount * sizeof(SShaderVertexAttributeDef)];
    const int attributesSize = attributeCount * sizeof(SShaderVertexAttributeDef);
    m_unk_28 = attributeCount;
    m_unk_10 = reinterpret_cast<SShaderVertexAttributeDef *>(block);

    core::SScopedProcessArray<char> name(attributeNameSize + 1);
    for (int i = 0; i < attributeCount; ++i) {
        int size;
        unsigned int glType;
        glGetActiveAttrib(m_unk_38, i, attributeNameSize, 0, &size, &glType, name.get());
        const int type = guessShaderVertexAttribute(name.get());
        if (type <= EVA_SKIN_INDICES) {
            const int location = glGetAttribLocation(m_unk_38, name.get());
            new (&m_unk_10[i]) SShaderVertexAttributeDef(name.get(), type, location);
        }
        m_unk_24 |= 1 << type;
    }
    name.reset();

    if (uniformCount) {
        SShaderParameterDef *parameters = reinterpret_cast<SShaderParameterDef *>(block + attributesSize);
        m_parameterLists[0].m_parameters = parameters;
        m_parameterLists[0].m_count = uniformCount;
        name.reset(uniformNameSize + 1);
        m_unk_29 = 0xff;

        SShaderParameterDef *parameter = parameters;
        for (int i = 0; i < uniformCount; ++i, ++parameter) {
            int size;
            unsigned int glType;
            glGetActiveUniform(m_unk_38, i, uniformNameSize, 0, &size, &glType, name.get());
            E_SHADER_PARAMETER_VALUE_TYPE valueType = ESPVT_255;
            switch (glType) {
            case 0x8b52: valueType = static_cast<E_SHADER_PARAMETER_VALUE_TYPE>(8); break;
            case 0x1406: valueType = static_cast<E_SHADER_PARAMETER_VALUE_TYPE>(5); break;
            case 0x8b50: valueType = static_cast<E_SHADER_PARAMETER_VALUE_TYPE>(6); break;
            case 0x8b5c: valueType = static_cast<E_SHADER_PARAMETER_VALUE_TYPE>(11); break;
            case 0x8b5a: valueType = static_cast<E_SHADER_PARAMETER_VALUE_TYPE>(9); break;
            case 0x8b5f: valueType = static_cast<E_SHADER_PARAMETER_VALUE_TYPE>(13); break;
            case 0x8b60: valueType = static_cast<E_SHADER_PARAMETER_VALUE_TYPE>(14); break;
            case 0x8b51: valueType = static_cast<E_SHADER_PARAMETER_VALUE_TYPE>(7); break;
            case 0x8b5b: valueType = static_cast<E_SHADER_PARAMETER_VALUE_TYPE>(10); break;
            case 0x8b5e: valueType = static_cast<E_SHADER_PARAMETER_VALUE_TYPE>(12); break;
            case 0x8b63: valueType = static_cast<E_SHADER_PARAMETER_VALUE_TYPE>(15); break;
            case 0x8b56: case 0x1404: valueType = static_cast<E_SHADER_PARAMETER_VALUE_TYPE>(1); break;
            case 0x8b57: case 0x8b53: valueType = static_cast<E_SHADER_PARAMETER_VALUE_TYPE>(2); break;
            case 0x8b58: case 0x8b54: valueType = static_cast<E_SHADER_PARAMETER_VALUE_TYPE>(3); break;
            case 0x8b59: case 0x8b55: valueType = static_cast<E_SHADER_PARAMETER_VALUE_TYPE>(4); break;
            }

            E_SHADER_PARAMETER_TYPE type = guessShaderParameterType(name.get());
            if (type == ESPT_255)
                type = valueType >= ESPVT_SAMPLER2_D && valueType <= ESPVT_SAMPLER_RECT ? ESPT_TEXTURE : ESPT_CONSTANT;

            new (parameter) SShaderParameterDef(name.get(), type, valueType, guessSubIdFromName(name.get(), type), size, glGetUniformLocation(m_unk_38, name.get()));

            if (type >= ESPT_LIGHT_POSITION && type <= ESPT_LIGHT_CONE_ANGLES && parameter->m_subID < m_unk_29)
                m_unk_29 = parameter->m_subID;
        }
        m_unk_3C = true;
        m_parameterLists[0].m_automaticCount = sortParameters(parameters, uniformCount);
    }
    return true;
}

void CGLSLShader::deleteInfo()
{
    SShaderVertexAttributeDef *attributes = m_unk_10;
    if (!attributes) {
        return;
    }

    for (SShaderVertexAttributeDef *def = attributes, *end = attributes + m_unk_28; def != end; ++def) {
        def->~SShaderVertexAttributeDef();
    }
    SShaderParameterDef *parameters_ = m_parameterLists[0].m_parameters;
    SShaderParameterDef *parameters = parameters_;
    for (SShaderParameterDef *def = parameters, *end = parameters + m_parameterLists[0].m_count; def != end; ++def) {
        def->~SShaderParameterDef();
    }
    delete[] reinterpret_cast<char *>(m_unk_10);
    m_parameterLists[0].m_count = 0;
    m_parameterLists[0].m_automaticCount = 0;
    m_parameterLists[0].m_parameters = 0;
}


void CGLSLShader::deserializeAttributes(io::IAttributes *attributes)
{
}

void CGLSLShader::serializeAttributes(io::IAttributes *attributes) const
{
}

}}

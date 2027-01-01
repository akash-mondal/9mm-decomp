// glitch/video/COpenGLNoFixedPipelineDriver.cpp
#include "glitch/ps/PSConstants.h"
#include "glitch/video/COpenGLNoFixedPipelineDriver.h"
#include "glitch/IDevice.h"
#include "glitch/core/SScopedProcessArray.h"
#include "glitch/core/vector4d.h"
#include "glitch/os/Printer.h"
#include "glitch/os/Timer.h"
#include "glitch/video/CGLSLShader.h"
#include "glitch/video/CGLSLShaderManager.h"
#include "glitch/video/CGlobalMaterialParameterManager.h"
#include "glitch/video/CImage.h"
#include "glitch/video/CLight.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/CMaterialRenderer.h"
#include "glitch/video/CPrimitiveStream.h"
#include "glitch/video/CTextureManager.h"
#include "glitch/video/CVertexAttributeMap.h"
#include "glitch/video/CVertexStreams.h"
#include "glitch/video/SColorf.h"
#include "glitch/video/SScopedDriverOrientation.h"
#include "glitch/video/SShaderParameterBinding.h"
#include "glitch/video/SShaderParameterDef.h"
#include "glitch/video/SShaderVertexAttributeDef.h"
#include "glitch/video/STextureDesc.h"
#include "glitch/video/detail/IMaterialParameters.h"
#include "glitch/video/detail/SMapBufferBase.h"
#include "glitch/video/detail/driver/SRenderState.h"
#include "glitch/video/detail/renderpass/SRenderState.h"
#include "glitch/video/pixel_format/detail.h"
#include <algorithm>
#include <ctype.h>
#include <stdio.h>
#include <string.h>

template<typename T, typename U> inline bool isLess(T a, U b) { return a < b; }

template<typename T, typename U> inline bool isDifferent(T a, U b) { return a != b; }

enum {
    GL_FRONT = 0x0404, GL_BACK = 0x0405,
    GL_LINE_SMOOTH_STIPPLE_POLYGON = 0x0b41, // GL_POLYGON_SMOOTH
    GL_CULL_FACE = 0x0b44, GL_DEPTH_TEST = 0x0b71, GL_STENCIL_TEST = 0x0b90, GL_DITHER = 0x0bd0, GL_BLEND = 0x0be2, GL_SCISSOR_TEST = 0x0c11,
    GL_UNPACK_ROW_LENGTH = 0x0cf2, GL_UNPACK_ALIGNMENT = 0x0cf5, GL_PACK_ALIGNMENT = 0x0d05, GL_STENCIL_BITS = 0x0d57,
    GL_TEXTURE_2D = 0x0de1,
    GL_UNSIGNED_BYTE = 0x1401, GL_UNSIGNED_SHORT = 0x1403, GL_UNSIGNED_INT = 0x1405, GL_FLOAT = 0x1406, GL_HALF_FLOAT = 0x140b,
    GL_DEPTH_COMPONENT = 0x1902, GL_ALPHA = 0x1906, GL_RGB = 0x1907, GL_RGBA = 0x1908, GL_LUMINANCE = 0x1909, GL_LUMINANCE_ALPHA = 0x190a,
    GL_VENDOR = 0x1f00, GL_RENDERER = 0x1f01, GL_VERSION = 0x1f02, GL_EXTENSIONS = 0x1f03,
    GL_NEAREST_MIPMAP_NEAREST = 0x2700,
    GL_TEXTURE_MAG_FILTER = 0x2800, GL_TEXTURE_MIN_FILTER = 0x2801, GL_TEXTURE_WRAP_S = 0x2802, GL_TEXTURE_WRAP_T = 0x2803,
    GL_POLYGON_OFFSET_POINT = 0x2a01, GL_POLYGON_OFFSET_LINE = 0x2a02, GL_POLYGON_OFFSET_FILL = 0x8037,
    GL_DEPTH_BUFFER_BIT = 0x0100, GL_STENCIL_BUFFER_BIT = 0x0400, GL_COLOR_BUFFER_BIT = 0x4000,
    GL_UNSIGNED_SHORT_4_4_4_4 = 0x8033, GL_UNSIGNED_SHORT_5_5_5_1 = 0x8034, GL_UNSIGNED_INT_8_8_8_8 = 0x8035,
    GL_ALPHA8 = 0x803c, GL_LUMINANCE8 = 0x8040, GL_LUMINANCE16 = 0x8042, GL_RGBA4 = 0x8056, GL_RGB5_A1 = 0x8057, GL_RGBA8 = 0x8058, GL_RGB10_A2 = 0x8059,
    GL_TEXTURE_3D = 0x806f,
    GL_SAMPLE_ALPHA_TO_COVERAGE = 0x809e, GL_SAMPLE_COVERAGE = 0x80a0,
    GL_BGR = 0x80e0, GL_BGRA = 0x80e1,
    GL_TEXTURE_MIN_LOD = 0x813a, GL_TEXTURE_MAX_LOD = 0x813b,
    GL_DEPTH_COMPONENT16 = 0x81a5, GL_DEPTH_COMPONENT24 = 0x81a6, GL_DEPTH_COMPONENT32 = 0x81a7,
    GL_UNSIGNED_SHORT_5_6_5 = 0x8363, GL_UNSIGNED_SHORT_4_4_4_4_REV = 0x8365, GL_UNSIGNED_SHORT_1_5_5_5_REV = 0x8366, GL_UNSIGNED_INT_2_10_10_10_REV = 0x8368,
    GL_COMPRESSED_RGB_S3TC_DXT1 = 0x83f0, GL_COMPRESSED_RGBA_S3TC_DXT1 = 0x83f1, GL_COMPRESSED_RGBA_S3TC_DXT3 = 0x83f2, GL_COMPRESSED_RGBA_S3TC_DXT5 = 0x83f3,
    GL_TEXTURE0 = 0x84c0, GL_DEPTH_STENCIL = 0x84f9, GL_UNSIGNED_INT_24_8 = 0x84fa,
    GL_TEXTURE_MAX_ANISOTROPY = 0x84fe, GL_MAX_TEXTURE_MAX_ANISOTROPY = 0x84ff,
    GL_TEXTURE_CUBE_MAP_POSITIVE_X = 0x8515,
    GL_RGBA32F = 0x8814, GL_RGB32F = 0x8815, GL_RGBA16F = 0x881a, GL_RGB16F = 0x881b,
    GL_TEXTURE_COMPARE_MODE = 0x884c, GL_TEXTURE_COMPARE_FUNC = 0x884d, GL_COMPARE_R_TO_TEXTURE = 0x884e,
    GL_MAX_VERTEX_ATTRIBS = 0x8869, GL_MAX_TEXTURE_IMAGE_UNITS = 0x8872,
    GL_ARRAY_BUFFER = 0x8892, GL_ELEMENT_ARRAY_BUFFER = 0x8893, GL_PIXEL_PACK_BUFFER = 0x88eb, GL_PIXEL_UNPACK_BUFFER = 0x88ec,
    GL_DEPTH24_STENCIL8 = 0x88f0,
    GL_FRAMEBUFFER_BINDING = 0x8ca6, GL_MAX_COLOR_ATTACHMENTS = 0x8cdf, GL_COLOR_ATTACHMENT0 = 0x8ce0, GL_DEPTH_ATTACHMENT = 0x8d00, GL_STENCIL_ATTACHMENT = 0x8d20,
    GL_FRAMEBUFFER_INCOMPLETE_ATTACHMENT = 0x8cd6, GL_FRAMEBUFFER_INCOMPLETE_MISSING_ATTACHMENT = 0x8cd7, GL_FRAMEBUFFER_INCOMPLETE_DIMENSIONS = 0x8cd9,
    GL_FRAMEBUFFER_INCOMPLETE_FORMATS = 0x8cda, GL_FRAMEBUFFER_INCOMPLETE_DRAW_BUFFER = 0x8cdb, GL_FRAMEBUFFER_INCOMPLETE_READ_BUFFER = 0x8cdc, GL_FRAMEBUFFER_UNSUPPORTED = 0x8cdd,
    GL_FRAMEBUFFER = 0x8d40, GL_RENDERBUFFER = 0x8d41, GL_STENCIL_INDEX1 = 0x8d46, GL_STENCIL_INDEX4 = 0x8d47, GL_STENCIL_INDEX8 = 0x8d48
};

extern "C" {
void glActiveTextureARB(unsigned int);
void glBindBuffer(unsigned int, unsigned int);
void glBindFramebufferEXT(unsigned int, unsigned int);
void glBindRenderbufferEXT(unsigned int, unsigned int);
void glBindTexture(unsigned int, unsigned int);
void glBlendColor(float, float, float, float);
void glBlendEquation(unsigned int);
void glBlendFunc(unsigned int, unsigned int);
void glBufferData(unsigned int, long, const void *, unsigned int);
void glBufferSubData(unsigned int, long, long, const void *);
unsigned int glCheckFramebufferStatusEXT(unsigned int);
void glClear(unsigned int);
void glClearColor(float, float, float, float);
void glClearDepth(double);
void glClearStencil(int);
void glColorMask(unsigned char, unsigned char, unsigned char, unsigned char);
void glCompressedTexImage2D(unsigned int, int, unsigned int, int, int, int, int, const void *);
void glCompressedTexImage3D(unsigned int, int, unsigned int, int, int, int, int, int, const void *);
void glCompressedTexSubImage2D(unsigned int, int, int, int, int, int, unsigned int, int, const void *);
void glCompressedTexSubImage3D(unsigned int, int, int, int, int, int, int, int, unsigned int, int, const void *);
void glCopyTexSubImage2D(unsigned int, int, int, int, int, int, int, int);
void glCullFace(unsigned int);
void glDeleteBuffers(int, const unsigned int *);
void glDeleteFramebuffersEXT(int, const unsigned int *);
void glDeleteRenderbuffersEXT(int, const unsigned int *);
void glDeleteTextures(int, const unsigned int *);
void glDepthFunc(unsigned int);
void glDepthMask(unsigned char);
void glDepthRange(double, double);
void glDisable(unsigned int);
void glDisableVertexAttribArray(unsigned int);
void glDrawArrays(unsigned int, int, int);
void glDrawBuffers(int, const unsigned int *);
void glDrawElements(unsigned int, int, unsigned int, const void *);
void glEnable(unsigned int);
void glEnableVertexAttribArray(unsigned int);
void glFlush();
void glFramebufferRenderbuffer(unsigned int, unsigned int, unsigned int, unsigned int);
void glFramebufferTexture2DEXT(unsigned int, unsigned int, unsigned int, unsigned int, int);
void glFrontFace(unsigned int);
void glGenBuffers(int, unsigned int *);
void glGenFramebuffersEXT(int, unsigned int *);
void glGenRenderbuffersEXT(int, unsigned int *);
void glGenTextures(int, unsigned int *);
void glGenerateMipmapEXT(unsigned int);
unsigned int glGetError();
void glGetFloatv(unsigned int, float *);
void glGetIntegerv(unsigned int, int *);
const unsigned char *glGetString(unsigned int);
void glLineWidth(float);
void *glMapBuffer(unsigned int, unsigned int);
void glPixelStorei(unsigned int, int);
void glPointSize(float);
void glPolygonMode(unsigned int, unsigned int);
void glPolygonOffset(float, float);
void glReadPixels(int, int, int, int, unsigned int, unsigned int, void *);
void glRenderbufferStorageEXT(unsigned int, unsigned int, int, int);
void glSampleCoverage(float, unsigned char);
void glScissor(int, int, int, int);
void glStencilFunc(unsigned int, int, unsigned int);
void glStencilMask(unsigned int);
void glStencilOp(unsigned int, unsigned int, unsigned int);
void glTexImage2D(unsigned int, int, int, int, int, int, unsigned int, unsigned int, const void *);
void glTexImage3D(unsigned int, int, int, int, int, int, int, unsigned int, unsigned int, const void *);
void glTexParameterf(unsigned int, unsigned int, float);
void glTexParameteri(unsigned int, unsigned int, int);
void glTexSubImage2D(unsigned int, int, int, int, int, int, unsigned int, unsigned int, const void *);
void glTexSubImage3D(unsigned int, int, int, int, int, int, int, int, unsigned int, unsigned int, const void *);
void glUniform1f(int, float);
void glUniform1i(int, int);
void glUniform1fv(int, int, const float *);
void glUniform2fv(int, int, const float *);
void glUniform3fv(int, int, const float *);
void glUniform4fv(int, int, const float *);
void glUniform1iv(int, int, const int *);
void glUniform2iv(int, int, const int *);
void glUniform3iv(int, int, const int *);
void glUniform4iv(int, int, const int *);
void glUniformMatrix4fv(int, int, unsigned char, const float *);
unsigned char glUnmapBuffer(unsigned int);
void glUseProgram(unsigned int);
void glVertexAttrib4f(unsigned int, float, float, float, float);
void glVertexAttribPointer(unsigned int, int, unsigned int, unsigned char, int, const void *);
void glViewport(int, int, int, int);
}

namespace glitch { namespace core {
extern matrix4 IdentityMatrix;

template<typename T> inline CMatrix4<T>::CMatrix4(typename CMatrix4<T>::eConstructor constructor) : definitelyIdentityMatrix(false)
{
    switch (constructor) {
    case EM4CONST_NOTHING:
    case EM4CONST_COPY:
        break;
    default:
        makeIdentity();
        break;
    }
}
}}

namespace glitch { namespace video {

const char *const *getStringsInternal(E_TEXTURE_TYPE *);
const char *const *getStringsInternal(E_TEXTURE_LAYOUT *);
const char *const *getStringsInternal(E_PIXEL_FORMAT *);
unsigned char *makeDefaultAttributeMap(const CVertexStreams *, unsigned char *);

namespace pixel_format {
int computePitch(E_PIXEL_FORMAT, unsigned int);
}

namespace {

const unsigned int BlendEquationMap[] = { 0x8006, 0x800a, 0x800b, 0x8007, 0x8008 };
const unsigned int BlendFactorMap[] = {
    0, 1, 0x0300, 0x0301, 0x0302, 0x0303, 0x0306, 0x0307, 0x0304, 0x0305, 0x8001, 0x8002, 0x8003, 0x8004, 0x0308
};
const unsigned int FaceCullingMap[] = { GL_BACK, GL_FRONT, 0x0408 };
const unsigned int CompareFuncMap[] = { 0x0200, 0x0201, 0x0202, 0x0203, 0x0204, 0x0205, 0x0206, 0x0207 };
const unsigned int StencilOpMap[] = { 0x1e00, 0, 0x1e01, 0x1e02, 0x8507, 0x1e03, 0x8508, 0x150a };
const unsigned int FaceWindingMap[] = { 0x0901, 0x0900 };
const unsigned int PolygonModeMap[] = { 0x1b02, 0x1b01, 0x1b00 };
const unsigned int TextureTypeMap[] = { GL_TEXTURE_2D, GL_TEXTURE_3D, 0x8513, 0x84f5 };
const unsigned int TextureFilterMap[] = { 0x2600, 0x2601, 0x2700, 0x2701, 0x2702, 0x2703 };
const unsigned int TextureWrapModeMap[] = { 0x2901, 0x2900, 0x812f, 0x812d, 0x8370 };
const unsigned int BufferUsageMap[] = { 0x88e4, 0x88e8, 0x88e0, 0, 0 };
const unsigned int BufferTypeMap[] = { GL_ARRAY_BUFFER, GL_ELEMENT_ARRAY_BUFFER, GL_PIXEL_PACK_BUFFER, GL_PIXEL_UNPACK_BUFFER, 0 };
const unsigned int IndexTypeMap[] = { GL_UNSIGNED_BYTE, GL_UNSIGNED_SHORT, GL_UNSIGNED_INT };
const unsigned int PrimitiveTypeMap[] = { 0, 3, 2, 1, 5, 6, 4, 8, 7 };
const unsigned int BufferAccessMap[] = { 0x88b8, 0, 0x88b9, 0x88ba, 0, 0 };
const unsigned int VertexAttributeTypeMap[] = { 0x1400, GL_UNSIGNED_BYTE, 0x1402, GL_UNSIGNED_SHORT, 0x1404, GL_UNSIGNED_INT, GL_FLOAT };
const float DefaultAttributeValue[][4] = {
    { 0, 0, 0, 1 }, { 0, 0, 0, 1 }, { 0, 0, 0, 1 }, { 0, 0, 0, 1 }, { 0, 0, 0, 1 }, { 0, 0, 0, 1 },
    { 0, 0, 0, 1 }, { 0, 0, 0, 1 }, { 0, 0, 0, 1 }, { 0, 0, 0, 1 }, { 0, 0, 0, 1 }, { 0, 0, 0, 1 },
    { 0, 0, 0, 1 }, { 0, 0, 0, 1 }, { 0, 0, 0, 1 }, { 0, 0, 0, 1 }, { 0, 0, 0, 1 }, { 0, 0, 1, 1 },
    { 1, 1, 1, 1 }, { 1, 1, 1, 1 }, { 1, 0, 0, 1 }, { 1, 0, 0, 1 }, { 1, 0, 0, 1 }, { 1, 0, 0, 1 },
    { 0, 1, 0, 1 }, { 0, 1, 0, 1 }, { 0, 1, 0, 1 }, { 0, 1, 0, 1 }, { 0, 0, 0, 1 }, { 0, 0, 0, 1 }
};

const E_PIXEL_FORMAT UnknownPixelFormat = EPF_36;

// IVideoDriver::m_unk_74
enum E_DRIVER_FEATURE {
    EDF_TEXTURE = 0x1,
    EDF_MULTI_TEXTURE = 0x2,
    EDF_MIPMAP_GENERATION = 0x4,
    EDF_TEXTURE_NON_POWER_OF_TWO = 0x20,
    EDF_CUBE_MAP_THIRD_WRAP = 0x80,
    EDF_TEXTURE_RECTANGLE = 0x200,
    EDF_RENDER_TO_TEXTURE = 0x800,
    EDF_TEXTURE_ANISOTROPY = 0x20000,
    EDF_BLEND_EQUATION = 0x40000,
    EDF_DRAW_BUFFERS = 0x800000
};

// ITexture::m_unk_2B
enum E_TEXTURE_FLAG {
    ETF_GENERATE_MIPMAPS = 0x02,
    ETF_BOUND = 0x08,
    ETF_ERROR = 0x10,
    ETF_MAPPED = 0x20
};

// ITexture::m_unk_2C
enum E_TEXTURE_DIRTY_FLAG {
    ETDF_DATA = 0x0001,
    ETDF_MIPMAPS = 0x0002,
    ETDF_MIN_FILTER = 0x0004,
    ETDF_MAG_FILTER = 0x0008,
    ETDF_WRAP_U = 0x0010,
    ETDF_WRAP_V = 0x0020,
    ETDF_WRAP_W = 0x0040,
    ETDF_ANISOTROPY = 0x0080,
    ETDF_LOD_BIAS = 0x0100,
    ETDF_MIN_LOD = 0x0200,
    ETDF_MAX_LOD = 0x0400,
    ETDF_COMPARE_MODE = 0x0800,
    ETDF_COMPARE_FUNC = 0x1000,
    ETDF_PARAMETERS = 0x1ffc
};

// IBuffer::m_unk_12
enum E_BUFFER_FLAG {
    EBF_OWNS_DATA = 0x01,
    EBF_DIRTY = 0x02,
    EBF_BOUND = 0x08,
    EBF_ERROR = 0x10,
    EBF_MAPPED = 0x20
};

enum { SystemMemoryUsage = 4 };

enum { DRIVER_TYPE = 0x78, MAX_CLIP_PLANES = 6 };

// the matrices of CProgrammableGLDriver::m_unk_864
enum E_DERIVED_MATRIX {
    WorldView,
    WorldViewProjection,
    WorldInverse,
    ViewInverse,
    ViewProjectionInverse,
    WorldViewInverse,
    WorldViewProjectionInverse,
    WorldInverseTranspose,
    ViewInverseTranspose,
    ViewProjectionInverseTranspose,
    WorldViewInverseTranspose,
    WorldViewProjectionInverseTranspose,
    WorldTranspose,
    ViewTranspose,
    WorldViewTranspose,
    WorldViewProjectionTranspose,
    ProjectionInverse,
    ProjectionTranspose,
    ProjectionInverseTranspose
};

// masks of the derived matrices that change with each of the three
enum {
    ViewDependentMatrices = 0xef7b,
    WorldDependentMatrices = 0xdce7,
    ProjectionDependentMatrices = 0x78a52
};

// SShaderParameterDef::m_type; the names in E_SHADER_PARAMETER_TYPE are shifted by one from 32 on
enum E_UNIFORM_TYPE {
    LightPosition = 0x12,
    LightDirection = 0x13,
    LightAttenuation = 0x14,
    LightAmbientColor = 0x15,
    LightDiffuseColor = 0x16,
    LightSpecularColor = 0x17,
    LightFalloff = 0x18,
    LightOuterConeAngle = 0x19,
    TextureLodBias = 0x20,
    PointSize = 0x21,
    WorldMatrix = 0x22,
    ViewMatrix = 0x23,
    ProjectionMatrix = 0x24,
    FirstDerivedMatrix = 0x25,
    DepthRange = 0x38,
    EyePosition = 0x39,
    Viewport = 0x3a,
    ViewportSize = 0x3b,
    InverseViewportSize = 0x3c,
    Time = 0x3d
};

// all vertex attributes except position and point size
const unsigned int NormalizedAttributes = 0xdffffffe;


// the four channels of a colour as OpenGL wants them
struct SChannels {
    SChannels(const SColor &color)
    {
        m_red = color.Red * (1.0f / 255.0f);
        m_green = color.Green * (1.0f / 255.0f);
        m_blue = color.Blue * (1.0f / 255.0f);
        m_alpha = color.Alpha * (1.0f / 255.0f);
    }

    const float *getValues() const { return &m_red; }

    float m_red;
    float m_green;
    float m_blue;
    float m_alpha;
};

inline void setGLBlendColor(const float *channels)
{
    glBlendColor(channels[0], channels[1], channels[2], channels[3]);
}

inline bool isChanged(bool a, bool b) { return a != b; }

void setGLEnable(unsigned int capability, bool enable)
{
    if (enable)
        glEnable(capability);
    else
        glDisable(capability);
}

// four small values that are kept and compared as one word
inline unsigned int &packed(bool &first)
{
    return reinterpret_cast<unsigned int &>(first);
}

union SPackedBytes {
    SPackedBytes() {}
    SPackedBytes(unsigned int value) : m_value(value) {}
    unsigned int get(int index) const { return m_bytes[index]; }
    void set(int index, unsigned int value) { m_bytes[index] = value; }
    unsigned int m_value;
    unsigned char m_bytes[4];
};

inline unsigned int packBytes(unsigned char first, unsigned char second, unsigned char third, unsigned char fourth)
{
    SPackedBytes bytes;
    bytes.m_bytes[0] = first;
    bytes.m_bytes[1] = second;
    bytes.m_bytes[2] = third;
    bytes.m_bytes[3] = fourth;
    return bytes.m_value;
}

inline E_TEXTURE_TYPE getType(const ITexture *texture)
{
    return static_cast<E_TEXTURE_TYPE>(texture->m_unk_24 & 3);
}

inline E_PIXEL_FORMAT getPixelFormat(const ITexture *texture)
{
    return static_cast<E_PIXEL_FORMAT>((texture->m_unk_24 >> 4) & 0x3f);
}

inline unsigned int getMinFilter(const ITexture *texture)
{
    return (texture->m_unk_24 >> 12) & 7;
}

// only textures with several levels can use the filters between levels
inline int usesMipmaps(int filter)
{
    return filter > 1;
}

inline void setMinFilter(ITexture *texture, int filter)
{
    if (filter != static_cast<int>(getMinFilter(texture)) && (texture->m_unk_2A > 1 || !usesMipmaps(filter))) {
        texture->m_unk_24 = (texture->m_unk_24 & ~0x7000u) | (filter << 12);
        texture->m_unk_2C |= ETDF_MIN_FILTER;
    }
}

inline void setMaxLod(ITexture *texture, float lod)
{
    if (lod != texture->m_unk_3C) {
        texture->m_unk_3C = lod;
        texture->m_unk_2C |= ETDF_MAX_LOD;
    }
}

inline bool isCompressed(E_PIXEL_FORMAT format)
{
    return (pixel_format::detail::PFDTable[format].Flags & pixel_format::detail::EFF_COMPRESSED) != 0;
}

inline bool isPowerOfTwo(unsigned int value)
{
    return (value & (value - 1)) == 0;
}

inline const char *getName(E_PIXEL_FORMAT format)
{
    if (static_cast<unsigned short>(format) == UnknownPixelFormat)
        return "unknown";
    return getStringsInternal(static_cast<E_PIXEL_FORMAT *>(0))[format];
}

inline const char *getName(E_TEXTURE_TYPE type)
{
    if (static_cast<unsigned short>(type) == ETT_UNKNOWN)
        return "unknown";
    return getStringsInternal(static_cast<E_TEXTURE_TYPE *>(0))[type];
}

// the orientation only counts for the screen itself
inline E_ORIENTATION getTargetOrientation(const IVideoDriver *driver)
{
    return driver->m_unk_A0.size() <= 1 ? driver->m_unk_114 : EO_0;
}

}

inline void CCommonGLDriverBase::setActiveTexture(unsigned int unit)
{
    if (unit != m_commonState.m_unk_240) {
        glActiveTextureARB(GL_TEXTURE0 + unit);
        m_commonState.m_unk_240 = unit;
    }
}

namespace detail {

template<typename Driver> bool drawPrimitives(const CPrimitiveStream &stream, E_POLYGON_MODE, const unsigned char *indices)
{
    if (stream.m_buffer) {
        const unsigned char *first = indices + stream.m_unk_4;
        glEnable(GL_LINE_SMOOTH_STIPPLE_POLYGON);
        glDrawElements(PrimitiveTypeMap[stream.m_unk_16], stream.m_unk_8, IndexTypeMap[stream.m_unk_14], first);
    } else {
        glDrawArrays(PrimitiveTypeMap[stream.m_unk_16], stream.m_unk_C, stream.m_unk_8);
    }
    return true;
}

template<typename Driver> void applyDriverRenderState(const typename Driver::SRenderState &state, Driver *driver)
{
    driver->applyRenderStateScissor(state);
    driver->applyRenderStateNonGrouped(state);
}

inline bool hasFlag(unsigned int flags, unsigned int flag)
{
    return (flags & flag) != 0;
}

template<bool DisableUnused, typename State, typename Driver> void apply(const State &state, Driver *driver)
{
    if (state.m_unk_4 & 0x10000) {
        driver->applyRenderStateBlend(state);
    } else if (driver->m_blendEnable.m_unk_0) {
        glDisable(GL_BLEND);
        driver->m_blendEnable.m_unk_0 = false;
    }

    if (state.m_unk_4 & 0x20000) {
        driver->applyRenderStateCullFace(state);
    } else if (driver->m_blendEnable.m_unk_1) {
        glDisable(GL_CULL_FACE);
        driver->m_blendEnable.m_unk_1 = false;
    }

    if (state.m_unk_4 & 0x80000) {
        driver->applyRenderStateDepthTest(state);
    } else if (driver->m_blendEnable.m_unk_2) {
        glDisable(GL_DEPTH_TEST);
        driver->m_blendEnable.m_unk_2 = false;
    }

    if (hasFlag(state.m_unk_4, 0x200000) || hasFlag(state.m_unk_4, 0x400000) || hasFlag(state.m_unk_4, 0x800000))
        driver->applyRenderStatePolygonOffset(state);
    else if (packed(driver->m_blendEnable.m_unk_8))
        driver->disableRenderStatePolygonOffset();

    if (state.m_unk_4 & 0x2000000) {
        driver->applyRenderStateSampleCoverage(state);
    } else if (driver->m_blendEnable.m_unk_D) {
        glDisable(GL_SAMPLE_COVERAGE);
        driver->m_blendEnable.m_unk_D = false;
    }

    if (state.m_unk_4 & 0x8000000) {
        driver->applyRenderStateStencil(state);
    } else if (driver->m_blendEnable.m_unk_10) {
        glDisable(GL_STENCIL_TEST);
        driver->m_blendEnable.m_unk_10 = false;
    }

    driver->applyRenderStateNonGrouped(state);
}

template<typename Driver> void applyRenderStates(CMaterial *material, unsigned char technique, unsigned char pass, Driver *driver)
{
    static unsigned char lastTechnique;
    static unsigned char lastPass;

    CMaterialRenderer *renderer = material->m_unk_4.get();
    bool need = !driver->m_unk_C8 || renderer != driver->m_unk_C8->m_unk_4.get()
        || renderer->m_unk_18[technique].m_unk_4 > 1 || renderer->m_unk_18[technique].m_renderPass->m_unk_30;
    if (!need) {
        need = technique != lastTechnique || pass != lastPass;
    }
    if (need) {
        apply<true>(renderer->getRenderPass(technique, pass).getRenderState(), driver);
        renderer->m_unk_18[technique].m_renderPass->m_unk_30 = false;
    }
    lastPass = pass;
    lastTechnique = technique;
}

boost::intrusive_ptr<ITexture> getTextureParameter(const unsigned char *parameters, const SShaderParameterDef &def, const IVideoDriver *driver)
{
    boost::intrusive_ptr<ITexture> texture(*reinterpret_cast<ITexture *const *>(parameters + def.m_index));
    if (!texture || (texture->m_unk_2B & ETF_ERROR)) {
        texture = driver->m_textureManager->getPlaceHolder(texture ? CTextureManager::E_PLACE_HOLDER(1) : CTextureManager::E_PLACE_HOLDER(0), static_cast<E_TEXTURE_TYPE>(def.m_valueType - ESPVT_SAMPLER2_D));
    }
    return texture;
}

}

DEFINED_IN_HEADER(IRenderBuffer::~IRenderBuffer() {})

DEFINED_IN_HEADER(IVideoDriver::IFramebuffer::~IFramebuffer() {})

DEFINED_IN_HEADER(IMultipleRenderTarget::~IMultipleRenderTarget() {})

DEFINED_IN_HEADER(CCommonGLDriverBase::CRenderBufferBase::~CRenderBufferBase() {})

DEFINED_IN_HEADER(CCommonGLDriverBase::CFramebufferBase::~CFramebufferBase() {})

CCommonGLDriverBase::CBufferBase::~CBufferBase()
{
}

DEFINED_IN_HEADER(CCommonGLDriverBase::CRenderTargetBase::~CRenderTargetBase() {})

CCommonGLDriverBase::CRenderTargetBase::SAttachment::~SAttachment()
{
    if (m_referenceCounted) {
        reinterpret_cast<boost::intrusive_ptr<IReferenceCounted> &>(m_referenceCounted).reset();
        m_referenceCounted = 0;
        m_unk_0 = 0xff;
        m_unk_2 = 0;
        m_unk_3 = 0;
    }
}

void IVideoDriver::unregisterRenderBuffer(IRenderBuffer *buffer)
{
    std::vector<IRenderBuffer *, core::SAllocator<IRenderBuffer *> >::iterator it = std::find(m_unk_12C.begin(), m_unk_12C.end(), buffer);
    if (it != m_unk_12C.end())
        m_unk_12C.erase(it);
}

// buffers

template<typename Driver, typename Functions> CCommonGLDriver<Driver, Functions>::CBuffer::~CBuffer()
{
    if (m_unk_12 & EBF_MAPPED)
        unmapImpl();
    if (m_unk_12 & EBF_BOUND)
        unbindImpl();
}

template<typename Driver, typename Functions> void CCommonGLDriver<Driver, Functions>::CBuffer::update()
{
    static_cast<CCommonGLDriver *>(m_commonGLDriverBase)->setBuffer(static_cast<E_BUFFER_TYPE>(m_unk_10), m_unk_18);
    if (m_unk_12 & EBF_DIRTY) {
        glGetError();
        glBufferData(BufferTypeMap[m_unk_10], m_unk_C, m_vertex, BufferUsageMap[m_unk_11]);
        if (glGetError()) {
            glDeleteBuffers(1, &m_unk_18);
            m_unk_18 = 0;
            if (m_unk_11 != SystemMemoryUsage) {
                if (!m_vertex)
                    m_unk_12 |= EBF_ERROR;
                else
                    m_unk_12 |= EBF_ERROR | EBF_DIRTY;
            }
            setUsage(static_cast<E_BUFFER_USAGE>(SystemMemoryUsage));
        }
    } else {
        glBufferSubData(BufferTypeMap[m_unk_10], 0, m_unk_C, m_vertex);
    }
    m_unk_12 &= ~EBF_DIRTY;
}

template<typename Driver, typename Functions> void CCommonGLDriver<Driver, Functions>::CBuffer::bindImpl(bool freeData)
{
    if (m_unk_18) {
        if (m_unk_12 & EBF_DIRTY)
            update();
        if (freeData && m_vertex) {
            reset(m_unk_C, 0, true);
            m_unk_12 &= ~EBF_DIRTY;
        }
        return;
    }

    if (!BufferTypeMap[m_unk_10])
        return;
    glGenBuffers(1, &m_unk_18);
    CCommonGLDriverBase *driver = m_commonGLDriverBase;
    if (!m_unk_18)
        return;

    if (m_unk_C) {
        static_cast<CCommonGLDriver *>(driver)->setBuffer(static_cast<E_BUFFER_TYPE>(m_unk_10), m_unk_18);
        glGetError();
        glBufferData(BufferTypeMap[m_unk_10], m_unk_C, m_vertex, BufferUsageMap[m_unk_11]);
        if (glGetError()) {
            glDeleteBuffers(1, &m_unk_18);
            m_unk_18 = 0;
            if (m_unk_11 != SystemMemoryUsage) {
                if (!m_vertex)
                    m_unk_12 |= EBF_ERROR;
                else
                    m_unk_12 |= EBF_ERROR | EBF_DIRTY;
            }
            setUsage(static_cast<E_BUFFER_USAGE>(SystemMemoryUsage));
            return;
        }
        if (freeData)
            reset(m_unk_C, 0, true);
        m_unk_12 &= ~EBF_DIRTY;
    }
    m_unk_12 |= EBF_BOUND;
}

template<typename Driver, typename Functions> void CCommonGLDriver<Driver, Functions>::CBuffer::unbindImpl()
{
    if (m_unk_18 == m_commonGLDriverBase->m_commonState.m_unk_22C[m_unk_10])
        m_commonGLDriverBase->m_commonState.m_unk_22C[m_unk_10] = 0;
    glDeleteBuffers(1, &m_unk_18);
    m_unk_18 = 0;
    m_unk_12 &= ~(EBF_BOUND | EBF_ERROR);
    if (m_unk_C) {
        m_unk_12 |= EBF_DIRTY;
        m_unk_12 &= ~4;
    }
}

template<typename Driver, typename Functions> const Vertex *CCommonGLDriver<Driver, Functions>::CBuffer::mapImpl(unsigned int access) const
{
    CBuffer *self = const_cast<CBuffer *>(this);
    const unsigned int target = BufferTypeMap[m_unk_10];
    if (target) {
        const unsigned int glAccess = BufferAccessMap[access];
        if (glAccess) {
            static_cast<CCommonGLDriver *>(m_commonGLDriverBase)->setBuffer(static_cast<E_BUFFER_TYPE>(m_unk_10), m_unk_18);
            const Vertex *data = static_cast<const Vertex *>(glMapBuffer(target, glAccess));
            if (data) {
                self->m_mappedPtr = reinterpret_cast<int>(data);
                self->m_unk_13 = (access << 5) | 1;
                self->m_unk_12 |= (access > 2 && m_vertex) ? (EBF_MAPPED | 4) : EBF_MAPPED;
                return data;
            }
        }
    }

    if (m_vertex) {
        if (access > 2) {
            if (m_unk_11 != SystemMemoryUsage)
                self->m_unk_12 |= EBF_DIRTY;
            if (access == 3)
                access = 5;
            self->m_unk_13 = (access << 5) | 1;
        } else {
            self->m_unk_13 = (1 << 5) | 1;
        }
    }
    return m_vertex;
}

template<typename Driver, typename Functions> void CCommonGLDriver<Driver, Functions>::CBuffer::unmapImpl() const
{
    CBuffer *self = const_cast<CBuffer *>(this);
    static_cast<CCommonGLDriver *>(m_commonGLDriverBase)->setBuffer(static_cast<E_BUFFER_TYPE>(m_unk_10), m_unk_18);
    glUnmapBuffer(BufferTypeMap[m_unk_10]);
    self->m_mappedPtr = 0;
    self->m_unk_12 &= ~EBF_MAPPED;
}

template<typename Driver, typename Functions> boost::intrusive_ptr<IBuffer> CCommonGLDriver<Driver, Functions>::CBuffer::cloneImpl() const
{
    boost::intrusive_ptr<IBuffer> clone;
    Vertex *vertices = const_cast<Vertex *>(m_vertex);
    if (!vertices) {
        detail::SMapBufferBase<E_BUFFER_READ_MAP_ACCESS, EBRMA_1> source(this, EBRMA_0);
        unsigned char *data = new unsigned char[m_unk_C];
        memcpy(data, reinterpret_cast<const void *>(source.m_vertex), m_unk_C);
        CCommonGLDriverBase *driver = m_commonGLDriverBase;
        const E_BUFFER_TYPE type = static_cast<E_BUFFER_TYPE>(m_unk_10);
        const E_BUFFER_USAGE usage = static_cast<E_BUFFER_USAGE>(m_unk_11);
        const unsigned int size = m_unk_C;
        clone = new CBuffer(driver, type, usage, size, data, true);
    } else {
        CCommonGLDriverBase *driver = m_commonGLDriverBase;
        E_BUFFER_TYPE type;
        {
            const E_BUFFER_TYPE t = static_cast<E_BUFFER_TYPE>(m_unk_10);
            type = t;
        }
        const E_BUFFER_USAGE usage = static_cast<E_BUFFER_USAGE>(m_unk_11);
        const unsigned int size = m_unk_C;
        const int ownsData = (m_unk_12 & EBF_OWNS_DATA) != 0;
        clone = new CBuffer(driver, type, usage, size, vertices, ownsData);
    }
    return clone;
}

template<typename Driver, typename Functions> void CCommonGLDriver<Driver, Functions>::setBuffer(E_BUFFER_TYPE type, unsigned int name)
{
    if (m_commonState.m_unk_22C[type] != name) {
        glBindBuffer(BufferTypeMap[type], name);
        m_commonState.m_unk_22C[type] = name;
    }
}

template<typename Driver, typename Functions> IBuffer *CCommonGLDriver<Driver, Functions>::updateBinding(IBuffer *buffer)
{
    if (!buffer)
        return 0;
    if (buffer->m_unk_12 & EBF_DIRTY) {
        if (buffer->m_unk_12 & EBF_BOUND)
            static_cast<CBuffer *>(buffer)->update();
        else
            buffer->bind(false);
    }
    return buffer;
}

template<typename Driver, typename Functions> const Vertex *CCommonGLDriver<Driver, Functions>::setBuffer(IBuffer *buffer)
{
    const Vertex *data = 0;
    buffer = updateBinding(buffer);
    if (buffer) {
        unsigned int name;
        if (buffer->m_unk_11 != SystemMemoryUsage) {
            name = static_cast<CBuffer *>(buffer)->m_unk_18;
        } else {
            data = buffer->m_vertex;
            name = 0;
        }
        setBuffer(static_cast<E_BUFFER_TYPE>(buffer->m_unk_10), name);
    }
    return data;
}

template<typename Driver, typename Functions> boost::intrusive_ptr<IBuffer> CCommonGLDriver<Driver, Functions>::createBuffer(E_BUFFER_TYPE type, E_BUFFER_USAGE usage, unsigned int size, void *data, bool ownsData)
{
    return new CBuffer(this, type, usage, size, data, ownsData);
}

// render buffers

template<typename Driver, typename Functions> CCommonGLDriver<Driver, Functions>::CRenderBuffer::~CRenderBuffer()
{
    unbind();
    static_cast<CCommonGLDriver<Driver, Functions> *>(this->m_driver)->unregisterRenderBuffer(this);
}

template<typename Driver, typename Functions> void CCommonGLDriver<Driver, Functions>::CRenderBuffer::bind()
{
    if (this->m_renderBuffer)
        return;
    glGenRenderbuffersEXT(1, &this->m_renderBuffer);
    glBindRenderbufferEXT(GL_RENDERBUFFER, this->m_renderBuffer);
    glRenderbufferStorageEXT(GL_RENDERBUFFER, this->m_driver->m_unk_484[this->m_unk_8].m_renderBufferFormat, this->m_unk_C.Width, this->m_unk_C.Height);
}

template<typename Driver, typename Functions> void CCommonGLDriver<Driver, Functions>::CRenderBuffer::unbind()
{
    if (this->m_renderBuffer) {
        glDeleteRenderbuffersEXT(1, &this->m_renderBuffer);
        this->m_renderBuffer = 0;
    }
}

template<typename Driver, typename Functions> boost::intrusive_ptr<IRenderBuffer> CCommonGLDriver<Driver, Functions>::createRenderBuffer(const core::dimension2di &size, E_PIXEL_FORMAT format)
{
    boost::intrusive_ptr<IRenderBuffer> buffer;
    if (m_unk_74 & EDF_RENDER_TO_TEXTURE) {
        const E_PIXEL_FORMAT supported = static_cast<E_PIXEL_FORMAT>(m_unk_484[format].m_renderTargetFormat);
        if (supported == UnknownPixelFormat) {
            os::Printer::log("Render buffer format not supported", getName(format), static_cast<ELOG_LEVEL>(3));
        } else {
            if (format != supported) {
                char message[128];
                snprintf(message, 127, "using %s instead of %s", getName(static_cast<E_PIXEL_FORMAT>(m_unk_484[format].m_renderTargetFormat)), getName(format));
                os::Printer::log("Render buffer format not supported", message, static_cast<ELOG_LEVEL>(3));
            }
            const E_PIXEL_FORMAT renderFormat = static_cast<E_PIXEL_FORMAT>(m_unk_484[format].m_renderTargetFormat);
            buffer = new CRenderBuffer(this, renderFormat, size);
        }
    }
    m_unk_12C.push_back(buffer.get());
    return buffer;
}

// render targets

template<typename Driver, typename Functions> CCommonGLDriver<Driver, Functions>::CRenderTarget::~CRenderTarget()
{
    if (this->m_unk_2C)
        glDeleteFramebuffersEXT(1, &this->m_unk_2C);
}

template<typename Driver, typename Functions> void CCommonGLDriver<Driver, Functions>::CRenderTarget::compileAttachment(int point, const CCommonGLDriverBase::CRenderTargetBase::SAttachment &attachment) const
{
    if (!attachment.m_unk_0) {
    if (static_cast<CTexture *>(attachment.m_referenceCounted)->m_unk_2C & (ETDF_PARAMETERS | ETDF_DATA)) {
        CCommonGLDriver *driver = static_cast<CCommonGLDriver *>(this->m_videoDriver);
        CTexture *texture = static_cast<CTexture *>(attachment.m_referenceCounted);
        driver->setTexture(driver->m_unk_24 - 1, texture, getType(texture));
    }
    const CTexture *texture = static_cast<const CTexture *>(attachment.m_referenceCounted);
    const E_TEXTURE_TYPE type = getType(texture);
    const unsigned int target = (type == ETT_CUBE_MAP) ? GL_TEXTURE_CUBE_MAP_POSITIVE_X + attachment.m_unk_2 : TextureTypeMap[type];
    glFramebufferTexture2DEXT(GL_FRAMEBUFFER, point, target, texture->m_unk_40, attachment.m_unk_3);
    } else {
        static_cast<CRenderBuffer *>(attachment.m_referenceCounted)->bind();
        glFramebufferRenderbuffer(GL_FRAMEBUFFER, point, GL_RENDERBUFFER, static_cast<CRenderBuffer *>(attachment.m_referenceCounted)->m_renderBuffer);
    }
}

template<typename Driver, typename Functions> bool CCommonGLDriver<Driver, Functions>::CRenderTarget::isBound(const CCommonGLDriverBase::CRenderTargetBase::SAttachment &attachment)
{
    return attachment.m_unk_0 == 0
        ? (static_cast<const CTexture *>(attachment.m_referenceCounted)->m_unk_2B & ETF_BOUND) != 0
        : static_cast<const CRenderBuffer *>(attachment.m_referenceCounted)->m_renderBuffer != 0;
}

template<typename Driver, typename Functions> void CCommonGLDriver<Driver, Functions>::CRenderTarget::bind()
{
    static_cast<CCommonGLDriver *>(this->m_videoDriver)->setViewportImpl(this->m_unk_1C);

    if (this->m_videoDriver->m_unk_74 & EDF_RENDER_TO_TEXTURE) {
        bool attachmentLost = false;
        for (unsigned char i = 0; i != this->m_unk_61; ++i) {
            if (!this->m_unk_30[i].m_referenceCounted || !isBound(this->m_unk_30[i]))
                attachmentLost = true;
        }
        if ((this->m_unk_50.m_referenceCounted && !isBound(this->m_unk_50)) || (this->m_unk_58.m_referenceCounted && !isBound(this->m_unk_58)))
            attachmentLost = true;

        if (this->m_unk_62 || attachmentLost) {
            if (!this->m_unk_2C)
                glGenFramebuffersEXT(1, &this->m_unk_2C);
            glBindFramebufferEXT(GL_FRAMEBUFFER, this->m_unk_2C);

            for (unsigned char i = 0; i < this->m_unk_61; ++i)
                compileAttachment(GL_COLOR_ATTACHMENT0 + i, this->m_unk_30[i]);
            if (this->m_unk_61 == 0) {
                static const unsigned int drawBuffersTable[] = { 0, 0, 0, 0 };
                glDrawBuffers(4, drawBuffersTable);
            }
            if (this->m_unk_50.m_referenceCounted)
                compileAttachment(GL_DEPTH_ATTACHMENT, this->m_unk_50);
            if (this->m_unk_58.m_referenceCounted)
                compileAttachment(GL_STENCIL_ATTACHMENT, this->m_unk_58);

            const char *error = 0;
            switch (glCheckFramebufferStatusEXT(GL_FRAMEBUFFER)) {
            case GL_FRAMEBUFFER_INCOMPLETE_ATTACHMENT:
                error = "Some attachments are incomplete";
                break;
            case GL_FRAMEBUFFER_INCOMPLETE_MISSING_ATTACHMENT:
                error = "Some attachments are missing";
                break;
            case GL_FRAMEBUFFER_INCOMPLETE_DIMENSIONS:
                error = "Dimensions are not the same";
                break;
            case GL_FRAMEBUFFER_INCOMPLETE_FORMATS:
                error = "Some attachments formats are not legal";
                break;
            case GL_FRAMEBUFFER_INCOMPLETE_DRAW_BUFFER:
                error = "Draw buffer is not set";
                break;
            case GL_FRAMEBUFFER_INCOMPLETE_READ_BUFFER:
                error = "Read buffer is not set";
                break;
            case GL_FRAMEBUFFER_UNSUPPORTED:
                error = "Framebuffer objects are not supported";
                break;
            }
            if (error)
                os::Printer::log(error, static_cast<ELOG_LEVEL>(3));

            if (this->m_videoDriver->m_unk_74 & EDF_DRAW_BUFFERS) {
                static const unsigned int drawBuffersTable[] = { GL_COLOR_ATTACHMENT0, GL_COLOR_ATTACHMENT0 + 1, GL_COLOR_ATTACHMENT0 + 2, GL_COLOR_ATTACHMENT0 + 3 };
                glDrawBuffers(this->m_unk_61, drawBuffersTable);
            }
            this->m_unk_62 = false;
        }
        glBindFramebufferEXT(GL_FRAMEBUFFER, this->m_unk_2C);
    }

    // textures are upside down
    CCommonGLDriver *driver = static_cast<CCommonGLDriver *>(this->m_videoDriver);
    if (!driver->m_unk_478) {
        driver->m_unk_478 = true;
        glFrontFace(FaceWindingMap[1 - static_cast<CCommonGLDriver *>(this->m_videoDriver)->m_blendEnable.m_unk_18]);
        const core::matrix4 *projection = this->m_videoDriver->getTransform(ETS_PROJECTION);
        this->m_videoDriver->setTransform(ETS_PROJECTION, *projection);
    }
}

template<typename Driver, typename Functions> void CCommonGLDriver<Driver, Functions>::CRenderTarget::unbind()
{
    CCommonGLDriver *driver = static_cast<CCommonGLDriver *>(this->m_videoDriver);
    if (driver->m_unk_74 & EDF_RENDER_TO_TEXTURE)
        return;

    CTexture *texture = 0;
    for (unsigned char i = 0; i != this->m_unk_61; ++i) {
        if (this->m_unk_30[i].m_unk_0 == 0) {
            texture = static_cast<CTexture *>(this->m_unk_30[i].m_referenceCounted);
            break;
        }
    }
    if (texture) {
        const unsigned int unit = driver->m_unk_24 - 1;
        driver->setTexture(unit, texture, getType(texture));
        static_cast<CCommonGLDriver *>(this->m_videoDriver)->setActiveTexture(unit);
        glCopyTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, 0, 0, texture->m_unk_C.Width, texture->m_unk_C.Height);
    }
}

template<typename Driver, typename Functions> boost::intrusive_ptr<IRenderTarget> CCommonGLDriver<Driver, Functions>::createMultipleRenderTarget()
{
    return new CRenderTarget(this);
}

template<typename Driver, typename Functions> boost::intrusive_ptr<IRenderTarget> CCommonGLDriver<Driver, Functions>::createRenderTarget(const boost::intrusive_ptr<ITexture> &texture, unsigned int level)
{
    const E_PIXEL_FORMAT format = getPixelFormat(texture.get());
    const E_PIXEL_FORMAT supported = static_cast<E_PIXEL_FORMAT>(m_unk_484[format].m_renderTargetFormat);
    if (format != supported) {
        char message[128];
        snprintf(message, 127, "%s (%s is suggested instead)", getName(format), getName(supported));
        os::Printer::log("Texture has an unsupported render target pixel format", message, static_cast<ELOG_LEVEL>(3));
        return 0;
    }
    boost::intrusive_ptr<CRenderTarget> target(new CRenderTarget(this));
    target->addTarget(IRenderTarget::EAT_0, texture, ETCMF_0, level);
    return target;
}

template<typename Driver, typename Functions> CCommonGLDriver<Driver, Functions>::CFramebuffer::CFramebuffer(CCommonGLDriver<Driver, Functions> *driver, const core::dimension2di &size)
    : CCommonGLDriverBase::CFramebufferBase(driver, size)
{
    if (driver->m_unk_74 & EDF_RENDER_TO_TEXTURE)
        glGetIntegerv(GL_FRAMEBUFFER_BINDING, &this->m_unk_3C);
}

template<typename Driver, typename Functions> CCommonGLDriver<Driver, Functions>::CFramebuffer::~CFramebuffer()
{
}

template<typename Driver, typename Functions> void CCommonGLDriver<Driver, Functions>::CFramebuffer::bind()
{
    if (this->m_videoDriver->m_unk_74 & EDF_RENDER_TO_TEXTURE)
        glBindFramebufferEXT(GL_FRAMEBUFFER, this->m_unk_3C);
    else
        this->m_videoDriver->clearBuffers(-1);
    static_cast<CCommonGLDriver *>(this->m_videoDriver)->setViewportImpl(this->m_unk_1C);
    if (static_cast<CCommonGLDriver *>(this->m_videoDriver)->m_unk_478) {
        static_cast<CCommonGLDriver *>(this->m_videoDriver)->m_unk_478 = false;
        const core::matrix4 *projection = this->m_videoDriver->getTransform(ETS_PROJECTION);
        glFrontFace(FaceWindingMap[static_cast<CCommonGLDriver *>(this->m_videoDriver)->m_blendEnable.m_unk_18]);
        this->m_videoDriver->setTransform(ETS_PROJECTION, *projection);
    }
}

// textures

template<typename Driver, typename Functions> CCommonGLDriver<Driver, Functions>::CTexture::~CTexture()
{
    if (this->m_unk_2B & ETF_MAPPED)
        CCommonGLDriverBase::CTextureBase::unmapImpl();
    if (this->m_unk_2B & ETF_BOUND)
        unbindImpl();
}

template<typename Driver, typename Functions> void CCommonGLDriver<Driver, Functions>::CTexture::updateParameters() const
{
    const unsigned int target = TextureTypeMap[getType(this)];
    if (this->m_unk_2C & ETDF_MIN_FILTER)
        glTexParameteri(target, GL_TEXTURE_MIN_FILTER, TextureFilterMap[(this->m_unk_24 >> 12) & 7]);
    if (this->m_unk_2C & ETDF_MAG_FILTER)
        glTexParameteri(target, GL_TEXTURE_MAG_FILTER, TextureFilterMap[(this->m_unk_24 >> 15) & 7]);
    if (this->m_unk_2C & ETDF_WRAP_U)
        glTexParameteri(target, GL_TEXTURE_WRAP_S, TextureWrapModeMap[(this->m_unk_24 >> 18) & 7]);
    if (this->m_unk_2C & ETDF_WRAP_V)
        glTexParameteri(target, GL_TEXTURE_WRAP_T, TextureWrapModeMap[(this->m_unk_24 >> 21) & 7]);
    // the original sets the second direction again here
    if ((this->m_unk_2C & ETDF_WRAP_W) && (this->m_videoDriver->m_unk_74 & EDF_CUBE_MAP_THIRD_WRAP))
        glTexParameteri(target, GL_TEXTURE_WRAP_T, TextureWrapModeMap[(this->m_unk_24 >> 21) & 7]);
    if ((this->m_unk_2C & ETDF_ANISOTROPY) && (this->m_videoDriver->m_unk_74 & EDF_TEXTURE_ANISOTROPY))
        glTexParameterf(target, GL_TEXTURE_MAX_ANISOTROPY, core::min_(float(static_cast<CCommonGLDriver *>(this->m_videoDriver)->m_unk_480), float(this->m_unk_30)));
    if (this->m_unk_2C & ETDF_MIN_LOD)
        glTexParameterf(target, GL_TEXTURE_MIN_LOD, this->m_unk_38);
    if (this->m_unk_2C & ETDF_MAX_LOD)
        glTexParameterf(target, GL_TEXTURE_MAX_LOD, this->m_unk_3C);
    if (this->m_unk_2C & ETDF_COMPARE_MODE)
        glTexParameteri(target, GL_TEXTURE_COMPARE_MODE, (this->m_unk_24 & 0x8000000) ? GL_COMPARE_R_TO_TEXTURE : 0);
    if (this->m_unk_2C & ETDF_COMPARE_FUNC)
        glTexParameteri(target, GL_TEXTURE_COMPARE_FUNC, CompareFuncMap[(this->m_unk_24 >> 28) & 7]);
    this->m_unk_2C &= ~ETDF_PARAMETERS;
}

template<typename T>
static inline const T &atLeastOne(const T &value, int shift)
{
    return std::max(value >> shift, static_cast<T>(1));
}

inline core::dimension2di getLevelSize(const ITexture *texture, unsigned char level)
{
    return core::dimension2di(atLeastOne(texture->m_unk_C.Width, level), atLeastOne(texture->m_unk_C.Height, level));
}

template<typename Driver, typename Functions> bool CCommonGLDriver<Driver, Functions>::CTexture::updateData(bool create) const
{
    if (((this->m_unk_24 >> 2) & 3) == ETL_LINEAR_UNIFORM_PITCH)
        glPixelStorei(GL_UNPACK_ROW_LENGTH, this->m_unk_C.Width);

    unsigned char levelCount;
    int dirtyStep;
    unsigned int *dirtyBits;
    unsigned int bit;
    E_TEXTURE_CUBE_MAP_FACE face;
    const unsigned char *data;
    const int *levelOffsets;
    if (this->m_unk_2B & ETF_GENERATE_MIPMAPS) {
        levelCount = 1;
        dirtyStep = this->m_unk_2A;
    } else {
        levelCount = this->m_unk_2A;
        dirtyStep = 1;
    }

    levelOffsets = this->m_unk_1C;
    const unsigned int mipmapCount = this->m_unk_2A;
    const E_PIXEL_FORMAT pixelFormat = getPixelFormat(this);
    const CCommonGLDriverBase::SPixelFormat &format = static_cast<CCommonGLDriver *>(this->m_videoDriver)->m_unk_484[pixelFormat];

    if (this->m_unk_18) {
        const int pitch = pixel_format::computePitch(pixelFormat, this->m_unk_C.Width);
        const int remainder = pitch & 3;
        const int alignment = (remainder & 1) ? 1 : 4 - remainder;
        CCommonGLDriver *driver = static_cast<CCommonGLDriver *>(this->m_videoDriver);
        if (alignment != driver->m_commonState.m_unk_244) {
            glPixelStorei(GL_UNPACK_ALIGNMENT, alignment);
            driver->m_commonState.m_unk_244 = alignment;
        }
    }
    glGetError();

    // compressed textures without a complete chain of levels are always created again
    if (isCompressed(getPixelFormat(this)) && !create && !(this->m_unk_2B & ETF_GENERATE_MIPMAPS))
        create = !isPowerOfTwo(this->m_unk_C.Width) || !isPowerOfTwo(this->m_unk_C.Height) || !isPowerOfTwo(this->m_unk_14);

    dirtyBits = reinterpret_cast<unsigned int *>(const_cast<int *>(levelOffsets + mipmapCount + 1));
    bit = 0;
    face = static_cast<E_TEXTURE_CUBE_MAP_FACE>(0);
    const unsigned char faceCount = this->getFaceCount();
    for (; face < faceCount; face = static_cast<E_TEXTURE_CUBE_MAP_FACE>(face + 1)) {
        for (unsigned char level = 0; level != levelCount; ++level) {
            if (*dirtyBits & (1 << static_cast<unsigned char>(bit))) {
                data = 0;
                if (this->m_unk_18) {
                    const int offset = (this->m_unk_2B & ETF_GENERATE_MIPMAPS)
                        ? (this->m_unk_1C[1] - this->m_unk_1C[0]) * face
                        : ((this->m_unk_1C[this->m_unk_2A] + 127) & ~127) * face + this->m_unk_1C[level];
                    data = static_cast<const unsigned char *>(this->m_unk_18) + offset;
                }
                const unsigned int nextLevel = level + 1;
                const core::dimension2di size = getLevelSize(this, level);

                if (getType(this) == ETT_3_D) {
                    const unsigned int depth = atLeastOne(this->m_unk_14, level);
                    if (isCompressed(getPixelFormat(this))) {
                        if (create)
                            glCompressedTexImage3D(GL_TEXTURE_3D, level, format.m_internalFormat, size.Width, size.Height, depth, 0, this->m_unk_1C[nextLevel] - this->m_unk_1C[level], data);
                        else
                            glCompressedTexSubImage3D(GL_TEXTURE_3D, level, 0, 0, 0, size.Width, size.Height, depth, format.m_internalFormat, this->m_unk_1C[nextLevel] - this->m_unk_1C[level], data);
                    } else if (create) {
                        glTexImage3D(GL_TEXTURE_3D, level, format.m_internalFormat, size.Width, size.Height, depth, 0, format.m_format, format.m_type, data);
                    } else {
                        glTexSubImage3D(GL_TEXTURE_3D, level, 0, 0, 0, size.Width, size.Height, depth, format.m_format, format.m_type, data);
                    }
                } else {
                    const unsigned int target = getType(this) == ETT_CUBE_MAP ? GL_TEXTURE_CUBE_MAP_POSITIVE_X + face : TextureTypeMap[getType(this)];
                    if (isCompressed(getPixelFormat(this))) {
                        if (!create)
                            glCompressedTexSubImage2D(target, level, 0, 0, size.Width, size.Height, format.m_internalFormat, this->m_unk_1C[nextLevel] - this->m_unk_1C[level], data);
                        else
                            glCompressedTexImage2D(target, level, format.m_internalFormat, size.Width, size.Height, 0, this->m_unk_1C[nextLevel] - this->m_unk_1C[level], data);
                    } else if (create) {
                        glTexImage2D(target, level, format.m_internalFormat, size.Width, size.Height, 0, format.m_format, format.m_type, data);
                    } else {
                        glTexSubImage2D(target, level, 0, 0, size.Width, size.Height, format.m_format, format.m_type, data);
                    }
                }
                if (glGetError())
                    this->m_unk_2B |= ETF_ERROR;
            }
            bit += dirtyStep;
            if (bit >= 32) {
                *dirtyBits++ = 0;
                bit -= 32;
            }
        }
    }
    if (bit)
        *dirtyBits = 0;
    this->m_unk_2C &= ~(ETDF_DATA | ETDF_MIPMAPS);

    if (((this->m_unk_24 >> 2) & 3) == ETL_LINEAR_UNIFORM_PITCH)
        glPixelStorei(GL_UNPACK_ROW_LENGTH, 0);
    if (!(this->m_unk_2B & ETF_ERROR) && this->m_unk_2A > 1 && (this->m_unk_2B & ETF_GENERATE_MIPMAPS) && this->m_unk_18
        && (this->m_videoDriver->m_unk_74 & EDF_MIPMAP_GENERATION))
        const_cast<CTexture *>(this)->generateMipmapsImpl();
    return true;
}

template<typename Driver, typename Functions> bool CCommonGLDriver<Driver, Functions>::CTexture::update(bool create) const
{
    if (this->m_unk_2C & ETDF_PARAMETERS)
        updateParameters();
    if (this->m_unk_2C & ETDF_DATA)
        return updateData(create);
    return false;
}

template<typename Driver, typename Functions> void CCommonGLDriver<Driver, Functions>::CTexture::unbindImpl()
{
    ITexture **boundTextures = static_cast<CCommonGLDriver *>(this->m_videoDriver)->m_unk_3F8[getType(this)];
    const unsigned int unitCount = static_cast<CCommonGLDriver *>(this->m_videoDriver)->m_unk_24;
    for (unsigned int unit = 0; unit != unitCount; ++unit) {
        if (boundTextures[unit] == this)
            static_cast<CCommonGLDriver *>(this->m_videoDriver)->setTexture(unit, 0, getType(this));
    }
    glDeleteTextures(1, &this->m_unk_40);
    this->m_unk_40 = 0;
    this->m_unk_2B &= ~(ETF_BOUND | ETF_ERROR);
    this->m_unk_2C &= ~ETDF_MIPMAPS;
    this->m_unk_2C |= ETDF_PARAMETERS;
    this->setDataDirty(true);
}

template<typename Driver, typename Functions> void CCommonGLDriver<Driver, Functions>::CTexture::generateMipmapsImpl()
{
    CCommonGLDriver *driver = static_cast<CCommonGLDriver *>(this->m_videoDriver);
    const unsigned int unit = driver->m_unk_24 - 1;
    driver->setTexture(unit, this, getType(this));
    static_cast<CCommonGLDriver *>(this->m_videoDriver)->setActiveTexture(unit);

    const unsigned int target = TextureTypeMap[getType(this)];
    const bool usesMipmaps = static_cast<int>(getMinFilter(this)) > 1;
    if (!usesMipmaps)
        glTexParameteri(target, GL_TEXTURE_MIN_FILTER, GL_NEAREST_MIPMAP_NEAREST);
    const float maxLod = this->m_unk_3C;
    float lastLevel = this->m_unk_2A - 1;
    if (maxLod != lastLevel)
        glTexParameterf(target, GL_TEXTURE_MAX_LOD, lastLevel);

    glGenerateMipmapEXT(target);

    if (!usesMipmaps)
        glTexParameteri(target, GL_TEXTURE_MIN_FILTER, TextureFilterMap[getMinFilter(this)]);
    lastLevel = this->m_unk_2A - 1;
    if (maxLod != lastLevel)
        glTexParameterf(target, GL_TEXTURE_MAX_LOD, maxLod);
    if (!(this->m_unk_2B & ETF_GENERATE_MIPMAPS))
        this->m_unk_2C |= ETDF_MIPMAPS;
}

template<typename Driver, typename Functions> bool CCommonGLDriver<Driver, Functions>::CTexture::bindImpl(bool freeData)
{
    const E_TEXTURE_TYPE type = getType(this);
    ITexture **boundTextures = static_cast<CCommonGLDriver *>(this->m_videoDriver)->m_unk_3F8[type];
    bool updated = false;

    if (this->m_unk_40) {
        CCommonGLDriver *driver = static_cast<CCommonGLDriver *>(this->m_videoDriver);
        if (boundTextures[driver->m_commonState.m_unk_240] != this) {
            const unsigned int unit = driver->m_unk_24 - 1;
            driver->setActiveTexture(unit);
            if (boundTextures[unit] != this) {
                glBindTexture(TextureTypeMap[getType(this)], this->m_unk_40);
                boundTextures[unit] = this;
            }
        }
        if (this->m_unk_2C & (ETDF_PARAMETERS | ETDF_DATA))
            updated = update(false);
    } else {
        this->m_unk_2B &= ~ETF_ERROR;
        glGenTextures(1, &this->m_unk_40);
        if (this->m_unk_40) {
            CCommonGLDriver *driver = static_cast<CCommonGLDriver *>(this->m_videoDriver);
            if (boundTextures[driver->m_commonState.m_unk_240] != this) {
                const unsigned int unit = driver->m_unk_24 - 1;
                driver->setActiveTexture(unit);
                boundTextures[unit] = this;
            }
            glBindTexture(TextureTypeMap[getType(this)], this->m_unk_40);

            const float maxLod = this->m_unk_3C;
            if (this->m_unk_2A > 1) {
                // some drivers only create all levels if the filter uses them
                const int minFilter = getMinFilter(this);
                if (!usesMipmaps(minFilter))
                    glitch::video::setMinFilter(this, 2);
                float lastLevel = this->m_unk_2A - 1;
                if (maxLod != lastLevel)
                    setMaxLod(this, lastLevel);
                this->m_unk_2B |= ETF_BOUND;
                updated = update(true);
                if (minFilter != 2)
                    glitch::video::setMinFilter(this, minFilter);
                lastLevel = this->m_unk_2A - 1;
                if (maxLod != lastLevel)
                    setMaxLod(this, maxLod);
            } else {
                this->m_unk_2B |= ETF_BOUND;
                updated = update(true);
            }
        } else {
            this->m_unk_2B |= ETF_ERROR;
        }
    }

    if (this->m_unk_2B & ETF_ERROR) {
        if (this->m_unk_40) {
            unbindImpl();
            this->m_unk_2B |= ETF_ERROR;
        }
    } else if (freeData && this->m_unk_18) {
        this->setData(0, true, (this->m_unk_2B & ETF_GENERATE_MIPMAPS) != 0);
    }
    return updated;
}

template<typename Driver, typename Functions> bool CCommonGLDriver<Driver, Functions>::setTexture(unsigned int unit, ITexture *texture, E_TEXTURE_TYPE type)
{
    if (unit >= m_unk_24)
        return false;
    ITexture **boundTextures = m_unk_3F8[type];
    ITexture *&current = boundTextures[unit];
    if (current == texture) {
        if (texture && (texture->m_unk_2C & (ETDF_PARAMETERS | ETDF_DATA))) {
            setActiveTexture(unit);
            static_cast<CTexture *>(texture)->update(false);
        }
    } else {
        current = texture;
        if (texture) {
            ++m_unk_5C;
            setActiveTexture(unit);
            if (texture->m_unk_2B & ETF_BOUND) {
                glBindTexture(TextureTypeMap[type], static_cast<CTexture *>(texture)->m_unk_40);
                static_cast<CTexture *>(texture)->update(false);
            } else {
                texture->bind(false);
            }
        }
    }
    return true;
}

template<typename Driver, typename Functions> bool CCommonGLDriver<Driver, Functions>::disableTextures(unsigned int firstUnit)
{
    bool result = true;
    for (E_TEXTURE_TYPE type = static_cast<E_TEXTURE_TYPE>(0); type < 4; type = static_cast<E_TEXTURE_TYPE>(type + 1)) {
        const unsigned int unitCount = m_unk_24;
        for (unsigned int unit = firstUnit; unit < unitCount; ++unit)
            result &= setTexture(unit, 0, type);
    }
    return result;
}

void CGLSLShaderHandler::uniformTexture(const CGLSLShader *, unsigned int location, int unit, unsigned int, CProgrammableGLDriver<CGLSLShaderHandler> *driver, ITexture *texture) const
{
    driver->setTexture(unit, texture, getType(texture));
    glUniform1i(location, unit);
}

template<typename Driver, typename Functions> boost::intrusive_ptr<ITexture> CCommonGLDriver<Driver, Functions>::createTextureImpl(const char *name, const STextureDesc &desc)
{
    STextureDesc finalDesc = desc;
    const bool powerOfTwo = isPowerOfTwo(finalDesc.m_unk_10) && isPowerOfTwo(finalDesc.m_unk_14) && (finalDesc.m_unk_0 != ETT_3_D || isPowerOfTwo(finalDesc.m_unk_18));

    if (hasExtension(EGE_GL_APPLE_TEXTURE_2_D_LIMITED_NPOT) && finalDesc.m_unk_0 != ETT_2_D && finalDesc.m_unk_0 != ETT_RECTANGLE && !powerOfTwo) {
        os::Printer::logf(static_cast<ELOG_LEVEL>(3), "creating %s: %s NPOT (%dx%dx%u) texture not supported", name,
                          getName(static_cast<E_TEXTURE_TYPE>(finalDesc.m_unk_0)), finalDesc.m_unk_10, finalDesc.m_unk_14, finalDesc.m_unk_18);
        return 0;
    }
    if ((pixel_format::detail::PFDTable[finalDesc.m_unk_4].Flags & (pixel_format::detail::EFF_DEPTH | pixel_format::detail::EFF_STENCIL))
        && !(finalDesc.m_unk_0 == ETT_2_D || finalDesc.m_unk_0 == ETT_CUBE_MAP)) {
        os::Printer::logf(static_cast<ELOG_LEVEL>(3), "creating %s: %s formats can only be used with 2D textures", name, getName(finalDesc.m_unk_4));
        return 0;
    }

    finalDesc.m_unk_4 = static_cast<E_PIXEL_FORMAT>(finalDesc.m_unk_1D ? m_unk_484[finalDesc.m_unk_4].m_renderTargetFormat : m_unk_484[finalDesc.m_unk_4].m_textureFormat);
    if (finalDesc.m_unk_4 != desc.m_unk_4) {
        if (finalDesc.m_unk_4 == UnknownPixelFormat) {
            os::Printer::logf(static_cast<ELOG_LEVEL>(3), "creating %s: pixel format %s not supported", name, getName(desc.m_unk_4));
            return 0;
        }
        os::Printer::logf(static_cast<ELOG_LEVEL>(2), "creating %s: %s is not a supported %s pixel format; using %s instead", name, getName(desc.m_unk_4),
                          finalDesc.m_unk_1D ? "render target" : "texture", getName(finalDesc.m_unk_4));
    }

    if (finalDesc.m_unk_8 == ETL_TILED_32) {
        os::Printer::logf(static_cast<ELOG_LEVEL>(3), "creating %s: %s layout not supported", name, getStringsInternal(static_cast<E_TEXTURE_LAYOUT *>(0))[ETL_TILED_32]);
        return 0;
    }
    if (finalDesc.m_unk_8 == ETL_SWIZZLED) {
        if (!powerOfTwo) {
            os::Printer::logf(static_cast<ELOG_LEVEL>(3), "creating %s: swizzled textures must have power-of-two size (provided: %dx%dx%u)", name,
                              finalDesc.m_unk_10, finalDesc.m_unk_14, finalDesc.m_unk_18);
            return 0;
        }
        os::Printer::logf(static_cast<ELOG_LEVEL>(2), "creating %s: %s layout not supported (will convert to linear)", name, getStringsInternal(static_cast<E_TEXTURE_LAYOUT *>(0))[ETL_SWIZZLED]);
        finalDesc.m_unk_8 = ETL_LINEAR;
    }
    return new CTexture(name, this, finalDesc);
}

// render states of a material

template<typename Driver, typename Functions> template<typename State> void CCommonGLDriver<Driver, Functions>::applyRenderStateBlend(const State &state)
{
    if (!m_blendEnable.m_unk_0) {
        glEnable(GL_BLEND);
        m_blendEnable.m_unk_0 = true;
    }
    const E_BLEND_EQUATION equation = static_cast<E_BLEND_EQUATION>((state.m_unk_0 & 0x7000000) >> 24);
    if (equation != m_blendEnable.m_unk_38) {
        glBlendEquation(BlendEquationMap[equation]);
        m_blendEnable.m_unk_38 = equation;
    }
    const unsigned int source = state.m_unk_0 & 0xf;
    const unsigned int destination = (state.m_unk_0 & 0xf0) >> 4;
    const int function = source | (destination << 8);
    if (m_blendEnable.m_unk_3C.m_value != function) {
        glBlendFunc(BlendFactorMap[source], BlendFactorMap[destination]);
        m_blendEnable.m_unk_3C.m_value = function;
    }
    const SColor color = state.m_unk_8;
    const SColor current = m_blendEnable.m_unk_40;
    if (color != current) {
        setGLBlendColor(SChannels(color).getValues());
        m_blendEnable.m_unk_40 = color;
    }
}

template<typename Driver, typename Functions> void CCommonGLDriver<Driver, Functions>::disableRenderStatePolygonOffset()
{
    glDisable(GL_POLYGON_OFFSET_FILL);
    glDisable(GL_POLYGON_OFFSET_LINE);
    glDisable(GL_POLYGON_OFFSET_POINT);
    packed(m_blendEnable.m_unk_8) = 0;
}

template<typename Driver, typename Functions> template<typename State> void CCommonGLDriver<Driver, Functions>::applyRenderStateCullFace(const State &state)
{
    if (!m_blendEnable.m_unk_1) {
        glEnable(GL_CULL_FACE);
        m_blendEnable.m_unk_1 = true;
    }
    const E_FACE_SIDE side = static_cast<E_FACE_SIDE>((state.m_unk_0 & 0xc0000000) >> 30);
    if (side != m_blendEnable.m_unk_14) {
        m_blendEnable.m_unk_14 = side;
        glCullFace(FaceCullingMap[side]);
    }
}

template<typename Driver, typename Functions> template<typename State> void CCommonGLDriver<Driver, Functions>::applyRenderStateDepthTest(const State &state)
{
    if (!m_blendEnable.m_unk_2) {
        glEnable(GL_DEPTH_TEST);
        m_blendEnable.m_unk_2 = true;
    }
    const E_COMPARE_FUNC function = static_cast<E_COMPARE_FUNC>((state.m_unk_0 & 0x38000000) >> 27);
    if (function != m_blendEnable.m_unk_1C) {
        m_blendEnable.m_unk_1C = function;
        glDepthFunc(CompareFuncMap[function]);
    }
}

template<typename Driver, typename Functions> template<typename State> void CCommonGLDriver<Driver, Functions>::applyRenderStatePolygonOffset(const State &state)
{
    // the original asks for the flag of filled polygons all three times
    if (!m_blendEnable.m_unk_8 && (state.m_unk_4 & 0x200000)) {
        glEnable(GL_POLYGON_OFFSET_FILL);
        m_blendEnable.m_unk_8 = true;
    }
    if (!m_blendEnable.m_unk_9 && (state.m_unk_4 & 0x200000)) {
        glEnable(GL_POLYGON_OFFSET_LINE);
        m_blendEnable.m_unk_9 = true;
    }
    if (!m_blendEnable.m_unk_A && (state.m_unk_4 & 0x200000)) {
        glEnable(GL_POLYGON_OFFSET_POINT);
        m_blendEnable.m_unk_A = true;
    }
    const float factor = state.m_unk_14.m_factor;
    const float units = state.m_unk_14.m_units;
    if (factor != m_blendEnable.m_unk_5C || units != m_blendEnable.m_unk_60) {
        glPolygonOffset(factor, units);
        m_blendEnable.m_unk_5C = factor;
        m_blendEnable.m_unk_60 = units;
    }
}

template<typename Driver, typename Functions> template<typename State> void CCommonGLDriver<Driver, Functions>::applyRenderStateSampleCoverage(const State &state)
{
    if (!m_blendEnable.m_unk_D)
        glEnable(GL_SAMPLE_COVERAGE);
    const float value = state.m_unk_1C;
    const bool invert = (state.m_unk_4 & 0x4000000) >> 26;
    if (value != m_blendEnable.m_unk_64 || m_blendEnable.m_unk_E != invert) {
        m_blendEnable.m_unk_64 = value;
        m_blendEnable.m_unk_E = invert;
        glSampleCoverage(value, invert);
    }
}

namespace {

// three small values in one word
}

template<typename Driver, typename Functions> template<typename State> void CCommonGLDriver<Driver, Functions>::applyRenderStateStencil(const State &state)
{
    if (!m_blendEnable.m_unk_10) {
        glEnable(GL_STENCIL_TEST);
        m_blendEnable.m_unk_10 = true;
    }
    const unsigned int currentFunction = m_blendEnable.m_unk_2C.m_value;
    const unsigned int currentOperation = m_blendEnable.m_unk_30.m_value;
    SPackedBytes function(currentFunction);
    function.set(0, state.m_unk_4 & 7);
    function.set(1, (state.m_unk_0 & 0xff00) >> 8);
    function.set(2, (state.m_unk_0 & 0xff0000) >> 16);
    if (function.m_value != currentFunction) {
        glStencilFunc(CompareFuncMap[function.get(0)], function.get(1), function.get(2));
        m_blendEnable.m_unk_2C.m_value = function.m_value;
    }
    SPackedBytes operation(currentOperation);
    operation.set(0, (state.m_unk_4 & 0x38) >> 3);
    operation.set(1, (state.m_unk_4 & 0x1c0) >> 6);
    operation.set(2, (state.m_unk_4 & 0xe00) >> 9);
    if (operation.m_value != currentOperation) {
        glStencilOp(StencilOpMap[operation.get(0)], StencilOpMap[operation.get(1)], StencilOpMap[operation.get(2)]);
        m_blendEnable.m_unk_2C.m_value = operation.m_value; // sic
    }
}

template<typename Driver, typename Functions> template<typename State> void CCommonGLDriver<Driver, Functions>::applyRenderStateScissor(const State &state)
{
    bool enable = (state.m_unk_0 & 0x200000) >> 21;
    if (isChanged(enable, m_blendEnable.m_unk_F)) {
        setGLEnable(GL_SCISSOR_TEST, enable);
        m_blendEnable.m_unk_F = enable;
    }
    const E_ORIENTATION orientation = getTargetOrientation(this);
    if (orientation != m_blendEnable.m_unk_78 || state.m_unk_14 != m_blendEnable.m_unk_68) {
        int x, y, width, height;
        fixUpScreenArea(state.m_unk_14, x, y, width, height, true, false);
        glScissor(x, y, width, height);
        m_blendEnable.m_unk_68 = state.m_unk_14;
        m_blendEnable.m_unk_78 = orientation;
    }
}

template<> template<> void CCommonGLDriver<CProgrammableGLDriver<CGLSLShaderHandler>, detail::CProgrammableGLFunctionPointerSet>::applyRenderStateNonGrouped(const detail::driver::SRenderState &state)
{
    SPackedBytes mask;
    const bool red = (state.m_unk_0 & 0x10000) >> 16;
    mask.set(0, red);
    const bool green = (state.m_unk_0 & 0x20000) >> 17;
    mask.set(1, green);
    const bool blue = (state.m_unk_0 & 0x40000) >> 18;
    mask.set(2, blue);
    const bool alpha = (state.m_unk_0 & 0x80000) >> 19;
    mask.set(3, alpha);
    if (packed(m_blendEnable.m_unk_28) != mask.m_value) {
        packed(m_blendEnable.m_unk_28) = mask.m_value;
        glColorMask(mask.get(0), mask.get(1), mask.get(2), alpha);
    }
    const SColor color = state.m_unk_4;
    const SColor current = m_blendEnable.m_unk_44;
    if (current != color) {
        m_blendEnable.m_unk_44 = color;
        glClearColor(float(color.Red), float(color.Green), float(color.Blue), float(color.Alpha)); // not scaled to 0..1 in the original
    }
    const float clearDepth = state.m_unk_8;
    if (clearDepth != m_blendEnable.m_unk_48) {
        m_blendEnable.m_unk_48 = clearDepth;
        glClearDepth(clearDepth);
    }
    const float depthNear = state.m_unk_C;
    const float depthFar = state.m_unk_10;
    if (depthNear != m_blendEnable.m_unk_4C || depthFar != m_blendEnable.m_unk_50) {
        glDepthRange(depthNear, depthFar);
        m_blendEnable.m_unk_4C = depthNear;
        m_blendEnable.m_unk_50 = depthFar;
    }
    const bool dither = (state.m_unk_0 & 0x100000) >> 20;
    if (dither != m_blendEnable.m_unk_4) {
        m_blendEnable.m_unk_4 = dither;
        setGLEnable(GL_DITHER, dither);
    }
    const unsigned char stencilMask = static_cast<unsigned char>(state.m_unk_0 & 0xff);
    if (stencilMask != m_blendEnable.m_unk_34) {
        m_blendEnable.m_unk_34 = stencilMask;
        glStencilMask(stencilMask);
    }
    const unsigned char clearStencil = static_cast<unsigned char>((state.m_unk_0 & 0xff00) >> 8);
    if (clearStencil != m_blendEnable.m_unk_35) {
        m_blendEnable.m_unk_35 = clearStencil;
        glClearStencil(clearStencil);
    }
}

template<> template<> void CCommonGLDriver<CProgrammableGLDriver<CGLSLShaderHandler>, detail::CProgrammableGLFunctionPointerSet>::applyRenderStateNonGrouped(const detail::renderpass::SRenderState &state)
{
    const E_FACE_WINDING winding = static_cast<E_FACE_WINDING>((state.m_unk_4 & 0x40000) >> 18);
    if (isDifferent(winding, m_blendEnable.m_unk_18)) {
        E_FACE_WINDING mapped = winding;
        if (m_unk_478)
            mapped = static_cast<E_FACE_WINDING>(1 - mapped);
        glFrontFace(FaceWindingMap[mapped]);
        m_blendEnable.m_unk_18 = winding;
    }
    bool depthMask = (state.m_unk_4 & 0x100000) >> 20;
    if (isChanged(depthMask, m_blendEnable.m_unk_3)) {
        m_blendEnable.m_unk_3 = depthMask;
        glDepthMask(depthMask);
    }
    const float lineWidth = state.m_unk_C;
    if (lineWidth != m_blendEnable.m_unk_54) {
        m_blendEnable.m_unk_54 = lineWidth;
        glLineWidth(lineWidth);
    }
    const float pointSize = state.m_unk_10;
    if (pointSize != m_blendEnable.m_unk_58) {
        m_blendEnable.m_unk_58 = pointSize;
        glPointSize(pointSize);
    }
    const E_POLYGON_MODE front = static_cast<E_POLYGON_MODE>((state.m_unk_4 & 0x3000) >> 12);
    if (front != m_blendEnable.m_unk_20) {
        m_blendEnable.m_unk_20 = front;
        glPolygonMode(GL_FRONT, PolygonModeMap[front]);
    }
    const E_POLYGON_MODE back = static_cast<E_POLYGON_MODE>((state.m_unk_4 & 0xc000) >> 14);
    if (back != m_blendEnable.m_unk_24) {
        m_blendEnable.m_unk_24 = back;
        glPolygonMode(GL_BACK, PolygonModeMap[back]);
    }
    const unsigned char alphaToCoverage = static_cast<unsigned char>((state.m_unk_4 >> 24) & 1);
    if (m_blendEnable.m_unk_C != alphaToCoverage) {
        m_blendEnable.m_unk_C = alphaToCoverage;
        setGLEnable(GL_SAMPLE_ALPHA_TO_COVERAGE, alphaToCoverage);
    }
}

template<typename Driver, typename Functions> void CCommonGLDriver<Driver, Functions>::restoreRenderState()
{
    setGLEnable(GL_BLEND, m_blendEnable.m_unk_0);
    if (m_unk_74 & EDF_BLEND_EQUATION)
        glBlendEquation(BlendEquationMap[m_blendEnable.m_unk_38]);
    glBlendFunc(BlendFactorMap[static_cast<unsigned char>(m_blendEnable.m_unk_3C.m_value)], BlendFactorMap[(m_blendEnable.m_unk_3C.m_value >> 8) & 0xff]);
    glColorMask(m_blendEnable.m_unk_28, m_blendEnable.m_unk_29, m_blendEnable.m_unk_2A, m_blendEnable.m_unk_2B);
    const SColorf clearColor(reinterpret_cast<const SColor &>(m_blendEnable.m_unk_44));
    glClearColor(clearColor.getRed(), clearColor.getGreen(), clearColor.getBlue(), clearColor.getAlpha());

    setGLEnable(GL_CULL_FACE, m_blendEnable.m_unk_1);
    glCullFace(FaceCullingMap[m_blendEnable.m_unk_14]);
    glFrontFace(FaceWindingMap[m_unk_478 ? 1 - m_blendEnable.m_unk_18 : m_blendEnable.m_unk_18]);

    setGLEnable(GL_DEPTH_TEST, m_blendEnable.m_unk_2);
    glDepthFunc(CompareFuncMap[m_blendEnable.m_unk_1C]);
    glDepthMask(m_blendEnable.m_unk_3);
    glClearDepth(m_blendEnable.m_unk_48);
    glDepthRange(m_blendEnable.m_unk_4C, m_blendEnable.m_unk_50);

    setGLEnable(GL_DITHER, m_blendEnable.m_unk_4);
    glLineWidth(m_blendEnable.m_unk_54);
    glPointSize(m_blendEnable.m_unk_58);
    glPolygonMode(GL_FRONT, PolygonModeMap[m_blendEnable.m_unk_20]);
    glPolygonMode(GL_BACK, PolygonModeMap[m_blendEnable.m_unk_24]);

    setGLEnable(GL_POLYGON_OFFSET_FILL, m_blendEnable.m_unk_8);
    setGLEnable(GL_POLYGON_OFFSET_LINE, m_blendEnable.m_unk_9);
    setGLEnable(GL_POLYGON_OFFSET_POINT, m_blendEnable.m_unk_A);
    glPolygonOffset(m_blendEnable.m_unk_5C, m_blendEnable.m_unk_60);

    setGLEnable(GL_SAMPLE_ALPHA_TO_COVERAGE, m_blendEnable.m_unk_C);
    setGLEnable(GL_SAMPLE_COVERAGE, m_blendEnable.m_unk_D);
    glSampleCoverage(m_blendEnable.m_unk_64, m_blendEnable.m_unk_E);

    setGLEnable(GL_SCISSOR_TEST, m_blendEnable.m_unk_F);
    int x, y, width, height;
    fixUpScreenArea(m_blendEnable.m_unk_68, x, y, width, height, true, false);
    glScissor(x, y, width, height);

    setGLEnable(GL_STENCIL_TEST, m_blendEnable.m_unk_10);
    glBindBuffer(GL_ARRAY_BUFFER, m_commonState.m_unk_22C[0]);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_commonState.m_unk_22C[1]);
    glBindBuffer(GL_PIXEL_UNPACK_BUFFER, m_commonState.m_unk_22C[3]);
    glBindBuffer(GL_PIXEL_PACK_BUFFER, m_commonState.m_unk_22C[2]);
}

template<typename Driver, typename Functions> void CCommonGLDriver<Driver, Functions>::setRenderState(const detail::driver::SRenderState &state)
{
    detail::applyDriverRenderState(state, static_cast<Driver *>(this));
}

// single render states: what was drawn before must reach the card first

template<typename Driver, typename Functions> void CCommonGLDriver<Driver, Functions>::setBlendEnable(bool enable)
{
    if (m_blendEnable.m_unk_0 != enable) {
        flush();
        setGLEnable(GL_BLEND, enable);
        m_blendEnable.m_unk_0 = enable;
    }
}

template<typename Driver, typename Functions> void CCommonGLDriver<Driver, Functions>::setBlendColor(SColor color)
{
    const SColor current = m_blendEnable.m_unk_40;
    if (color != current) {
        flush();
        setGLBlendColor(SChannels(color).getValues());
        m_blendEnable.m_unk_40 = color;
    }
}

template<typename Driver, typename Functions> void CCommonGLDriver<Driver, Functions>::setBlendEquation(E_BLEND_EQUATION equation)
{
    if (m_blendEnable.m_unk_38 != equation) {
        flush();
        glBlendEquation(BlendEquationMap[equation]);
        m_blendEnable.m_unk_38 = equation;
    }
}

template<typename Driver, typename Functions> void CCommonGLDriver<Driver, Functions>::setBlendFunc(E_BLEND_FACTOR source, E_BLEND_FACTOR destination)
{
    const SPackedBytes function(packBytes(source, destination, 0, 0));
    if (function.m_value != static_cast<unsigned int>(m_blendEnable.m_unk_3C.m_value)) {
        flush();
        glBlendFunc(BlendFactorMap[function.get(0)], BlendFactorMap[function.get(1)]);
        m_blendEnable.m_unk_3C.m_value = function.m_value;
    }
}

template<typename Driver, typename Functions> void CCommonGLDriver<Driver, Functions>::setColorMask(bool red, bool green, bool blue, bool alpha)
{
    const unsigned char r = red;
    const unsigned char g = green;
    const unsigned char b = blue;
    const unsigned char a = alpha;
    const unsigned int mask = packBytes(r, g, b, a);
    if (mask != packed(m_blendEnable.m_unk_28)) {
        flush();
        glColorMask(r, g, b, a);
        packed(m_blendEnable.m_unk_28) = mask;
    }
}

template<typename Driver, typename Functions> void CCommonGLDriver<Driver, Functions>::setClearColor(SColor color)
{
    const SColor current = m_blendEnable.m_unk_44;
    if (color != current) {
        flush();
        glClearColor(color.getRed() * (1.0f / 255.0f), color.getGreen() * (1.0f / 255.0f), color.getBlue() * (1.0f / 255.0f), color.getAlpha() * (1.0f / 255.0f));
        m_blendEnable.m_unk_44 = color;
    }
}

template<typename Driver, typename Functions> void CCommonGLDriver<Driver, Functions>::setCullFaceEnable(bool enable)
{
    if (m_blendEnable.m_unk_1 != enable) {
        flush();
        setGLEnable(GL_CULL_FACE, enable);
        m_blendEnable.m_unk_1 = enable;
    }
}

template<typename Driver, typename Functions> void CCommonGLDriver<Driver, Functions>::setCullFace(E_FACE_SIDE side)
{
    if (m_blendEnable.m_unk_14 != side) {
        flush();
        glCullFace(FaceCullingMap[side]);
        m_blendEnable.m_unk_14 = side;
    }
}

template<typename Driver, typename Functions> void CCommonGLDriver<Driver, Functions>::setFrontFace(E_FACE_WINDING winding)
{
    if (m_blendEnable.m_unk_18 != winding) {
        flush();
        glFrontFace(FaceWindingMap[m_unk_478 ? 1 - winding : winding]);
        m_blendEnable.m_unk_18 = winding;
    }
}

template<typename Driver, typename Functions> void CCommonGLDriver<Driver, Functions>::setDepthTestEnable(bool enable)
{
    if (m_blendEnable.m_unk_2 != enable) {
        flush();
        setGLEnable(GL_DEPTH_TEST, enable);
        m_blendEnable.m_unk_2 = enable;
    }
}

template<typename Driver, typename Functions> void CCommonGLDriver<Driver, Functions>::setDepthFunc(E_COMPARE_FUNC function)
{
    if (m_blendEnable.m_unk_1C != function) {
        flush();
        glDepthFunc(CompareFuncMap[function]);
        m_blendEnable.m_unk_1C = function;
    }
}

template<typename Driver, typename Functions> void CCommonGLDriver<Driver, Functions>::setDepthMask(bool enable)
{
    if (m_blendEnable.m_unk_3 != enable) {
        flush();
        glDepthMask(enable);
        m_blendEnable.m_unk_3 = enable;
    }
}

template<typename Driver, typename Functions> void CCommonGLDriver<Driver, Functions>::setClearDepth(float depth)
{
    if (depth != m_blendEnable.m_unk_48) {
        flush();
        glClearDepth(depth);
    }
}

template<typename Driver, typename Functions> void CCommonGLDriver<Driver, Functions>::setDepthRange(float nearValue, float farValue)
{
    if (nearValue != m_blendEnable.m_unk_4C || farValue != m_blendEnable.m_unk_50) {
        flush();
        glDepthRange(nearValue, farValue);
        m_blendEnable.m_unk_4C = nearValue;
        m_blendEnable.m_unk_50 = farValue;
    }
}

template<typename Driver, typename Functions> void CCommonGLDriver<Driver, Functions>::setDitherEnable(bool enable)
{
    if (m_blendEnable.m_unk_4 != enable) {
        flush();
        setGLEnable(GL_DITHER, enable);
        m_blendEnable.m_unk_4 = enable;
    }
}

template<typename Driver, typename Functions> void CCommonGLDriver<Driver, Functions>::setLineWidth(float width)
{
    if (width != m_blendEnable.m_unk_54) {
        flush();
        glLineWidth(width);
        m_blendEnable.m_unk_54 = width;
    }
}

template<typename Driver, typename Functions> void CCommonGLDriver<Driver, Functions>::setPointSize(float size)
{
    if (size != m_blendEnable.m_unk_58) {
        flush();
        glPointSize(size);
        m_blendEnable.m_unk_58 = size;
    }
}

template<typename Driver, typename Functions> void CCommonGLDriver<Driver, Functions>::setPolygonModeFront(E_POLYGON_MODE mode)
{
    if (m_blendEnable.m_unk_20 != mode) {
        flush();
        glPolygonMode(GL_FRONT, PolygonModeMap[mode]);
        m_blendEnable.m_unk_20 = mode;
    }
}

template<typename Driver, typename Functions> void CCommonGLDriver<Driver, Functions>::setPolygonModeBack(E_POLYGON_MODE mode)
{
    if (m_blendEnable.m_unk_24 != mode) {
        flush();
        glPolygonMode(GL_BACK, PolygonModeMap[mode]);
        m_blendEnable.m_unk_24 = mode;
    }
}

template<typename Driver, typename Functions> void CCommonGLDriver<Driver, Functions>::setPolygonOffsetFillEnable(bool enable)
{
    if (m_blendEnable.m_unk_8 != enable) {
        flush();
        setGLEnable(GL_POLYGON_OFFSET_FILL, enable);
        m_blendEnable.m_unk_8 = enable;
    }
}

template<typename Driver, typename Functions> void CCommonGLDriver<Driver, Functions>::setPolygonOffsetLineEnable(bool enable)
{
    if (m_blendEnable.m_unk_9 != enable) {
        flush();
        setGLEnable(GL_POLYGON_OFFSET_LINE, enable);
        m_blendEnable.m_unk_9 = enable;
    }
}

template<typename Driver, typename Functions> void CCommonGLDriver<Driver, Functions>::setPolygonOffsetPointEnable(bool enable)
{
    if (m_blendEnable.m_unk_A != enable) {
        flush();
        setGLEnable(GL_POLYGON_OFFSET_POINT, enable);
        m_blendEnable.m_unk_A = enable;
    }
}

template<typename Driver, typename Functions> void CCommonGLDriver<Driver, Functions>::setPolygonOffset(float factor, float units)
{
    if (factor != m_blendEnable.m_unk_5C || units != m_blendEnable.m_unk_60) {
        flush();
        glPolygonOffset(factor, units);
        m_blendEnable.m_unk_5C = factor;
        m_blendEnable.m_unk_60 = units;
    }
}

template<typename Driver, typename Functions> void CCommonGLDriver<Driver, Functions>::setSampleAlphaToCoverageEnable(bool enable)
{
    if (m_blendEnable.m_unk_C != enable) {
        flush();
        setGLEnable(GL_SAMPLE_ALPHA_TO_COVERAGE, enable);
        m_blendEnable.m_unk_C = enable;
    }
}

template<typename Driver, typename Functions> void CCommonGLDriver<Driver, Functions>::setSampleCoverageEnable(bool enable)
{
    if (m_blendEnable.m_unk_D != enable) {
        flush();
        setGLEnable(GL_SAMPLE_COVERAGE, enable);
        m_blendEnable.m_unk_D = enable;
    }
}

template<typename Driver, typename Functions> void CCommonGLDriver<Driver, Functions>::setSampleCoverageInvert(bool invert)
{
    if (m_blendEnable.m_unk_E != invert) {
        flush();
        glSampleCoverage(m_blendEnable.m_unk_64, invert);
        m_blendEnable.m_unk_E = invert;
    }
}

template<typename Driver, typename Functions> void CCommonGLDriver<Driver, Functions>::setSampleCoverageValue(float value)
{
    if (value != m_blendEnable.m_unk_64) {
        flush();
        glSampleCoverage(value, m_blendEnable.m_unk_E);
        m_blendEnable.m_unk_64 = value;
    }
}

template<typename Driver, typename Functions> void CCommonGLDriver<Driver, Functions>::setScissorEnable(bool enable)
{
    if (m_blendEnable.m_unk_F != enable) {
        flush();
        setGLEnable(GL_SCISSOR_TEST, enable);
        m_blendEnable.m_unk_F = enable;
    }
}

template<typename Driver, typename Functions> void CCommonGLDriver<Driver, Functions>::setScissor(const core::recti &area)
{
    const E_ORIENTATION orientation = getTargetOrientation(this);
    if (orientation != m_blendEnable.m_unk_78 || area != m_blendEnable.m_unk_68) {
        flush();
        int x, y, width, height;
        fixUpScreenArea(area, x, y, width, height, true, false);
        glScissor(x, y, width, height);
        m_blendEnable.m_unk_68 = area;
        m_blendEnable.m_unk_78 = orientation;
    }
}

template<typename Driver, typename Functions> void CCommonGLDriver<Driver, Functions>::setStencilTestEnable(bool enable)
{
    if (m_blendEnable.m_unk_10 != enable) {
        flush();
        setGLEnable(GL_STENCIL_TEST, enable);
        m_blendEnable.m_unk_10 = enable;
    }
}

template<typename Driver, typename Functions> void CCommonGLDriver<Driver, Functions>::setStencilFunc(E_COMPARE_FUNC compare)
{
    const unsigned int current = m_blendEnable.m_unk_2C.m_value;
    SPackedBytes function(current);
    function.set(0, compare);
    if (function.m_value != current) {
        flush();
        glStencilFunc(CompareFuncMap[function.get(0)], function.get(1), function.get(2));
        m_blendEnable.m_unk_2C.m_value = function.m_value;
    }
}

template<typename Driver, typename Functions> void CCommonGLDriver<Driver, Functions>::setStencilFuncRef(unsigned char reference)
{
    const unsigned int current = m_blendEnable.m_unk_2C.m_value;
    SPackedBytes function(current);
    function.set(1, reference);
    if (function.m_value != current) {
        flush();
        glStencilFunc(CompareFuncMap[function.get(0)], function.get(1), function.get(2));
        m_blendEnable.m_unk_2C.m_value = function.m_value;
    }
}

template<typename Driver, typename Functions> void CCommonGLDriver<Driver, Functions>::setStencilFuncMask(unsigned char mask)
{
    const unsigned int current = m_blendEnable.m_unk_2C.m_value;
    SPackedBytes function(current);
    function.set(2, mask);
    if (function.m_value != current) {
        flush();
        glStencilFunc(CompareFuncMap[function.get(0)], function.get(1), function.get(2));
        m_blendEnable.m_unk_2C.m_value = function.m_value;
    }
}

template<typename Driver, typename Functions> void CCommonGLDriver<Driver, Functions>::setStencilOpFail(E_STENCIL_OP fail)
{
    const unsigned int current = m_blendEnable.m_unk_30.m_value;
    SPackedBytes operation(current);
    operation.set(0, fail);
    if (operation.m_value != current) {
        flush();
        glStencilOp(StencilOpMap[operation.get(0)], StencilOpMap[operation.get(1)], StencilOpMap[operation.get(2)]);
        m_blendEnable.m_unk_30.m_value = operation.m_value;
    }
}

template<typename Driver, typename Functions> void CCommonGLDriver<Driver, Functions>::setStencilOpZFail(E_STENCIL_OP depthFail)
{
    const unsigned int current = m_blendEnable.m_unk_30.m_value;
    SPackedBytes operation(current);
    operation.set(1, depthFail);
    if (operation.m_value != current) {
        flush();
        glStencilOp(StencilOpMap[operation.get(0)], StencilOpMap[operation.get(1)], StencilOpMap[operation.get(2)]);
        m_blendEnable.m_unk_30.m_value = operation.m_value;
    }
}

template<typename Driver, typename Functions> void CCommonGLDriver<Driver, Functions>::setStencilOpZPass(E_STENCIL_OP pass)
{
    const unsigned int current = m_blendEnable.m_unk_30.m_value;
    SPackedBytes operation(current);
    operation.set(2, pass);
    if (operation.m_value != current) {
        flush();
        glStencilOp(StencilOpMap[operation.get(0)], StencilOpMap[operation.get(1)], StencilOpMap[operation.get(2)]);
        m_blendEnable.m_unk_30.m_value = operation.m_value;
    }
}

template<typename Driver, typename Functions> void CCommonGLDriver<Driver, Functions>::setStencilMask(unsigned char mask)
{
    if (m_blendEnable.m_unk_34 != mask) {
        flush();
        glStencilMask(mask);
        m_blendEnable.m_unk_34 = mask;
    }
}

template<typename Driver, typename Functions> void CCommonGLDriver<Driver, Functions>::setClearStencil(unsigned char value)
{
    if (m_blendEnable.m_unk_35 != value) {
        flush();
        glClearStencil(value);
        m_blendEnable.m_unk_35 = value;
    }
}

template<typename Driver, typename Functions> void CCommonGLDriver<Driver, Functions>::setViewportImpl(const core::recti &area)
{
    flush();
    const E_ORIENTATION orientation = getTargetOrientation(this);
    if (orientation == m_blendEnable.m_unk_8C && !(m_blendEnable.m_unk_7C != area))
        return;
    int x, y, width, height;
    if (!fixUpScreenArea(area, x, y, width, height, false, false))
        return;
    glViewport(x, y, width, height);
    if (m_unk_78 == 1 && (m_blendEnable.m_unk_7C.getWidth() != width || m_blendEnable.m_unk_7C.getHeight() != height))
        set2DProjection();
    m_blendEnable.m_unk_7C = area;
    m_blendEnable.m_unk_8C = orientation;
}

// scenes

template<typename Driver, typename Functions> bool CCommonGLDriver<Driver, Functions>::beginScene()
{
    IVideoDriver::beginScene();
    return true;
}

template<typename Driver, typename Functions> bool CCommonGLDriver<Driver, Functions>::endScene()
{
    flush();
    glFlush();
    IVideoDriver::endScene();
    return true;
}

template<typename Driver, typename Functions> bool CCommonGLDriver<Driver, Functions>::beginScene2D()
{
    flush();
    m_unk_138 = (m_unk_60 & 0x100) != 0;
    if (!m_unk_138)
        IVideoDriver::setOption(0x100, true);
    m_unk_32C = *getTransform(ETS_PROJECTION);
    m_unk_370 = *getTransform(ETS_WORLD);
    m_unk_3B4 = *getTransform(ETS_VIEW);
    setTransform(ETS_VIEW, core::IdentityMatrix);
    setTransform(ETS_WORLD, core::IdentityMatrix);
    m_unk_78 = 1;
    set2DProjection();
    return true;
}

template<typename Driver, typename Functions> bool CCommonGLDriver<Driver, Functions>::endScene2D()
{
    flush();
    if (!m_unk_138)
        IVideoDriver::setOption(0x100, false);
    m_unk_78 = 2;
    setTransform(ETS_WORLD, m_unk_370);
    setTransform(ETS_VIEW, m_unk_3B4);
    setTransform(ETS_PROJECTION, m_unk_32C);
    return true;
}

template<typename Driver, typename Functions> unsigned int CCommonGLDriver<Driver, Functions>::getMaximalPrimitiveCount() const
{
    return 0xffffffff;
}

template<typename Driver, typename Functions> bool CCommonGLDriver<Driver, Functions>::captureFramebufferImpl(const boost::intrusive_ptr<ITexture> &, const core::position2d<int> &, const core::recti &, unsigned char, E_TEXTURE_CUBE_MAP_FACE, bool)
{
    return false;
}

template<typename Driver, typename Functions> int CCommonGLDriver<Driver, Functions>::swapBuffers(int clearFlags)
{
    return static_cast<Driver *>(this)->swapBuffersImpl(clearFlags);
}

template<typename Driver, typename Functions> void CCommonGLDriver<Driver, Functions>::clearBuffers(int flags)
{
    flush();
    unsigned int mask = 0;
    if (flags & 1) {
        mask = GL_COLOR_BUFFER_BIT;
    }
    const bool depthMask = m_blendEnable.m_unk_3;
    if (flags & 2) {
        if (!depthMask) {
            glDepthMask(true);
        }
        mask |= GL_DEPTH_BUFFER_BIT;
    }
    const unsigned char stencilMask = m_blendEnable.m_unk_34;
    if (flags & 4) {
        if (stencilMask != 0xff) {
            glStencilMask(0xff);
        }
        mask |= GL_STENCIL_BUFFER_BIT;
    }

    bool scissor = m_blendEnable.m_unk_F;
    bool scissorEnabled = scissor;
    if (m_unk_110 & 1) {
        // the borders around the picture have to become black once
        if (scissorEnabled) {
            glDisable(GL_SCISSOR_TEST);
        }
        SColor color;
        color = reinterpret_cast<const SColor &>(m_blendEnable.m_unk_44);
        if (color.Red || color.Green || color.Blue) {
            glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
            glClear(GL_COLOR_BUFFER_BIT);
            glClearColor(color.Red / 255.0f, color.Green / 255.0f, color.Blue / 255.0f, color.Alpha / 255.0f);
        } else {
            glClear(GL_COLOR_BUFFER_BIT);
        }
        m_unk_110 &= ~1;
        scissor = false;
    }

    if (mask) {
        if (m_unk_A0.size() == 1) {
            const CFramebuffer *framebuffer = static_cast<const CFramebuffer *>(m_unk_A0.back().get());
            if (framebuffer->m_unk_34.Width || framebuffer->m_unk_34.Height) {
                if (!scissor) {
                    glEnable(GL_SCISSOR_TEST);
                    scissor = true;
                }
                setScissor(m_unk_A0.back()->m_unk_1C);
            }
        }
        glClear(mask);
    }
    if (scissor != scissorEnabled) {
        setGLEnable(GL_SCISSOR_TEST, scissorEnabled);
    }
    if (!depthMask) {
        glDepthMask(false);
    }
    if (stencilMask != 0xff) {
        glStencilMask(stencilMask);
    }
}

template<typename Driver, typename Functions> boost::intrusive_ptr<CImage> CCommonGLDriver<Driver, Functions>::createScreenShot()
{
    flush();
    SScopedDriverOrientation orientation;
    if (m_unk_A0.size() == 1)
        orientation.reset(this, EO_0);

    boost::intrusive_ptr<CImage> image(new CImage(EPF_R8_G8_B8, m_unk_A0.back()->m_unk_C));
    unsigned char *upper = reinterpret_cast<unsigned char *>(image->m_unk_8);
    if (!upper)
        return 0;

    core::recti area(core::position2d<int>(0, 0), m_unk_A0.back()->m_unk_C);
    screen2Device(area);
    glReadPixels(area.UpperLeftCorner.X, area.UpperLeftCorner.Y, area.getWidth(), area.getHeight(), GL_RGB, GL_UNSIGNED_BYTE, upper);

    // OpenGL starts with the lowest row
    const int pitch = image->m_unk_18;
    unsigned char *lower = upper + (image->m_unk_10.Height - 1) * pitch;
    core::SScopedProcessArray<unsigned char> row(pitch);
    const int height = image->m_unk_10.Height;
    unsigned char *top = upper;
    for (int y = 0; y < height; y += 2) {
        memcpy(row.get(), top, pitch);
        memcpy(top, lower, pitch);
        memcpy(lower, row.get(), pitch);
        top += pitch;
        lower -= pitch;
    }
    return image;
}

template<typename Driver, typename Functions> void CCommonGLDriver<Driver, Functions>::draw2DRectangle(const core::recti &destination, const core::recti &source, const SColor *colors, const core::recti *clipArea)
{
    boost::intrusive_ptr<ITexture> texture;
    const unsigned short id = m_unk_C4->m_unk_4->getParameterID(static_cast<E_SHADER_PARAMETER_TYPE>(2), 0);
    reinterpret_cast<const detail::IMaterialParameters<CMaterial, ISharedMemoryBlockHeader<CMaterial> > *>(m_unk_C4)->getParameter(id, 0, texture);
    if (texture) {
        const float inverseWidth = 1.0f / texture->m_unk_C.Width;
        const float inverseHeight = 1.0f / texture->m_unk_C.Height;
        core::rectf coordinates(source.UpperLeftCorner.X * inverseWidth, source.UpperLeftCorner.Y * inverseHeight,
                                source.LowerRightCorner.X * inverseWidth, source.LowerRightCorner.Y * inverseHeight);
        core::recti area(destination);
        if (!clipArea || clip(area, coordinates, *clipArea, 0))
            drawQuads(area, coordinates, colors);
    } else {
        core::recti area(destination);
        if (clipArea)
            area.clipAgainst(*clipArea);
        drawQuads(area, core::rectf(0.0f, 0.0f, 0.0f, 0.0f), colors);
    }
}

// drawing

template<typename Driver, typename Functions> void CCommonGLDriver<Driver, Functions>::commitMaterialRenderer(CMaterialRenderer *renderer)
{
    detail::apply<true>(renderer->m_unk_18[m_unk_D0].m_renderPass->getRenderState(), this);
    renderer->m_unk_18[m_unk_D0].m_renderPass->m_unk_30 = false;
}

template<typename Driver, typename Functions> void CCommonGLDriver<Driver, Functions>::commitCurrentMaterialImpl(unsigned char pass)
{
    detail::applyRenderStates(m_unk_C4, m_unk_D0, pass, this);
    const CGLSLShader *shader = static_cast<const CGLSLShader *>(m_unk_C4->m_unk_4->getRenderPass(m_unk_D0, pass).m_shader.get());
    if (read_again(m_cglslShader) != shader) {
        glUseProgram(shader->m_unk_38);
        m_cglslShader = shader;
    }
    static_cast<Driver *>(this)->commitCurrentMaterialDirectParameters(pass);
}

template<typename Driver, typename Functions> void CCommonGLDriver<Driver, Functions>::commitCurrentMaterial()
{
    commitCurrentMaterialImpl(0);
}

template<typename Driver, typename Functions> void CCommonGLDriver<Driver, Functions>::commitPassParameters(unsigned char pass, const CVertexStreams *streams, const unsigned char *attributeMap)
{
    if (pass)
        commitCurrentMaterialImpl(pass);
    static_cast<Driver *>(this)->commitCurrentMaterialIndirectParameters(pass, streams, attributeMap);
}

template<typename Driver, typename Functions> bool CCommonGLDriver<Driver, Functions>::drawImpl(const boost::intrusive_ptr<const CVertexStreams> &streams, const CPrimitiveStream &primitives, CDriverBinding **)
{
    m_unk_110 |= 2;
    if (m_unk_78 == 1) {
        ++m_unk_58;
    } else {
        ++m_unk_54;
        m_unk_78 = 2;
    }
    m_unk_50 += primitives.getPrimitiveCount();

    bool result = true;
    const unsigned char *indices = reinterpret_cast<const unsigned char *>(setBuffer(primitives.m_buffer.get()));
    for (unsigned char pass = 0, passCount = m_unk_C4->m_unk_4->m_unk_18[m_unk_D0].m_unk_4; pass < passCount; ++pass) {
        const CVertexStreams *s = streams.get();
        const unsigned char *attributeMap = !m_unk_C0 ? makeDefaultAttributeMap(s, DefaultAttribMap) : reinterpret_cast<const unsigned char *>(&m_unk_C0[pass]->m_unk_4);
        commitPassParameters(pass, streams.get(), attributeMap);
        static_cast<Driver *>(this)->setupArrays(m_cglslShader, streams.get(), attributeMap);
        result &= detail::drawPrimitives<Driver>(primitives, m_blendEnable.m_unk_20, indices);
    }
    m_unk_110 &= ~2;
    return result;
}

// start

inline void enableFeatures(int &features, unsigned int added)
{
    features = static_cast<int>(static_cast<unsigned int>(features) | added);
}

// like SPixelFormat::set, but -1 stands for a render buffer format that is not there
inline void setWithRenderBuffer(CCommonGLDriverBase::SPixelFormat &f, E_PIXEL_FORMAT textureFormat, E_PIXEL_FORMAT renderTargetFormat, int internalFormat, int format, int type, unsigned int renderBufferFormat)
{
    f.m_textureFormat = textureFormat;
    f.m_renderTargetFormat = renderTargetFormat;
    f.m_internalFormat = internalFormat;
    f.m_format = format;
    f.m_type = type;
    f.m_renderBufferFormat = renderBufferFormat != static_cast<unsigned int>(-1) ? renderBufferFormat : 0;
}

template<typename Driver, typename Functions> bool CCommonGLDriver<Driver, Functions>::genericDriverInit(const core::dimension2di &size, bool)
{
    {
        const char *version = reinterpret_cast<const char *>(glGetString(GL_VERSION));
        while (!isdigit(*version))
            ++version;
        unsigned int major = 0;
        unsigned int minor = 0;
        if (sscanf(version, "%u.%u", &major, &minor) > 0)
            major *= 100;
        m_unk_47C = major + minor;
    }
    if (m_unk_47C >= 200)
        os::Printer::log("    OpenGL driver version is 2.0 or better.", static_cast<ELOG_LEVEL>(1));
    else
        os::Printer::log("    Warning: OpenGL driver version is not 2.0 or better.", static_cast<ELOG_LEVEL>(2));
    if (!static_cast<Driver *>(this)->doVersionCheck(m_unk_47C))
        return false;

    initExtensions(glGetString(GL_EXTENSIONS));

    if (hasExtension(EGE_GL_EXT_TEXTURE_FILTER_ANISOTROPIC)) {
        glGetFloatv(GL_MAX_TEXTURE_MAX_ANISOTROPY, &m_unk_480);
        if (m_unk_480 == 0.0f) {
            glGetFloatv(GL_MAX_TEXTURE_MAX_ANISOTROPY, &m_unk_480);
            if (m_unk_480 == 0.0f)
                m_unk_480 = 2.0f;
        }
    }
    int textureUnits = 0;
    glGetIntegerv(GL_MAX_TEXTURE_IMAGE_UNITS, &textureUnits);
    m_unk_24 = core::min_(static_cast<unsigned int>(textureUnits), 8u);

    enableFeatures(m_unk_74, EDF_DRAW_BUFFERS | EDF_TEXTURE);
    if (m_unk_24 > 1)
        enableFeatures(m_unk_74, EDF_MULTI_TEXTURE);
    if (hasExtension(EGE_GL_EXT_FRAMEBUFFER_OBJECT) || hasExtension(EGE_GL_ARB_FRAMEBUFFER_OBJECT) || hasExtension(EGE_GL_OES_FRAMEBUFFER_OBJECT))
        enableFeatures(m_unk_74, EDF_RENDER_TO_TEXTURE | EDF_MIPMAP_GENERATION);
    int stencilBits = 0;
    glGetIntegerv(GL_STENCIL_BITS, &stencilBits);
    enableFeatures(m_unk_74, 0x18);
    if (hasExtension(EGE_GL_ARB_TEXTURE_NON_POWER_OF_TWO) || hasExtension(EGE_GL_OES_TEXTURE_NPOT) || hasExtension(EGE_GL_APPLE_TEXTURE_2_D_LIMITED_NPOT))
        enableFeatures(m_unk_74, EDF_TEXTURE_NON_POWER_OF_TWO);
    if (hasExtension(EGE_GL_EXT_TEXTURE3_D) || hasExtension(EGE_GL_OES_TEXTURE_3_D))
        enableFeatures(m_unk_74, EDF_CUBE_MAP_THIRD_WRAP);
    enableFeatures(m_unk_74, 0x100);
    if (hasExtension(EGE_GL_ARB_TEXTURE_RECTANGLE) || hasExtension(EGE_GL_NV_TEXTURE_RECTANGLE))
        enableFeatures(m_unk_74, EDF_TEXTURE_RECTANGLE);
    enableFeatures(m_unk_74, 0x5000);
    if (hasExtension(EGE_GL_EXT_TEXTURE_FILTER_ANISOTROPIC))
        enableFeatures(m_unk_74, EDF_TEXTURE_ANISOTROPY);
    enableFeatures(m_unk_74, EDF_BLEND_EQUATION | 0x1280000);

    if (m_unk_74 & EDF_RENDER_TO_TEXTURE) {
        int attachments;
        glGetIntegerv(GL_MAX_COLOR_ATTACHMENTS, &attachments);
        m_unk_479 = std::min(std::max(static_cast<unsigned char>(1), static_cast<unsigned char>(attachments)), static_cast<unsigned char>(4));
    } else {
        m_unk_479 = 1;
    }

    m_unk_484[EPF_L8].set(EPF_L8, EPF_L8, GL_LUMINANCE8, GL_LUMINANCE, GL_UNSIGNED_BYTE, GL_LUMINANCE);
    m_unk_484[EPF_L16].set(EPF_L16, EPF_L8, GL_LUMINANCE16, GL_LUMINANCE, GL_UNSIGNED_SHORT, 0);
    m_unk_484[EPF_A8].set(EPF_A8, EPF_R8_G8_B8_A8, GL_ALPHA8, GL_ALPHA, GL_UNSIGNED_BYTE, 0);
    m_unk_484[EPF_A8_L8].set(EPF_L8_A8, EPF_L8_A8, -1, -1, -1, 0);
    m_unk_484[EPF_L8_A8].set(EPF_L8_A8, EPF_L8_A8, GL_LUMINANCE_ALPHA, GL_LUMINANCE_ALPHA, GL_UNSIGNED_BYTE, GL_LUMINANCE_ALPHA);
    m_unk_484[EPF_R5_G6_B5].set(EPF_R5_G6_B5, EPF_R8_G8_B8_A8, GL_RGB, GL_RGB, GL_UNSIGNED_SHORT_5_6_5, 0);
    m_unk_484[EPF_A4_R4_G4_B4].set(EPF_A4_R4_G4_B4, EPF_R8_G8_B8_A8, GL_RGBA4, GL_BGRA, GL_UNSIGNED_SHORT_4_4_4_4_REV, 0);
    m_unk_484[EPF_R4_G4_B4_A4].set(EPF_R4_G4_B4_A4, EPF_R8_G8_B8_A8, GL_RGBA4, GL_RGBA, GL_UNSIGNED_SHORT_4_4_4_4, 0);
    m_unk_484[EPF_A1_R5_G5_B5].set(EPF_A1_R5_G5_B5, EPF_R8_G8_B8_A8, GL_RGB5_A1, GL_BGRA, GL_UNSIGNED_SHORT_1_5_5_5_REV, 0);
    m_unk_484[EPF_R5_G5_B5_A1].set(EPF_R5_G5_B5_A1, EPF_R8_G8_B8_A8, GL_RGB5_A1, GL_RGBA, GL_UNSIGNED_SHORT_5_5_5_1, 0);
    m_unk_484[EPF_R8_G8_B8].set(EPF_R8_G8_B8, EPF_R8_G8_B8, GL_RGB, GL_RGB, GL_UNSIGNED_BYTE, GL_RGB);
    m_unk_484[EPF_B8_G8_R8].set(EPF_B8_G8_R8, EPF_R8_G8_B8, GL_RGB, GL_BGR, GL_UNSIGNED_BYTE, 0);
    m_unk_484[EPF_A8_R8_G8_B8].set(EPF_A8_R8_G8_B8, EPF_R8_G8_B8_A8, GL_RGBA, GL_BGRA, GL_UNSIGNED_INT_8_8_8_8, 0);
    m_unk_484[EPF_B8_G8_R8_A8].set(EPF_B8_G8_R8_A8, EPF_R8_G8_B8_A8, GL_RGBA, GL_BGRA, GL_UNSIGNED_BYTE, 0);
    m_unk_484[EPF_R8_G8_B8_A8].set(EPF_R8_G8_B8_A8, EPF_R8_G8_B8_A8, GL_RGBA8, GL_RGBA, GL_UNSIGNED_BYTE, GL_RGBA);
    m_unk_484[EPF_A8_B8_G8_R8].set(EPF_A8_B8_G8_R8, EPF_R8_G8_B8_A8, GL_RGBA, GL_RGBA, GL_UNSIGNED_INT_8_8_8_8, 0);
    m_unk_484[EPF_A2_B10_G10_R10].set(EPF_A2_B10_G10_R10, EPF_R8_G8_B8_A8, GL_RGB10_A2, GL_RGBA, GL_UNSIGNED_INT_2_10_10_10_REV, 0);

    m_unk_484[EPF_COMPRESSED_RGB_S3_TC_DXT1].set((hasExtension(EGE_GL_EXT_TEXTURE_COMPRESSION_DXT1) || hasExtension(EGE_GL_EXT_TEXTURE_COMPRESSION_S3TC)) ? EPF_COMPRESSED_RGB_S3_TC_DXT1 : EPF_R5_G6_B5,
        EPF_R8_G8_B8_A8,
        (hasExtension(EGE_GL_EXT_TEXTURE_COMPRESSION_DXT1) || hasExtension(EGE_GL_EXT_TEXTURE_COMPRESSION_S3TC)) ? GL_COMPRESSED_RGB_S3TC_DXT1 : 0,
        0,
        0,
        0);
    m_unk_484[EPF_COMPRESSED_RGBA_S3_TC_DXT1].set((hasExtension(EGE_GL_EXT_TEXTURE_COMPRESSION_DXT1) || hasExtension(EGE_GL_EXT_TEXTURE_COMPRESSION_S3TC)) ? EPF_COMPRESSED_RGBA_S3_TC_DXT1 : EPF_R5_G5_B5_A1,
        EPF_R8_G8_B8_A8,
        (hasExtension(EGE_GL_EXT_TEXTURE_COMPRESSION_DXT1) || hasExtension(EGE_GL_EXT_TEXTURE_COMPRESSION_S3TC)) ? GL_COMPRESSED_RGBA_S3TC_DXT1 : 0,
        0,
        0,
        0);
    m_unk_484[EPF_COMPRESSED_RGBA_S3_TC_DXT3].set(hasExtension(EGE_GL_EXT_TEXTURE_COMPRESSION_S3TC) ? EPF_COMPRESSED_RGBA_S3_TC_DXT3 : EPF_R8_G8_B8_A8,
        EPF_R8_G8_B8_A8,
        hasExtension(EGE_GL_EXT_TEXTURE_COMPRESSION_S3TC) ? GL_COMPRESSED_RGBA_S3TC_DXT3 : 0,
        0,
        0,
        0);
    m_unk_484[EPF_COMPRESSED_RGBA_S3_TC_DXT5].set(hasExtension(EGE_GL_EXT_TEXTURE_COMPRESSION_S3TC) ? EPF_COMPRESSED_RGBA_S3_TC_DXT5 : EPF_R8_G8_B8_A8,
        EPF_R8_G8_B8_A8,
        hasExtension(EGE_GL_EXT_TEXTURE_COMPRESSION_S3TC) ? GL_COMPRESSED_RGBA_S3TC_DXT5 : 0,
        0,
        0,
        0);
    m_unk_484[EPF_COMPRESSED_RGB_PVRTC_2_BPP].set(EPF_R8_G8_B8_A8, EPF_R8_G8_B8_A8, 0, 0, 0, 0);
    m_unk_484[EPF_COMPRESSED_RGBA_PVRTC_2_BPP].set(EPF_R8_G8_B8_A8, EPF_R8_G8_B8_A8, 0, 0, 0, 0);
    m_unk_484[EPF_COMPRESSED_RGB_PVRTC_4_BPP].set(EPF_R8_G8_B8_A8, EPF_R8_G8_B8_A8, 0, 0, 0, 0);
    m_unk_484[EPF_COMPRESSED_RGBA_PVRTC_4_BPP].set(EPF_R8_G8_B8_A8, EPF_R8_G8_B8_A8, 0, 0, 0, 0);

    m_unk_484[EPF_RGB16_F].set((hasExtension(EGE_GL_ARB_TEXTURE_FLOAT) && (hasExtension(EGE_GL_ARB_HALF_FLOAT_PIXEL) || hasExtension(EGE_GL_NV_HALF_FLOAT))) || hasExtension(EGE_GL_OES_TEXTURE_HALF_FLOAT) ? EPF_RGB16_F : hasExtension(EGE_GL_OES_TEXTURE_FLOAT) ? EPF_RGB32_F : EPF_R8_G8_B8_A8,
        hasExtension(EGE_GL_EXT_FRAMEBUFFER_OBJECT) ? EPF_RGB32_F : EPF_R8_G8_B8,
        (hasExtension(EGE_GL_ARB_TEXTURE_FLOAT) && (hasExtension(EGE_GL_ARB_HALF_FLOAT_PIXEL) || hasExtension(EGE_GL_NV_HALF_FLOAT))) ? GL_RGB16F : 0,
        (hasExtension(EGE_GL_ARB_TEXTURE_FLOAT) && (hasExtension(EGE_GL_ARB_HALF_FLOAT_PIXEL) || hasExtension(EGE_GL_NV_HALF_FLOAT))) ? GL_RGB : 0,
        hasExtension(EGE_GL_ARB_TEXTURE_FLOAT) ? hasExtension(EGE_GL_ARB_HALF_FLOAT_PIXEL) ? GL_HALF_FLOAT : hasExtension(EGE_GL_NV_HALF_FLOAT) ? GL_HALF_FLOAT : 0 : 0,
        0);
    m_unk_484[EPF_RGBA16_F].set((hasExtension(EGE_GL_ARB_TEXTURE_FLOAT) && (hasExtension(EGE_GL_ARB_HALF_FLOAT_PIXEL) || hasExtension(EGE_GL_NV_HALF_FLOAT))) || hasExtension(EGE_GL_OES_TEXTURE_HALF_FLOAT) ? EPF_RGBA16_F : hasExtension(EGE_GL_OES_TEXTURE_FLOAT) ? EPF_RGBA32_F : EPF_R8_G8_B8_A8,
        hasExtension(EGE_GL_EXT_FRAMEBUFFER_OBJECT) ? EPF_RGBA32_F : EPF_R8_G8_B8_A8,
        (hasExtension(EGE_GL_ARB_TEXTURE_FLOAT) && (hasExtension(EGE_GL_ARB_HALF_FLOAT_PIXEL) || hasExtension(EGE_GL_NV_HALF_FLOAT))) ? GL_RGBA16F : 0,
        (hasExtension(EGE_GL_ARB_TEXTURE_FLOAT) && (hasExtension(EGE_GL_ARB_HALF_FLOAT_PIXEL) || hasExtension(EGE_GL_NV_HALF_FLOAT))) ? GL_RGBA : 0,
        hasExtension(EGE_GL_ARB_TEXTURE_FLOAT) ? hasExtension(EGE_GL_ARB_HALF_FLOAT_PIXEL) ? GL_HALF_FLOAT : hasExtension(EGE_GL_NV_HALF_FLOAT) ? GL_HALF_FLOAT : 0 : 0,
        0);
    m_unk_484[EPF_RGB32_F].set(hasExtension(EGE_GL_ARB_TEXTURE_FLOAT) || hasExtension(EGE_GL_OES_TEXTURE_FLOAT) ? EPF_RGBA32_F : hasExtension(EGE_GL_OES_TEXTURE_HALF_FLOAT) ? EPF_RGBA16_F : EPF_R8_G8_B8_A8,
        hasExtension(EGE_GL_EXT_FRAMEBUFFER_OBJECT) ? EPF_RGB32_F : EPF_R8_G8_B8_A8,
        hasExtension(EGE_GL_ARB_TEXTURE_FLOAT) || !hasExtension(EGE_GL_OES_TEXTURE_FLOAT) ? hasExtension(EGE_GL_ARB_TEXTURE_FLOAT) ? GL_RGB32F : 0 : 0,
        hasExtension(EGE_GL_ARB_TEXTURE_FLOAT) || hasExtension(EGE_GL_OES_TEXTURE_FLOAT) ? GL_RGB : 0,
        hasExtension(EGE_GL_ARB_TEXTURE_FLOAT) || hasExtension(EGE_GL_OES_TEXTURE_FLOAT) ? GL_FLOAT : 0,
        0);
    m_unk_484[EPF_RGBA32_F].set((hasExtension(EGE_GL_ARB_TEXTURE_FLOAT) || hasExtension(EGE_GL_OES_TEXTURE_FLOAT)) ? EPF_RGBA32_F : hasExtension(EGE_GL_OES_TEXTURE_HALF_FLOAT) ? EPF_RGBA16_F : EPF_R8_G8_B8_A8,
        hasExtension(EGE_GL_EXT_FRAMEBUFFER_OBJECT) ? EPF_RGBA32_F : EPF_R8_G8_B8_A8,
        (hasExtension(EGE_GL_ARB_TEXTURE_FLOAT) || hasExtension(EGE_GL_OES_TEXTURE_FLOAT)) ? GL_RGBA32F : 0,
        (hasExtension(EGE_GL_ARB_TEXTURE_FLOAT) || hasExtension(EGE_GL_OES_TEXTURE_FLOAT)) ? GL_RGBA : 0,
        (hasExtension(EGE_GL_ARB_TEXTURE_FLOAT) || hasExtension(EGE_GL_OES_TEXTURE_FLOAT)) ? GL_FLOAT : 0,
        0);

    m_unk_484[EPF_DEPTH16].set(EPF_DEPTH16, EPF_DEPTH16, GL_DEPTH_COMPONENT16, GL_DEPTH_COMPONENT, GL_UNSIGNED_SHORT, GL_DEPTH_COMPONENT16);
    m_unk_484[EPF_DEPTH24].set(EPF_DEPTH24, EPF_DEPTH24, GL_DEPTH_COMPONENT24, GL_DEPTH_COMPONENT, GL_UNSIGNED_INT, GL_DEPTH_COMPONENT24);
    m_unk_484[EPF_DEPTH32].set(EPF_DEPTH32, EPF_DEPTH32, GL_DEPTH_COMPONENT32, GL_DEPTH_COMPONENT, GL_UNSIGNED_INT, GL_DEPTH_COMPONENT32);
    setWithRenderBuffer(m_unk_484[EPF_DEPTH24_STENCIL8], (hasExtension(EGE_GL_EXT_PACKED_DEPTH_STENCIL) || hasExtension(EGE_GL_NV_PACKED_DEPTH_STENCIL)) && ((hasExtension(EGE_GL_EXT_PACKED_DEPTH_STENCIL) || hasExtension(EGE_GL_NV_PACKED_DEPTH_STENCIL)) || !hasExtension(EGE_GL_OES_PACKED_DEPTH_STENCIL)) ? EPF_DEPTH24_STENCIL8 : UnknownPixelFormat,
        !(hasExtension(EGE_GL_EXT_PACKED_DEPTH_STENCIL) || hasExtension(EGE_GL_NV_PACKED_DEPTH_STENCIL) || hasExtension(EGE_GL_OES_PACKED_DEPTH_STENCIL)) ? UnknownPixelFormat : EPF_DEPTH24_STENCIL8,
        hasExtension(EGE_GL_EXT_PACKED_DEPTH_STENCIL) ? GL_DEPTH24_STENCIL8 : hasExtension(EGE_GL_NV_PACKED_DEPTH_STENCIL) ? GL_DEPTH24_STENCIL8 : 0,
        !(hasExtension(EGE_GL_EXT_PACKED_DEPTH_STENCIL) || hasExtension(EGE_GL_NV_PACKED_DEPTH_STENCIL)) ? 0 : GL_DEPTH_STENCIL,
        hasExtension(EGE_GL_EXT_PACKED_DEPTH_STENCIL) ? GL_UNSIGNED_INT_24_8 : hasExtension(EGE_GL_NV_PACKED_DEPTH_STENCIL) ? GL_UNSIGNED_INT_24_8 : 0,
        hasExtension(EGE_GL_EXT_PACKED_DEPTH_STENCIL) || hasExtension(EGE_GL_NV_PACKED_DEPTH_STENCIL) || hasExtension(EGE_GL_OES_PACKED_DEPTH_STENCIL) ? GL_DEPTH24_STENCIL8 : -1);
    m_unk_484[EPF_STENCIL1].set(UnknownPixelFormat, EPF_STENCIL1, 0, 0, 0, GL_STENCIL_INDEX1);
    m_unk_484[EPF_STENCIL4].set(UnknownPixelFormat, EPF_STENCIL4, 0, 0, 0, GL_STENCIL_INDEX4);
    m_unk_484[EPF_STENCIL8].set(UnknownPixelFormat, EPF_STENCIL8, 0, 0, 0, GL_STENCIL_INDEX8);

    os::Printer::log("Driver informations:", static_cast<ELOG_LEVEL>(1));
    m_unk_8 = reinterpret_cast<const char *>(glGetString(GL_VERSION));
    if (m_unk_8.find("OpenGL ") == core::stringc::npos)
        m_unk_8 = "OpenGL " + m_unk_8;
    os::Printer::log("    Driver ", m_unk_8.c_str(), static_cast<ELOG_LEVEL>(1));
    const char *renderer = reinterpret_cast<const char *>(glGetString(GL_RENDERER));
    const char *vendor = reinterpret_cast<const char *>(glGetString(GL_VENDOR));
    if (renderer && vendor) {
        os::Printer::log("    Renderer ", renderer, static_cast<ELOG_LEVEL>(1));
        os::Printer::log("    Vendor ", vendor, static_cast<ELOG_LEVEL>(1));
        m_unk_C = vendor;
    }

    unsigned short textureCount = 8;
    unsigned short attributeCount = 8;
    init(core::min_<unsigned short>(textureCount, attributeCount), 8, stencilBits);
    boost::intrusive_ptr<IRenderTarget> framebuffer(new CFramebuffer(this, size));
    pushRenderTarget(framebuffer);
    glPixelStorei(GL_PACK_ALIGNMENT, 1);
    if (!static_cast<Driver *>(this)->driverInit(size))
        return false;
    for (int type = 0; type != 5; ++type) {
        if (BufferTypeMap[type])
            glBindBuffer(BufferTypeMap[type], m_commonState.m_unk_22C[type]);
    }
    restoreShadowState();
    clearBuffers(1);
    initImplementationDependentData();
    return true;
}

template<typename Driver, typename Functions> CCommonGLDriver<Driver, Functions>::~CCommonGLDriver()
{
}

// programmable driver

template<typename Handler> CProgrammableGLDriver<Handler>::CProgrammableGLDriver(IDevice *device)
    : CCommonGLDriver<CProgrammableGLDriver<Handler>, detail::CProgrammableGLFunctionPointerSet>(device, new CGLSLShaderManager), m_unk_794(0), m_unk_D2C(0xffffffff)
{
}

template<typename Handler> CProgrammableGLDriver<Handler>::~CProgrammableGLDriver()
{
}

template<typename Handler> int CProgrammableGLDriver<Handler>::getMaxUserClipPlanes() const
{
    return MAX_CLIP_PLANES;
}

template<typename Handler> E_DRIVER_TYPE CProgrammableGLDriver<Handler>::getDriverType() const
{
    return static_cast<E_DRIVER_TYPE>(DRIVER_TYPE);
}

template<typename Handler> bool CProgrammableGLDriver<Handler>::swapBuffersImpl(int clearFlags)
{
    if (clearFlags)
        this->clearBuffers(clearFlags);
    return true;
}

template<typename Handler> bool CProgrammableGLDriver<Handler>::driverInit(const core::dimension2di &)
{
    this->initShaderHandler(this->m_shaderManager.get());
    int attributeCount;
    glGetIntegerv(GL_MAX_VERTEX_ATTRIBS, &attributeCount);
    m_unk_794 = attributeCount;
    this->m_unk_78 = 2;
    return true;
}

template<typename Handler> void CProgrammableGLDriver<Handler>::onShaderDestroyed(IShader *shader)
{
    if (this->m_cglslShader == shader)
        IVideoDriver::onShaderDestroyed(shader);
}

template<typename Handler> void CProgrammableGLDriver<Handler>::onMaterialDestroyed(CMaterial *material)
{
    IVideoDriver::onMaterialDestroyed(material);
}

template<typename Handler> void CProgrammableGLDriver<Handler>::setTransform(E_TRANSFORMATION_STATE state, const core::matrix4 &matrix)
{
    this->m_unk_260[state] = matrix;
    switch (state) {
    case ETS_VIEW:
        this->flush();
        m_unk_798[ETS_VIEW] = matrix;
        m_unk_D2C |= ViewDependentMatrices;
        break;
    case ETS_WORLD:
        m_unk_798[ETS_WORLD] = matrix;
        m_unk_D2C |= WorldDependentMatrices;
        break;
    case ETS_PROJECTION: {
        this->flush();
        core::matrix4 projection(matrix);
        this->fixUpProjectionMatrix(projection);
        m_unk_798[ETS_PROJECTION] = projection;
        m_unk_D2C |= ProjectionDependentMatrices;
        break;
    }
    }
}

template<typename Handler> void CProgrammableGLDriver<Handler>::restoreShadowState()
{
    this->restoreRenderState();
    if (this->m_cglslShader) {
        glUseProgram(this->m_cglslShader->m_unk_38);
        const unsigned short count = std::min(32, m_unk_794);
        for (unsigned short index = 0; isDifferent(index, count); ++index) {
            if (this->m_commonState.m_unk_248 & (1 << index))
                glEnableVertexAttribArray(index);
            else
                glDisableVertexAttribArray(index);
        }
        for (unsigned short index = count; index < m_unk_794; ++index)
            glDisableVertexAttribArray(index);
    }
    this->disableTextures(0);
    if (this->m_unk_C4)
        commitCurrentMaterialDirectParameters(0);
}

template<typename Handler> void CProgrammableGLDriver<Handler>::setupArrays(const CGLSLShader *shader, const CVertexStreams *streams, const unsigned char *attributeMap)
{
    const SShaderVertexAttributeDef *attribute = shader->m_unk_10;
    const char *base = 0;
    unsigned int enabled = 0;
    const SShaderVertexAttributeDef *end = shader->m_unk_10 + shader->m_unk_28;
    const IBuffer *currentBuffer = 0;
    for (; attribute != end; ++attribute) {
        const unsigned short type = attribute->m_type;
        const unsigned short index = attribute->m_index;
        const SVertexStream *stream = 0;
        IBuffer *buffer = 0;
        if (attributeMap[type] != 0xff) {
            stream = &streams->getStreams()[attributeMap[type]];
            buffer = stream->m_unk_0.get();
        }
        if (buffer && (buffer->m_unk_11 != SystemMemoryUsage || buffer->m_vertex)) {
            if (buffer != currentBuffer)
                base = reinterpret_cast<const char *>(this->setBuffer(buffer));
            const unsigned short componentType = stream->m_unk_A;
            const int offset = stream->m_unk_4;
            const unsigned short stride = stream->m_unk_E;
            bool normalized = false;
            if (componentType != 6)
                normalized = ((1 << type) & NormalizedAttributes) != 0;
            glVertexAttribPointer(index, stream->m_unk_C, VertexAttributeTypeMap[componentType], normalized, stride, base + offset);
            enabled |= 1 << index;
            currentBuffer = buffer;
        } else {
            const float *value = DefaultAttributeValue[type];
            glVertexAttrib4f(index, value[0], value[1], value[2], value[3]);
        }
    }

    unsigned int changed = enabled ^ this->m_commonState.m_unk_248;
    for (int index = 0; changed; ++index) {
        const unsigned int bit = 1 << index;
        if (changed & bit) {
            if (enabled & bit)
                glEnableVertexAttribArray(index);
            else
                glDisableVertexAttribArray(index);
            changed &= ~bit;
        }
    }
    this->m_commonState.m_unk_248 = enabled;
}

template<typename Handler> void CProgrammableGLDriver<Handler>::commitLightParameter(const CGLSLShader *, const CLight *light, const SShaderParameterDef &def)
{
    if (!light)
        return;
    const float *value;
    float position[4];
    switch (def.m_type) {
    case LightPosition:
        if (light->m_type != ELT_DIRECTIONAL) {
            const float *matrix = light->m_transformationSource.m_unk_0->M;
            const float pz = matrix[14];
            const float py = matrix[13];
            const float px = matrix[12];
            position[0] = px;
            position[1] = py;
            position[2] = pz;
            position[3] = 1.0f;
            value = position;
            break;
        }
        // a directional light has no position
    case LightDirection: {
        const float *matrix = light->m_transformationSource.m_unk_0->M;
        const float *d = &matrix[8];
        const float pz = d[2];
        const float py = d[1];
        const float px = matrix[8];
        position[0] = px;
        position[1] = py;
        position[2] = pz;
        position[3] = 0.0f;
        value = position;
        break;
    }
    case LightAttenuation:
        glUniform3fv(def.m_index, 1, &light->m_unk_34.X);
        return;
    case LightAmbientColor:
        value = &light->m_ambientColor.m_unk_0;
        break;
    case LightDiffuseColor:
        value = &light->m_diffuseColor.m_unk_0;
        break;
    case LightSpecularColor:
        value = &light->m_specularColor.m_unk_0;
        break;
    case LightFalloff:
        glUniform1f(def.m_index, light->m_falloff);
        return;
    case LightOuterConeAngle:
        glUniform1f(def.m_index, light->m_outerConeAngle);
        return;
    default:
        return;
    }
    if (def.m_valueType == ESPVT_FLOAT3)
        glUniform3fv(def.m_index, 1, value);
    else if (def.m_valueType == ESPVT_FLOAT4)
        glUniform4fv(def.m_index, 1, value);
}

template<typename T>
static FORCE_INLINE const T &parameterAt(const char *block, unsigned int offset)
{
    return *reinterpret_cast<const T *>(block + offset);
}

template<typename Handler> template<typename Material> void CProgrammableGLDriver<Handler>::commitCurrentMaterialParametersAux(const CGLSLShader *shader, const Material *material, const SShaderParameterBinding *binding, const SShaderParameterBinding *end)
{
    const char *values = material->getParameterBlock();
    unsigned short textureUnit = 0;
    for (; binding != end; ++binding) {
        const SShaderParameterDef &uniform = shader->m_parameterLists[binding->m_unk_0 >> 15].m_parameters[binding->m_unk_0 & 0x7fff];
        const SShaderParameterDef *def = material->getParameterDef(binding->m_unk_2);
        const E_SHADER_PARAMETER_VALUE_TYPE valueType = def->getValueType();
        switch (valueType) {
        case ESPVT_INT:
            glUniform1iv(uniform.m_index, uniform.m_arraySize, reinterpret_cast<const int *>(values + def->m_index));
            break;
        case ESPVT_INT2:
            glUniform2iv(uniform.m_index, uniform.m_arraySize, reinterpret_cast<const int *>(values + def->m_index));
            break;
        case ESPVT_INT3:
            glUniform3iv(uniform.m_index, uniform.m_arraySize, reinterpret_cast<const int *>(values + def->m_index));
            break;
        case ESPVT_INT4:
            glUniform4iv(uniform.m_index, uniform.m_arraySize, reinterpret_cast<const int *>(values + def->m_index));
            break;
        case ESPVT_FLOAT:
            glUniform1fv(uniform.m_index, uniform.m_arraySize, reinterpret_cast<const float *>(values + def->m_index));
            break;
        case ESPVT_FLOAT2:
            glUniform2fv(uniform.m_index, uniform.m_arraySize, reinterpret_cast<const float *>(values + def->m_index));
            break;
        case ESPVT_FLOAT3:
            glUniform3fv(uniform.m_index, uniform.m_arraySize, reinterpret_cast<const float *>(values + def->m_index));
            break;
        case ESPVT_FLOAT4:
            glUniform4fv(uniform.m_index, uniform.m_arraySize, reinterpret_cast<const float *>(values + def->m_index));
            break;
        case ESPVT_FLOAT4X4: {
            const int count = uniform.m_arraySize;
            if (count == 1) {
                const core::matrix4 *matrix = parameterAt<const core::matrix4 *>(values, def->m_index);
                if (!matrix)
                    matrix = &core::IdentityMatrix;
                glUniformMatrix4fv(uniform.m_index, 1, false, matrix->M);
            } else {
                core::SScopedProcessArray<float[16]> buffer(count);
                float (*const matrices)[16] = buffer.get();
                float (*out)[16] = matrices;
                for (int i = 0; i != count; ++out, ++i) {
                    const core::matrix4 *matrix = *reinterpret_cast<const core::matrix4 *const *>(values + (def->m_index + i * sizeof(matrix)));
                    if (!matrix)
                        matrix = &core::IdentityMatrix;
                    memcpy(*out, matrix->M, sizeof(*out));
                }
                glUniformMatrix4fv(uniform.m_index, count, false, buffer[0]);
            }
            break;
        }
        case ESPVT_SAMPLER2_D:
        case ESPVT_SAMPLER3_D:
        case ESPVT_SAMPLER_CUBE:
        case ESPVT_SAMPLER_RECT: {
            if (uniform.m_type == TextureLodBias) {
                boost::intrusive_ptr<ITexture> texture = detail::getTextureParameter(reinterpret_cast<const unsigned char *>(values), *def, this);
                const ITexture *t = texture.get();
                glUniform1f(uniform.m_index, t->m_unk_34);
            } else {
                const int count = uniform.m_arraySize;
                for (int i = 0; i != count; ++i) {
                    boost::intrusive_ptr<ITexture> texture = detail::getTextureParameter(reinterpret_cast<const unsigned char *>(values), *def, this);
                    this->uniformTexture(shader, uniform.m_index, textureUnit++,
                                                        static_cast<CCommonGLDriverBase::CTextureBase *>(texture.get())->m_unk_40, this, texture.get());
                }
            }
            break;
        }
        case ESPVT_COLOR: {
            const int count = uniform.m_arraySize;
            core::SScopedProcessArray<SColorf> colors(count);
            for (int i = 0; i != count; ++i)
                colors[i] = SColorf(parameterAt<SColor>(values, def->m_index)); // the original does not advance here
            glUniform4fv(uniform.m_index, count, &colors[0].m_unk_0);
            break;
        }
        case ESPVT_COLORF:
            glUniform4fv(uniform.m_index, uniform.m_arraySize, reinterpret_cast<const float *>(values + def->m_index));
            break;
        case ESPVT_LIGHT:
            commitLightParameter(shader, parameterAt<const CLight *>(values, def->m_index), uniform);
            break;
        }
    }
}

template<typename Handler> void CProgrammableGLDriver<Handler>::commitCurrentMaterialDirectParameters(unsigned char pass)
{
    const SRenderPass &renderPass = this->m_unk_C4->m_unk_4->getRenderPass(this->m_unk_D0, pass);
    const SShaderParameterBinding *bindings = renderPass.m_buffer;
    commitCurrentMaterialParametersAux(this->m_cglslShader, this->m_unk_C4, bindings, bindings + renderPass.m_unk_2C);
}

inline unsigned short getMaterialParameterCount(const CGLSLShader &shader, int list)
{
    return shader.m_parameterLists[list].m_count - shader.m_parameterLists[list].m_automaticCount;
}

template<typename Handler> bool CProgrammableGLDriver<Handler>::commitCurrentMaterialIndirectParameters(unsigned char pass, const CVertexStreams *streams, const unsigned char *attributeMap)
{
    const SRenderPass &renderPass = this->m_unk_C4->m_unk_4->getRenderPass(this->m_unk_D0, pass);
    const SShaderParameterBinding *allBindings = renderPass.m_buffer;
    const SShaderParameterBinding *bindings = allBindings + renderPass.m_unk_2C;
    const SShaderParameterBinding *globalBindings = bindings + renderPass.m_unk_2E;
    const CGLSLShader *shader = this->m_cglslShader;
    commitCurrentMaterialParametersAux(shader, this->m_unk_C4, bindings, globalBindings);
    unsigned short count = 0;
    for (int i = 0; isLess(i, 2); ++i)
        count += getMaterialParameterCount(*shader, i);
    commitCurrentMaterialParametersAux(shader, this->m_globalMaterialParameterManager, globalBindings, allBindings + (unsigned short)count);
    commitCurrentMaterialAutomaticParameters(shader, streams, attributeMap);
    return false;
}

enum E_SHADER_LIST {
    ESL_VERTEX,
    ESL_FRAGMENT,
    ESL_COUNT
};

struct SPositionScaling {
    core::vector3df m_scale;
    core::vector3df m_offset;
};

inline const SPositionScaling *getPositionScaling(const CVertexStreams &streams)
{
    return reinterpret_cast<const SPositionScaling *>(streams.m_unk_10);
}

template<typename Handler> void CProgrammableGLDriver<Handler>::commitCurrentMaterialAutomaticParameters(const CGLSLShader *shader, const CVertexStreams *streams, const unsigned char *attributeMap)
{
    // positions that are stored in a smaller format are scaled and moved by the world matrix
    const int component = streams->getStreams()[attributeMap[EVA_POSITION]].m_unk_8;
    const bool compressedPositions = component <= streams->m_unk_C && (streams->m_unk_E & (4 << component)) != 0;
    if (compressedPositions) {
        const core::vector3df *scaling = reinterpret_cast<const core::vector3df *>(streams->m_unk_10);
        const core::vector3df &offset = scaling[static_cast<unsigned int>(component) * 2 + 1];
        const float x = offset.X * m_unk_798[ETS_WORLD].M[0] + offset.Y * m_unk_798[ETS_WORLD].M[4] + offset.Z * m_unk_798[ETS_WORLD].M[8] + m_unk_798[ETS_WORLD].M[12];
        const float y = offset.X * m_unk_798[ETS_WORLD].M[1] + offset.Y * m_unk_798[ETS_WORLD].M[5] + offset.Z * m_unk_798[ETS_WORLD].M[9] + m_unk_798[ETS_WORLD].M[13];
        const float z = offset.X * m_unk_798[ETS_WORLD].M[2] + offset.Y * m_unk_798[ETS_WORLD].M[6] + offset.Z * m_unk_798[ETS_WORLD].M[10] + m_unk_798[ETS_WORLD].M[14];
        m_unk_798[ETS_WORLD].setDefinitelyIdentityMatrix(false);
        m_unk_798[ETS_WORLD].M[12] = x;
        m_unk_798[ETS_WORLD].M[13] = y;
        m_unk_798[ETS_WORLD].M[14] = z;
        m_unk_798[ETS_WORLD].setDefinitelyIdentityMatrix(false);
        m_unk_798[ETS_WORLD].postScale(getPositionScaling(*streams)[component].m_scale);
        m_unk_D2C |= WorldDependentMatrices;
    }

    for (E_SHADER_LIST stage = ESL_VERTEX; stage < ESL_COUNT; stage = static_cast<E_SHADER_LIST>(stage + 1)) {
        const int next = stage + 1;
        for (unsigned short i = 0, count = shader->m_parameterLists[stage].m_automaticCount; i < count; ++i) {
            const SShaderParameterDef &uniform = shader->m_parameterLists[next - 1].m_parameters[i];
            const E_SHADER_PARAMETER_TYPE type = static_cast<E_SHADER_PARAMETER_TYPE>(uniform.m_type);
            switch (type) {
            case WorldMatrix:
                glUniformMatrix4fv(uniform.m_index, 1, false, m_unk_798[ETS_WORLD].pointer());
                break;
            case ViewMatrix:
                glUniformMatrix4fv(uniform.m_index, 1, false, m_unk_798[ETS_VIEW].pointer());
                break;
            case ProjectionMatrix:
                glUniformMatrix4fv(uniform.m_index, 1, false, m_unk_798[ETS_PROJECTION].pointer());
                break;
            case FirstDerivedMatrix + WorldView:
                if (m_unk_D2C & (1 << WorldView)) {
                    m_unk_864[WorldView] = m_unk_798[ETS_VIEW] * m_unk_798[ETS_WORLD];
                    m_unk_D2C &= ~(1 << WorldView);
                }
                glUniformMatrix4fv(uniform.m_index, 1, false, m_unk_864[WorldView].pointer());
                break;
            case FirstDerivedMatrix + WorldViewProjection:
                if (m_unk_D2C & (1 << WorldViewProjection)) {
                    m_unk_864[WorldViewProjection] = m_unk_798[ETS_PROJECTION] * m_unk_798[ETS_VIEW] * m_unk_798[ETS_WORLD];
                    m_unk_D2C &= ~(1 << WorldViewProjection);
                }
                glUniformMatrix4fv(uniform.m_index, 1, false, m_unk_864[WorldViewProjection].pointer());
                break;
            case FirstDerivedMatrix + WorldInverse:
                if (m_unk_D2C & (1 << WorldInverse)) {
                    m_unk_798[ETS_WORLD].getInverse(m_unk_864[WorldInverse]);
                    m_unk_D2C &= ~(1 << WorldInverse);
                }
                glUniformMatrix4fv(uniform.m_index, 1, false, m_unk_864[WorldInverse].pointer());
                break;
            case FirstDerivedMatrix + ViewInverse:
                if (m_unk_D2C & (1 << ViewInverse)) {
                    m_unk_798[ETS_VIEW].getInverse(m_unk_864[ViewInverse]);
                    m_unk_D2C &= ~(1 << ViewInverse);
                }
                glUniformMatrix4fv(uniform.m_index, 1, false, m_unk_864[ViewInverse].pointer());
                break;
            case FirstDerivedMatrix + ViewProjectionInverse:
                if (m_unk_D2C & (1 << ViewProjectionInverse)) {
                    (m_unk_798[ETS_VIEW] * m_unk_798[ETS_PROJECTION]).getInverse(m_unk_864[ViewProjectionInverse]);
                    m_unk_D2C &= ~(1 << ViewProjectionInverse);
                }
                glUniformMatrix4fv(uniform.m_index, 1, false, m_unk_864[ViewProjectionInverse].pointer());
                break;
            case FirstDerivedMatrix + WorldViewInverse:
                if (m_unk_D2C & (1 << WorldViewInverse)) {
                    (m_unk_798[ETS_VIEW] * m_unk_798[ETS_WORLD]).getInverse(m_unk_864[WorldViewInverse]);
                    m_unk_D2C &= ~(1 << WorldViewInverse);
                }
                glUniformMatrix4fv(uniform.m_index, 1, false, m_unk_864[WorldViewInverse].pointer());
                break;
            case FirstDerivedMatrix + WorldViewProjectionInverse:
                if (m_unk_D2C & (1 << WorldViewProjectionInverse)) {
                    (m_unk_798[ETS_VIEW] * m_unk_798[ETS_VIEW] * m_unk_798[ETS_WORLD]).getInverse(m_unk_864[WorldViewProjectionInverse]);
                    m_unk_D2C &= ~(1 << WorldViewProjectionInverse);
                }
                glUniformMatrix4fv(uniform.m_index, 1, false, m_unk_864[WorldViewProjectionInverse].pointer());
                break;
            case FirstDerivedMatrix + WorldInverseTranspose:
                if (m_unk_D2C & (1 << WorldInverseTranspose)) {
                    core::matrix4 inverse(core::matrix4::EM4CONST_NOTHING);
                    m_unk_798[ETS_WORLD].getInverse(inverse);
                    inverse.getTransposed(m_unk_864[WorldInverseTranspose]);
                    m_unk_D2C &= ~(1 << WorldInverseTranspose);
                }
                glUniformMatrix4fv(uniform.m_index, 1, false, m_unk_864[WorldInverseTranspose].pointer());
                break;
            case FirstDerivedMatrix + ViewInverseTranspose:
                if (m_unk_D2C & (1 << ViewInverseTranspose)) {
                    core::matrix4 inverse(core::matrix4::EM4CONST_NOTHING);
                    m_unk_798[ETS_VIEW].getInverse(inverse);
                    inverse.getTransposed(m_unk_864[ViewInverseTranspose]);
                    m_unk_D2C &= ~(1 << ViewInverseTranspose);
                }
                glUniformMatrix4fv(uniform.m_index, 1, false, m_unk_864[ViewInverseTranspose].pointer());
                break;
            case FirstDerivedMatrix + ViewProjectionInverseTranspose:
                if (m_unk_D2C & (1 << ViewProjectionInverseTranspose)) {
                    core::matrix4 inverse(core::matrix4::EM4CONST_NOTHING);
                    (m_unk_798[ETS_VIEW] * m_unk_798[ETS_PROJECTION]).getInverse(inverse);
                    inverse.getTransposed(m_unk_864[ViewProjectionInverseTranspose]);
                    m_unk_D2C &= ~(1 << ViewProjectionInverseTranspose);
                }
                glUniformMatrix4fv(uniform.m_index, 1, false, m_unk_864[ViewProjectionInverseTranspose].pointer());
                break;
            case FirstDerivedMatrix + WorldViewInverseTranspose:
                if (m_unk_D2C & (1 << WorldViewInverseTranspose)) {
                    core::matrix4 inverse(core::matrix4::EM4CONST_NOTHING);
                    (m_unk_798[ETS_VIEW] * m_unk_798[ETS_WORLD]).getInverse(inverse);
                    inverse.getTransposed(m_unk_864[WorldViewInverseTranspose]);
                    m_unk_D2C &= ~(1 << WorldViewInverseTranspose);
                }
                glUniformMatrix4fv(uniform.m_index, 1, false, m_unk_864[WorldViewInverseTranspose].pointer());
                break;
            case FirstDerivedMatrix + WorldViewProjectionInverseTranspose:
                if (m_unk_D2C & (1 << WorldViewProjectionInverseTranspose)) {
                    core::matrix4 inverse(core::matrix4::EM4CONST_NOTHING);
                    (m_unk_798[ETS_PROJECTION] * m_unk_798[ETS_VIEW] * m_unk_798[ETS_WORLD]).getInverse(inverse);
                    inverse.getTransposed(m_unk_864[WorldViewProjectionInverseTranspose]);
                    m_unk_D2C &= ~(1 << WorldViewProjectionInverseTranspose);
                }
                glUniformMatrix4fv(uniform.m_index, 1, false, m_unk_864[WorldViewProjectionInverseTranspose].pointer());
                break;
            case FirstDerivedMatrix + WorldTranspose:
                if (m_unk_D2C & (1 << WorldTranspose)) {
                    m_unk_798[ETS_WORLD].getTransposed(m_unk_864[WorldTranspose]);
                    m_unk_D2C &= ~(1 << WorldTranspose);
                }
                glUniformMatrix4fv(uniform.m_index, 1, false, m_unk_864[WorldTranspose].pointer());
                break;
            case FirstDerivedMatrix + ViewTranspose:
                if (m_unk_D2C & (1 << ViewTranspose)) {
                    m_unk_798[ETS_VIEW].getTransposed(m_unk_864[ViewTranspose]);
                    m_unk_D2C &= ~(1 << ViewTranspose);
                }
                glUniformMatrix4fv(uniform.m_index, 1, false, m_unk_864[ViewTranspose].pointer());
                break;
            case FirstDerivedMatrix + WorldViewTranspose:
                if (m_unk_D2C & (1 << WorldViewTranspose)) {
                    (m_unk_798[ETS_VIEW] * m_unk_798[ETS_WORLD]).getTransposed(m_unk_864[WorldViewTranspose]);
                    m_unk_D2C &= ~(1 << WorldViewTranspose);
                }
                glUniformMatrix4fv(uniform.m_index, 1, false, m_unk_864[WorldViewTranspose].pointer());
                break;
            case FirstDerivedMatrix + WorldViewProjectionTranspose:
                if (m_unk_D2C & (1 << WorldViewProjectionTranspose)) {
                    (m_unk_798[ETS_PROJECTION] * m_unk_798[ETS_VIEW] * m_unk_798[ETS_WORLD]).getTransposed(m_unk_864[WorldViewProjectionTranspose]);
                    m_unk_D2C &= ~(1 << WorldViewProjectionTranspose);
                }
                glUniformMatrix4fv(uniform.m_index, 1, false, m_unk_864[WorldViewProjectionTranspose].pointer());
                break;
            case FirstDerivedMatrix + ProjectionInverse:
                if (m_unk_D2C & (1 << ProjectionInverse)) {
                    m_unk_798[ETS_PROJECTION].getInverse(m_unk_864[ProjectionInverse]);
                    m_unk_D2C &= ~(1 << ProjectionInverse);
                }
                glUniformMatrix4fv(uniform.m_index, 1, false, m_unk_864[ProjectionInverse].pointer());
                break;
            case FirstDerivedMatrix + ProjectionTranspose:
                if (m_unk_D2C & (1 << ProjectionTranspose)) {
                    m_unk_798[ETS_PROJECTION].getTransposed(m_unk_864[ProjectionTranspose]);
                    m_unk_D2C &= ~(1 << ProjectionTranspose);
                }
                glUniformMatrix4fv(uniform.m_index, 1, false, m_unk_864[ProjectionTranspose].pointer());
                break;
            case FirstDerivedMatrix + ProjectionInverseTranspose:
                if (m_unk_D2C & (1 << ProjectionInverseTranspose)) {
                    core::matrix4 inverse(core::matrix4::EM4CONST_NOTHING);
                    m_unk_798[ETS_PROJECTION].getInverse(inverse);
                    inverse.getTransposed(m_unk_864[ProjectionInverseTranspose]);
                    m_unk_D2C &= ~(1 << ProjectionInverseTranspose);
                }
                glUniformMatrix4fv(uniform.m_index, 1, false, m_unk_864[ProjectionInverseTranspose].pointer());
                break;
            case DepthRange: {
                core::matrix4 &matrix = this->m_unk_260[ETS_PROJECTION];
                const float depthScale = matrix.M[10];
                matrix.setDefinitelyIdentityMatrix(false);
                float range[2];
                range[0] = -matrix.M[14] / depthScale;
                range[1] = -matrix.M[14] / (depthScale - 1.0f);
                if (uniform.m_valueType == ESPVT_FLOAT2) {
                    glUniform2fv(uniform.m_index, 1, range);
                } else if (uniform.m_valueType == ESPVT_INT2) {
                    const int integers[2] = { int(range[0]), int(range[1]) };
                    glUniform2iv(uniform.m_index, 1, integers);
                }
                break;
            }
            case EyePosition: {
                core::matrix4 &viewInverse = m_unk_864[ViewInverse];
                if (m_unk_D2C & (1 << ViewInverse)) {
                    m_unk_798[ETS_VIEW].getInverse(viewInverse);
                    m_unk_D2C &= ~(1 << ViewInverse);
                }
                if (uniform.m_valueType == ESPVT_FLOAT4) {
                    const float *eye = &viewInverse.M[12];
                    const core::vector4d<float> &position = core::vector4d<float>(eye[0], eye[1], eye[2], eye[3]);
                    glUniform4fv(uniform.m_index, 1, &position.X);
                } else {
                    const float *eye = &viewInverse.M[12];
                    const core::vector3df &position = core::vector3df(eye[0], eye[1], eye[2]);
                    glUniform3fv(uniform.m_index, 1, &position.X);
                }
                break;
            }
            case Viewport: {
                const core::recti &area = this->m_unk_A0.back()->m_unk_1C;
                const int left = area.UpperLeftCorner.X;
                const int top = area.UpperLeftCorner.Y;
                const int right = area.LowerRightCorner.X;
                const int bottom = area.LowerRightCorner.Y;
                if (uniform.m_valueType == ESPVT_FLOAT4) {
                    const float values[4] = { float(left), float(top), float(right - left), float(bottom - top) };
                    glUniform4fv(uniform.m_index, 1, values);
                } else if (uniform.m_valueType == ESPVT_INT4) {
                    const int values[4] = { left, top, right - left, bottom - top };
                    glUniform4iv(uniform.m_index, 1, values);
                }
                break;
            }
            case ViewportSize: {
                const core::recti &area = this->m_unk_A0.back()->m_unk_1C;
                const int left = area.UpperLeftCorner.X;
                const int top = area.UpperLeftCorner.Y;
                const int right = area.LowerRightCorner.X;
                const int bottom = area.LowerRightCorner.Y;
                if (uniform.m_valueType == ESPVT_FLOAT2) {
                    const float values[2] = { float(right - left), float(bottom - top) };
                    glUniform2fv(uniform.m_index, 1, values);
                } else if (uniform.m_valueType == ESPVT_INT2) {
                    const int values[2] = { right - left, bottom - top };
                    glUniform2iv(uniform.m_index, 1, values);
                }
                break;
            }
            case InverseViewportSize: {
                const core::recti &area = this->m_unk_A0.back()->m_unk_1C;
                const int left = area.UpperLeftCorner.X;
                const int top = area.UpperLeftCorner.Y;
                const int right = area.LowerRightCorner.X;
                const int bottom = area.LowerRightCorner.Y;
                if (uniform.m_valueType == ESPVT_FLOAT2) {
                    const float values[2] = { 1.0f / (right - left), 1.0f / (bottom - top) };
                    glUniform2fv(uniform.m_index, 1, values);
                }
                break;
            }
            case PointSize:
                glUniform1f(uniform.m_index, this->m_blendEnable.m_unk_58);
                break;
            case Time:
                if (uniform.m_valueType == ESPVT_FLOAT) {
                    glUniform1f(uniform.m_index, os::Timer::getTime() / 1000.0f);
                } else if (uniform.m_valueType == ESPVT_INT) {
                    const int time = os::Timer::getTime();
                    glUniform1iv(uniform.m_index, 1, &time);
                }
                break;
            }
        }
    }

    if (compressedPositions) {
        m_unk_798[ETS_WORLD] = this->m_unk_260[ETS_WORLD];
        m_unk_D2C |= WorldDependentMatrices;
    }
}

template struct CCommonGLDriver<CProgrammableGLDriver<CGLSLShaderHandler>, detail::CProgrammableGLFunctionPointerSet>;
template struct CProgrammableGLDriver<CGLSLShaderHandler>;

E_DRIVER_TYPE COpenGLNoFixedPipelineDriver::getDriverType() const
{
    return static_cast<E_DRIVER_TYPE>(0x10);
}

bool COpenGLNoFixedPipelineDriver::swapBuffersImpl(int clearFlags)
{
    if (clearFlags)
        clearBuffers(clearFlags);
    return false;
}

COpenGLNoFixedPipelineDriver::~COpenGLNoFixedPipelineDriver()
{
    clearImplementationDependentData();
}

IVideoDriver *createOpenGLNoFixedDriver(IDevice *device)
{
    COpenGLNoFixedPipelineDriver *driver = new COpenGLNoFixedPipelineDriver(device);
    if (!driver->genericDriverInit(driver->getDevice()->m_creationParameters.m_unk_4, driver->getDevice()->m_creationParameters.m_unk_F)) {
        driver->drop();
        driver = 0;
    }
    return driver;
}

}}

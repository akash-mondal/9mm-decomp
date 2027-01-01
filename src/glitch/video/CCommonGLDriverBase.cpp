// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "glitch/video/CCommonGLDriverBase.h"
#include <cstdio>
#include <cstring>
#include <new>
#include "functions.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/core/SScopedProcessArray.h"
#include "glitch/os/Printer.h"
#include "glitch/scene/CMeshBuffer.h"
#include "glitch/video/CLight.h"
#include "glitch/video/CPrimitiveStream.h"
#include "glitch/video/CVertexStreams.h"
#include "glitch/video/detail/driver/SRenderState.h"

namespace glitch { namespace core {

template<typename Enum> Enum getValue(const char *name)
{
    const char *const *strings = video::getStringsInternal(static_cast<Enum *>(0));
    for (int i = 0; *strings; ++strings, ++i) {
        if (!strcmp(name, *strings))
            return static_cast<Enum>(i);
    }
    return static_cast<Enum>(0xffff);
}

template<typename T> CMatrix4<T> buildProjectionMatrixOrtho(T left, T right, T bottom, T top, T zNear, T zFar)
{
    const T width = right - left;
    const T height = top - bottom;
    CMatrix4<T> matrix(CMatrix4<T>::EM4CONST_NOTHING);

    matrix.M[0] = static_cast<T>(2) / width;
    matrix.M[1] = 0;
    matrix.M[2] = 0;
    matrix.M[3] = 0;

    matrix.M[4] = 0;
    matrix.M[5] = static_cast<T>(2) / height;
    matrix.M[6] = 0;
    matrix.M[7] = 0;

    matrix.M[8] = 0;
    matrix.M[9] = 0;
    matrix.M[10] = static_cast<T>(1) / (zFar - zNear);
    matrix.M[11] = 0;

    matrix.M[12] = -(left + right) / width;
    matrix.M[13] = -(bottom + top) / height;
    matrix.M[14] = zNear / (zNear - zFar);
    matrix.definitelyIdentityMatrix = false;
    matrix.M[15] = 1;
    return matrix;
}

}}

namespace glitch { namespace video {

enum { PackedDepthStencilFormat = 32, MultipleRenderTargetsCapability = 0x800, AppendTarget = -1 };

inline CCommonGLDriverBase::SShadowRenderState::SShadowRenderState()
    : m_unk_0(false), m_unk_1(false), m_unk_2(true), m_unk_3(true), m_unk_4(false), m_unk_8(false), m_unk_9(false),
      m_unk_A(false), m_unk_B(false), m_unk_C(false), m_unk_D(false), m_unk_E(false), m_unk_F(false), m_unk_10(false),
      m_unk_14(static_cast<E_FACE_SIDE>(0)), m_unk_18(static_cast<E_FACE_WINDING>(0)), m_unk_1C(static_cast<E_COMPARE_FUNC>(3)),
      m_unk_20(static_cast<E_POLYGON_MODE>(0)), m_unk_24(static_cast<E_POLYGON_MODE>(0)), m_unk_28(true), m_unk_29(true),
      m_unk_2A(true), m_unk_2B(true), m_unk_34(0xff), m_unk_35(0), m_unk_38(static_cast<E_BLEND_EQUATION>(0)),
      m_unk_40(0, 0, 0, 0), m_unk_44(255, 0, 0, 0), m_unk_48(1.0f), m_unk_4C(0.0f), m_unk_50(1.0f), m_unk_54(1.0f), m_unk_58(1.0f),
      m_unk_5C(0.0f), m_unk_60(1.0f), m_unk_64(1.0f), m_unk_78(static_cast<E_ORIENTATION>(0)), m_unk_8C(static_cast<E_ORIENTATION>(0))
{
}

static inline void storeColorMask(unsigned int &word, bool alpha, bool blue, bool green, bool red)
{
    word = (red ? 0x10000 : 0) | (green ? 0x20000 : 0) | (blue ? 0x40000 : 0) | (alpha ? 0x80000 : 0) | (word & 0xfff0ffff);
}

static inline void storeDepthRange(float &nearTarget, float &farTarget, float nearValue, float farValue)
{
    nearTarget = nearValue;
    farTarget = farValue;
}

template<typename State> void CCommonGLDriverBase::SShadowRenderState::getRenderState(State &state) const
{
    storeColorMask(state.m_unk_0, m_unk_2B, m_unk_2A, m_unk_29, m_unk_28);
    if (m_unk_4)
        state.m_unk_0 |= 0x100000;
    else
        state.m_unk_0 &= ~0x100000;
    const unsigned int word = state.m_unk_0;
    if (m_unk_F)
        state.m_unk_0 = word | 0x200000;
    else
        state.m_unk_0 = word & ~0x200000;
    state.m_stencilMask = m_unk_34;
    state.m_clearStencil = m_unk_35;
    state.m_unk_4 = m_unk_44;
    state.m_unk_8 = m_unk_48;
    storeDepthRange(state.m_unk_C, state.m_unk_10, m_unk_4C, m_unk_50);
    state.m_unk_14 = m_unk_68;
}

void CCommonGLDriverBase::CRenderTargetBase::copyAttachment(SAttachment &destination, const SAttachment &source)
{
    if (destination.m_referenceCounted)
        destination.~SAttachment();
    if (source.m_referenceCounted) {
        if (source.m_unk_0 == 0)
            new (&destination) SAttachment(static_cast<ITexture *>(source.m_referenceCounted), source.m_unk_2, source.m_unk_3);
        else
            new (&destination) SAttachment(static_cast<IRenderBuffer *>(source.m_referenceCounted));
    }
}

inline bool CCommonGLDriverBase::CRenderTargetBase::setTargetInternal(E_ATTACHMENT_TYPE type, const boost::intrusive_ptr<ITexture> &texture, E_TEXTURE_CUBE_MAP_FACE face, unsigned int level, unsigned int index)
{
    if (!texture || (type != 0 && !(m_videoDriver->m_unk_74 & MultipleRenderTargetsCapability)) || (texture->m_unk_24 & 3) == 1)
        return false;

    SAttachment *attachment = setTarget(type, static_cast<E_PIXEL_FORMAT>((texture->m_unk_24 >> 4) & 0x3f), texture->m_unk_C, texture.get(), index);
    if (!attachment)
        return false;

    new (attachment) SAttachment(texture, face, level);
    if (type == 3)
        copyAttachment(m_unk_58, m_unk_50);
    return true;
}

inline bool CCommonGLDriverBase::CRenderTargetBase::setTargetInternal(E_ATTACHMENT_TYPE type, const boost::intrusive_ptr<IRenderBuffer> &renderBuffer, unsigned int index)
{
    if (!renderBuffer)
        return false;
    if (!(m_videoDriver->m_unk_74 & MultipleRenderTargetsCapability))
        return false;

    SAttachment *attachment = setTarget(type, renderBuffer->m_unk_8, renderBuffer->m_unk_C, renderBuffer.get(), index);
    if (attachment) {
        new (attachment) SAttachment(renderBuffer);
        if (type == 3)
            copyAttachment(m_unk_58, m_unk_50);
        return true;
    }
    return false;
}

template<typename Targets> static inline const IVideoDriver::IFramebuffer &getFramebuffer(const Targets &targets)
{
    return static_cast<const IVideoDriver::IFramebuffer &>(*targets.front());
}

bool CCommonGLDriverBase::fixUpScreenArea(const core::recti &area, int &x, int &y, int &width, int &height, bool allowEmpty, bool isScreen) const
{
    width = area.LowerRightCorner.X - area.UpperLeftCorner.X;
    height = area.LowerRightCorner.Y - area.UpperLeftCorner.Y;
    if (!allowEmpty && (width <= 0 || height <= 0))
        return false;

    if (m_unk_A0.size() == 1 || isScreen) {
        core::recti deviceArea(area);
        screen2Device<int>(deviceArea);
        int screenHeight;
        if (m_unk_A0.size() <= 1) {
        if (m_unk_114 & 1) {
            screenHeight = getFramebuffer(m_unk_A0).m_unk_C.Width + getFramebuffer(m_unk_A0).m_unk_34.Width;
            const int oldWidth = width;
            width = height;
            height = oldWidth;
        } else {
            screenHeight = getFramebuffer(m_unk_A0).m_unk_C.Height + getFramebuffer(m_unk_A0).m_unk_34.Height;
        }
        } else {
            screenHeight = getFramebuffer(m_unk_A0).m_unk_C.Height + getFramebuffer(m_unk_A0).m_unk_34.Height;
        }
        x = deviceArea.UpperLeftCorner.X;
        y = screenHeight - deviceArea.UpperLeftCorner.Y - height;
    } else {
        x = area.UpperLeftCorner.X;
        y = area.UpperLeftCorner.Y;
    }
    return true;
}

bool CCommonGLDriverBase::CRenderTargetBase::removeTarget(E_ATTACHMENT_TYPE type, unsigned int index)
{
    switch (type) {
    case 0: {
        SAttachment &removed = m_unk_30[index];
        removed.~SAttachment();
        const unsigned char last = m_unk_61 - 1;
        m_unk_61 = last;
        if (last) {
            for (unsigned char i = index; i < index; ++i) // sic
                copyAttachment(removed, m_unk_30[i + 1]);
            m_unk_30[static_cast<unsigned char>(last - 1)].~SAttachment();
        }
        break;
    }
    case 1:
        m_unk_50.~SAttachment();
        break;
    case 2:
        m_unk_58.~SAttachment();
        break;
    case 3:
        if (m_unk_50.m_referenceCounted != m_unk_58.m_referenceCounted)
            return false;
        m_unk_50.~SAttachment();
        m_unk_58.~SAttachment();
        break;
    }
    m_unk_62 = true;
    return true;
}

bool CCommonGLDriverBase::CRenderTargetBase::addTarget(E_ATTACHMENT_TYPE type, const boost::intrusive_ptr<IRenderBuffer> &renderBuffer)
{
    return setTargetInternal(type, renderBuffer, AppendTarget);
}

bool CCommonGLDriverBase::CRenderTargetBase::setTarget(E_ATTACHMENT_TYPE type, const boost::intrusive_ptr<IRenderBuffer> &renderBuffer, unsigned int index)
{
    return setTargetInternal(type, renderBuffer, index);
}

bool CCommonGLDriverBase::CRenderTargetBase::addTarget(E_ATTACHMENT_TYPE type, const boost::intrusive_ptr<ITexture> &texture, E_TEXTURE_CUBE_MAP_FACE face, unsigned int level)
{
    return setTargetInternal(type, texture, face, level, AppendTarget);
}

bool CCommonGLDriverBase::CRenderTargetBase::setTarget(E_ATTACHMENT_TYPE type, const boost::intrusive_ptr<ITexture> &texture, E_TEXTURE_CUBE_MAP_FACE face, unsigned int level, unsigned int index)
{
    return setTargetInternal(type, texture, face, level, index);
}

static inline E_PIXEL_FORMAT getFormat(const CCommonGLDriverBase::CRenderTargetBase::SAttachment &attachment)
{
    if (attachment.m_unk_0 == 0)
        return static_cast<E_PIXEL_FORMAT>((static_cast<const ITexture *>(attachment.m_referenceCounted)->m_unk_24 >> 4) & 0x3f);
    return static_cast<const IRenderBuffer *>(attachment.m_referenceCounted)->m_unk_8;
}

// The first attachment gives the target its size, the others must have the same. Returns the emptied place for the new one.
CCommonGLDriverBase::CRenderTargetBase::SAttachment *CCommonGLDriverBase::CRenderTargetBase::setTarget(E_ATTACHMENT_TYPE type, E_PIXEL_FORMAT format, const core::dimension2di &size, void *object, unsigned int index)
{
    if (m_unk_C.Width == -1) {
        m_unk_C = size;
        setViewport(core::recti(0, 0, size.Width, size.Height));
    } else if (m_unk_C.Width != size.Width || m_unk_C.Height != size.Height) {
        return 0;
    }

    SAttachment *attachment = 0;
    switch (type) {
    case 0:
        if (index != static_cast<unsigned int>(AppendTarget)) {
            if (index >= m_unk_61) {
                os::Printer::log("color attachment index out of bounds", ELOGL_1);
                break;
            }
            if (m_unk_61 == 1)
                m_colorFormat = format;
            else if (m_colorFormat != format)
                break;
            attachment = &m_unk_30[index];
        } else {
            if (m_unk_61 < static_cast<CCommonGLDriverBase *>(m_videoDriver)->m_unk_479) {
                if (m_unk_61) {
                    if (m_colorFormat != format)
                        break;
                } else {
                    m_colorFormat = format;
                }
                attachment = &m_unk_30[m_unk_61++];
            } else {
                os::Printer::log("Color attachment overflow!", ELOGL_2);
                break;
            }
        }
        break;
    case 1:
        if (m_unk_50.m_referenceCounted && index == static_cast<unsigned int>(AppendTarget)) {
            os::Printer::log("depth attachement already added", ELOGL_3);
            break;
        }
        if (format == PackedDepthStencilFormat) {
            if (m_unk_58.m_referenceCounted && m_unk_58.m_referenceCounted != object) {
                os::Printer::log("invalid packed depth stencil attachment (does not match added stencil attachment)", ELOGL_3);
                break;
            }
        } else if (m_unk_58.m_referenceCounted && getFormat(m_unk_58) == PackedDepthStencilFormat) {
            os::Printer::log("invalid depth attachment (does not match added packed depth stencil attachment)", ELOGL_3);
            break;
        }
        attachment = &m_unk_50;
        break;
    case 2:
        if (m_unk_58.m_referenceCounted && index == static_cast<unsigned int>(AppendTarget)) {
            os::Printer::log("depth attachement already added", ELOGL_3);
            break;
        }
        if (format == PackedDepthStencilFormat) {
            if (m_unk_50.m_referenceCounted && object != m_unk_50.m_referenceCounted) {
                os::Printer::log("invalid packed depth stencil attachment (does not match added depth attachment)", ELOGL_3);
                break;
            }
        } else if (m_unk_50.m_referenceCounted && getFormat(m_unk_50) == PackedDepthStencilFormat) {
            os::Printer::log("invalid stencil attachment (does not match added packed depth stencil attachment)", ELOGL_3);
            break;
        }
        attachment = &m_unk_58;
        break;
    case 3:
        if (format != PackedDepthStencilFormat) {
            os::Printer::log("invalid depth stencil pixel format", ELOGL_3);
            break;
        }
        if (m_unk_50.m_referenceCounted || m_unk_58.m_referenceCounted) {
            if (index == static_cast<unsigned int>(AppendTarget)) {
                os::Printer::log("depth or stencil attachment already added", ELOGL_3);
                break;
            }
            if (m_unk_58.m_referenceCounted)
                m_unk_58.~SAttachment();
        }
        attachment = &m_unk_50;
        break;
    }
    if (attachment) {
        if (attachment->m_referenceCounted)
            attachment->~SAttachment();
        m_unk_62 = true;
    }
    return attachment;
}

void CCommonGLDriverBase::drawQuads(const core::recti &position, const core::rectf &textureCoordinates, const SColor *colors)
{
    m_unk_13C[0].set(core::vector3df(static_cast<float>(position.LowerRightCorner.X), static_cast<float>(position.LowerRightCorner.Y), 0.0f), core::vector2df(textureCoordinates.LowerRightCorner.X, textureCoordinates.LowerRightCorner.Y), colors[2]);
    m_unk_13C[1].set(core::vector3df(static_cast<float>(position.LowerRightCorner.X), static_cast<float>(position.UpperLeftCorner.Y), 0.0f), core::vector2df(textureCoordinates.LowerRightCorner.X, textureCoordinates.UpperLeftCorner.Y), colors[3]);
    m_unk_13C[3].set(core::vector3df(static_cast<float>(position.UpperLeftCorner.X), static_cast<float>(position.UpperLeftCorner.Y), 0.0f), core::vector2df(textureCoordinates.UpperLeftCorner.X, textureCoordinates.UpperLeftCorner.Y), colors[0]);
    m_unk_13C[2].set(core::vector3df(static_cast<float>(position.UpperLeftCorner.X), static_cast<float>(position.LowerRightCorner.Y), 0.0f), core::vector2df(textureCoordinates.UpperLeftCorner.X, textureCoordinates.LowerRightCorner.Y), colors[1]);

    m_unk_88->reset(sizeof(m_unk_13C), m_unk_13C, false);
    if (m_unk_88->m_unk_11 != 4 && m_unk_88->m_vertex)
        m_unk_88->m_unk_12 |= 2;
    m_unk_84->m_data = 4;

    CPrimitiveStream strip;
    strip.m_buffer = 0;
    strip.m_unk_4 = 0;
    strip.m_unk_8 = 4;
    strip.m_unk_C = 0;
    strip.m_unk_10 = 4;
    strip.m_unk_14 = 0xff;
    strip.m_unk_16 = 4;
    draw(m_unk_84, strip, 0);
}

unsigned int CCommonGLDriverBase::CRenderTargetBase::getTargetCount(E_ATTACHMENT_TYPE type) const
{
    switch (type) {
    case 0:
        return m_unk_61;
    case 1:
        return m_unk_50.m_referenceCounted != 0;
    case 2:
        return m_unk_58.m_referenceCounted != 0;
    case 3:
        return m_unk_50.m_referenceCounted ? m_unk_50.m_referenceCounted == m_unk_58.m_referenceCounted : 0;
    }
    return 0;
}

void CCommonGLDriverBase::fixUpProjectionMatrix(core::matrix4 &matrix42) const
{
    matrix42.definitelyIdentityMatrix = 0;
    if (matrix42.M[0xb] != 0.0f) {
        matrix42.M[10] = matrix42.M[10] + matrix42.M[10] - 1.0f;
        matrix42.M[0xe] = matrix42.M[0xe] + matrix42.M[0xe];
    } else {
        matrix42.M[0xe] = matrix42.M[0xe] + matrix42.M[0xe] - 1.0f;
        matrix42.definitelyIdentityMatrix = 0;
        matrix42.M[10] = matrix42.M[10] + matrix42.M[10];
    }
    if (m_unk_478) {
        matrix42.M[1] = -matrix42.M[1];
        matrix42.M[5] = -matrix42.M[5];
        matrix42.M[9] = -matrix42.M[9];
        matrix42.definitelyIdentityMatrix = 0;
        matrix42.M[0xd] = -matrix42.M[0xd];
    }
    fixUpProjectionMatrixOrientation(matrix42);
}

E_BLEND_EQUATION CCommonGLDriverBase::getBlendEquation() const
{
    return m_blendEnable.m_unk_38;
}

void CCommonGLDriverBase::getBlendFunc(E_BLEND_FACTOR &source, E_BLEND_FACTOR &destination) const
{
    source = static_cast<E_BLEND_FACTOR>(m_blendEnable.m_unk_3C.m_source);
    destination = static_cast<E_BLEND_FACTOR>(m_blendEnable.m_unk_3C.m_destination);
}

void CCommonGLDriverBase::getColorMask(bool &enabled, bool &enabled2, bool &enabled3, bool &enabled4) const
{
    enabled = m_blendEnable.m_unk_28;
    enabled2 = m_blendEnable.m_unk_29;
    enabled3 = m_blendEnable.m_unk_2A;
    enabled4 = m_blendEnable.m_unk_2B;
}

SColor CCommonGLDriverBase::getClearColor() const
{
    return m_blendEnable.m_unk_44;
}

bool CCommonGLDriverBase::getCullFaceEnable() const
{
    return m_blendEnable.m_unk_1;
}

E_FACE_SIDE CCommonGLDriverBase::getCullFace() const
{
    return m_blendEnable.m_unk_14;
}

E_FACE_WINDING CCommonGLDriverBase::getFrontFace() const
{
    return m_blendEnable.m_unk_18;
}

bool CCommonGLDriverBase::getDepthTestEnable() const
{
    return m_blendEnable.m_unk_2;
}

E_COMPARE_FUNC CCommonGLDriverBase::getDepthFunc() const
{
    return static_cast<glitch::video::E_COMPARE_FUNC>(m_blendEnable.m_unk_1C);
}

bool CCommonGLDriverBase::getDepthMask() const
{
    return m_blendEnable.m_unk_3;
}

float CCommonGLDriverBase::getClearDepth() const
{
    return m_blendEnable.m_unk_48;
}

void CCommonGLDriverBase::getDepthRange(float &first, float &second) const
{
    first = m_blendEnable.m_unk_4C;
    second = m_blendEnable.m_unk_50;
}

bool CCommonGLDriverBase::getDitherEnable() const
{
    return m_blendEnable.m_unk_4;
}

float CCommonGLDriverBase::getLineWidth() const
{
    return m_blendEnable.m_unk_54;
}

float CCommonGLDriverBase::getPointSize() const
{
    return m_blendEnable.m_unk_58;
}

E_POLYGON_MODE CCommonGLDriverBase::getPolygonModeFront() const
{
    return m_blendEnable.m_unk_20;
}

E_POLYGON_MODE CCommonGLDriverBase::getPolygonModeBack() const
{
    return m_blendEnable.m_unk_24;
}

bool CCommonGLDriverBase::getPolygonOffsetFillEnable() const
{
    return m_blendEnable.m_unk_8;
}

bool CCommonGLDriverBase::getPolygonOffsetLineEnable() const
{
    return m_blendEnable.m_unk_9;
}

bool CCommonGLDriverBase::getPolygonOffsetPointEnable() const
{
    return m_blendEnable.m_unk_A;
}

void CCommonGLDriverBase::getPolygonOffset(float &first, float &second) const
{
    first = m_blendEnable.m_unk_5C;
    second = m_blendEnable.m_unk_60;
}

bool CCommonGLDriverBase::getSampleAlphaToCoverageEnable() const
{
    return m_blendEnable.m_unk_C;
}

bool CCommonGLDriverBase::getSampleCoverageEnable() const
{
    return m_blendEnable.m_unk_D;
}

bool CCommonGLDriverBase::getSampleCoverageInvert() const
{
    return m_blendEnable.m_unk_E;
}

float CCommonGLDriverBase::getSampleCoverageValue() const
{
    return m_blendEnable.m_unk_64;
}

bool CCommonGLDriverBase::getScissorEnable() const
{
    return m_blendEnable.m_unk_F;
}

int *CCommonGLDriverBase::getScissor() const
{
    return const_cast<int *>(&m_blendEnable.m_unk_68.UpperLeftCorner.X);
}

bool CCommonGLDriverBase::getStencilTestEnable() const
{
    return m_blendEnable.m_unk_10;
}

E_COMPARE_FUNC CCommonGLDriverBase::getStencilFunc() const
{
    return static_cast<E_COMPARE_FUNC>(m_blendEnable.m_unk_2C.m_function);
}

unsigned char CCommonGLDriverBase::getStencilFuncRef(bool *) const
{
    return m_blendEnable.m_unk_2C.m_reference;
}

unsigned char CCommonGLDriverBase::getStencilFuncMask(bool *) const
{
    return m_blendEnable.m_unk_2C.m_mask;
}

E_STENCIL_OP CCommonGLDriverBase::getStencilOpFail() const
{
    return static_cast<E_STENCIL_OP>(m_blendEnable.m_unk_30.m_fail);
}

E_STENCIL_OP CCommonGLDriverBase::getStencilOpZFail() const
{
    return static_cast<E_STENCIL_OP>(m_blendEnable.m_unk_30.m_depthFail);
}

E_STENCIL_OP CCommonGLDriverBase::getStencilOpZPass() const
{
    return static_cast<E_STENCIL_OP>(m_blendEnable.m_unk_30.m_pass);
}

unsigned char CCommonGLDriverBase::getStencilMask(bool *) const
{
    return m_blendEnable.m_unk_34;
}

unsigned char CCommonGLDriverBase::getClearStencil() const
{
    return m_blendEnable.m_unk_35;
}

void CCommonGLDriverBase::getRenderState(detail::driver::SRenderState &state) const
{
    m_blendEnable.getRenderState(state);
}

bool CCommonGLDriverBase::getBlendEnable() const
{
    return m_blendEnable.m_unk_0;
}

CCommonGLDriverBase::CBufferBase::CBufferBase(CCommonGLDriverBase *driver, E_BUFFER_TYPE type, E_BUFFER_USAGE usage, unsigned int size, void *data, bool ownsData)
    : IBuffer(type, usage, size, data, ownsData), m_commonGLDriverBase(driver), m_unk_18(0), m_mappedPtr(0)
{
}

CCommonGLDriverBase::CTextureBase::CTextureBase(const char *name, CCommonGLDriverBase *driver, const STextureDesc &description)
    : ITexture(name, driver, description), m_unk_40(0)
{
}

void *CCommonGLDriverBase::CTextureBase::mapImpl(unsigned char access, E_TEXTURE_CUBE_MAP_FACE face, unsigned char level)
{
    const unsigned char lev = level;
    unsigned int acc = access;
    if (m_unk_18) {
        m_unk_2C |= 1;
        const unsigned int stride = m_unk_2A;
        const unsigned int image = face * stride + lev;
        getDirtyBits()[image >> 5] |= 1 << (image & 31);
    }
    if (!read_again(m_unk_18)) {
        const bool onlyFirstLevel = (m_unk_2B & 2) != 0;
        setData(new unsigned char[getSizeInBytes()], true, onlyFirstLevel);
        os::Printer::log("CTexture::mapImpl", "reallocating client data", ELOGL_2);
    }

    unsigned int offset;
    if (m_unk_2B & 2)
        offset = face * (m_unk_1C[1] - m_unk_1C[0]);
    else
        offset = ((m_unk_1C[m_unk_2A] + 127) & ~127) * face + m_unk_1C[lev];
    unsigned char *data = static_cast<unsigned char *>(m_unk_18);

    m_unk_2E = (((acc & 1) | 4) << 5) | 1;
    m_unk_2F = face | (lev << 3);
    if (face == 0 && lev == 0)
        m_unk_2B |= 0x40;
    return data + offset;
}

CCommonGLDriverBase::CRenderTargetBase::CRenderTargetBase(CCommonGLDriverBase *driver)
    : IMultipleRenderTarget(driver, core::dimension2di(-1, -1)), m_unk_2C(0), m_colorFormat(36), m_unk_61(0), m_unk_62(true)
{
}

CCommonGLDriverBase::CFramebufferBase::CFramebufferBase(CCommonGLDriverBase *driver, const core::dimension2di &size)
    : IFramebuffer(driver, size), m_unk_3C(0)
{
}

CCommonGLDriverBase::CCommonGLDriverBase(IDevice *device, IShaderManager *shaderManager)
    : IVideoDriver(device, shaderManager, 0, 0, 0, 0), m_unk_138(false), m_colorFormat(10),
      m_unk_478(false), m_unk_479(0), m_unk_47C(0), m_unk_480(0.0f), m_unk_754(), m_device(device)
{
    memset(m_unk_3F8, 0, sizeof(m_unk_3F8));
}

CCommonGLDriverBase::~CCommonGLDriverBase()
{
}

void CCommonGLDriverBase::set2DProjection()
{
    const core::recti &viewport = m_unk_A0.back()->m_unk_1C;
    const core::matrix4 projection = core::buildProjectionMatrixOrtho(0.0f, static_cast<float>(viewport.getWidth()), static_cast<float>(viewport.getHeight()), 0.0f, -1.0f, 1.0f);
    setTransform(static_cast<E_TRANSFORMATION_STATE>(2), projection);
}

void CCommonGLDriverBase::initExtensions(const unsigned char *extensions)
{
    if (!extensions)
        return;

    core::SScopedProcessArray<char> names(strlen(reinterpret_cast<const char *>(extensions)) + 1);
    os::Printer::log("Available OpenGL extensions:", ELOGL_1);
    char *name = names.get();
    for (char *end = name; *extensions; ++extensions, ++end) {
        *end = *extensions;
        if (*extensions == ' ') {
            *end = '\0';
            const unsigned int extension = core::getValue<E_GL_EXTENSION>(name);
            if (extension != 0xffff)
                m_unk_754[extension / 32] |= 1 << (extension % 32);
            char line[1024];
            sprintf(line, "\t%s", name);
            os::Printer::log(line, ELOGL_1);
            name = end + 1;
        }
    }
}

SColor CCommonGLDriverBase::getBlendColor() const
{
    return m_blendEnable.m_unk_40;
}

core::matrix4 *CCommonGLDriverBase::getTransform(E_TRANSFORMATION_STATE state) const
{
    return const_cast<STransformation *>(&m_unk_260[state]);
}

int CCommonGLDriverBase::getColorFormat() const
{
    return m_colorFormat;
}

unsigned char CCommonGLDriverBase::CRenderTargetBase::getColorFormat() const
{
    return m_colorFormat;
}

void CCommonGLDriverBase::CFramebufferBase::unbind()
{
}

void CCommonGLDriverBase::CTextureBase::unmapImpl() const
{
}

int CCommonGLDriverBase::CTextureBase::getMappedPtr() const
{
    return 0;
}

int CCommonGLDriverBase::CBufferBase::getMappedPtr() const
{
    return m_mappedPtr;
}

DEFINED_IN_HEADER(CCommonGLDriverBase::CBufferBase::~CBufferBase() {})
DEFINED_IN_HEADER(CCommonGLDriverBase::CTextureBase::~CTextureBase() {})

}}

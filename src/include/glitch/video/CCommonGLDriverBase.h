#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/video/SColor.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/core/rect.h"
#include "glitch/core/vector2d.h"
#include "glitch/core/vector3d.h"
#include "glitch/video/IBuffer.h"
#include "glitch/video/IMultipleRenderTarget.h"
#include "glitch/video/IRenderBuffer.h"
#include "glitch/video/IRenderTarget.h"
#include "glitch/video/ITexture.h"
#include "glitch/video/IVideoDriver.h"

namespace glitch { namespace video {
// size about 0x790 (never allocated alone)
struct CCommonGLDriverBase : glitch::video::IVideoDriver {
    struct CBufferBase;
    struct CFramebufferBase;
    struct CRenderBufferBase;
    struct CRenderTargetBase;
    struct CTextureBase;
    struct SShadowRenderState;
    // the bindings the driver remembers
    struct SCommonShadowState {
        SCommonShadowState() : m_unk_240(0), m_unk_244(4), m_unk_248(0)
        {
            for (int i = 0; i < 5; ++i)
                m_unk_22C[i] = 0;
        }
        unsigned int m_unk_22C[5]; // +0x0, the bound buffer of each type
        unsigned int m_unk_240; // +0x14, the active texture unit
        int m_unk_244; // +0x18, GL_UNPACK_ALIGNMENT
        unsigned int m_unk_248; // +0x1C, mask of the enabled vertex attributes
        glitch::core::recti m_unk_24C; // +0x20
    };
    struct SQuadVertex {
        void set(const glitch::core::vector3df &position, const glitch::core::vector2df &textureCoordinates, const glitch::video::SColor &color)
        {
            m_position = position;
            m_textureCoordinates = textureCoordinates;
            m_color = color;
        }
        glitch::core::vector2df m_textureCoordinates; // +0x0
        glitch::video::SColor m_color; // +0x8
        glitch::core::vector3df m_position; // +0xC
    };
    // an identity at first
    struct STransformation : glitch::core::matrix4 {
        STransformation() : glitch::core::matrix4(glitch::core::matrix4::EM4CONST_IDENTITY) {}
        STransformation &operator=(const glitch::core::matrix4 &matrix) { glitch::core::matrix4::operator=(matrix); return *this; }
    };
    // how a pixel format is stored
    struct SPixelFormat {
        SPixelFormat() : m_textureFormat(36), m_renderTargetFormat(36), m_internalFormat(0), m_format(0), m_type(0), m_renderBufferFormat(0) {}
        SPixelFormat &set(glitch::video::E_PIXEL_FORMAT textureFormat, glitch::video::E_PIXEL_FORMAT renderTargetFormat, int internalFormat, int format, int type, int renderBufferFormat)
        {
            m_textureFormat = textureFormat;
            m_renderTargetFormat = renderTargetFormat;
            m_internalFormat = internalFormat;
            m_format = format;
            m_type = type;
            m_renderBufferFormat = renderBufferFormat;
            return *this;
        }
        unsigned short m_textureFormat; // +0x0, the E_PIXEL_FORMAT to use instead for textures
        unsigned short m_renderTargetFormat; // +0x2, and for render targets
        int m_internalFormat; // +0x4
        int m_format; // +0x8
        int m_type; // +0xC
        int m_renderBufferFormat; // +0x10
    };
    // size about 0x20 (never allocated alone)
    struct CBufferBase : glitch::video::IBuffer {
        HEADER_INLINE virtual ~CBufferBase(); // slot +0x00 0x382906
        virtual int getMappedPtr() const; // slot +0x1C 0x366148

        CBufferBase(glitch::video::CCommonGLDriverBase *, glitch::video::E_BUFFER_TYPE, glitch::video::E_BUFFER_USAGE, unsigned int, void *, bool); // 0x3667ca

        glitch::video::CCommonGLDriverBase *m_commonGLDriverBase; // +0x14
        unsigned int m_unk_18; // +0x18
        int m_mappedPtr; // +0x1C
    };
    // size about 0x40 (never allocated alone)
    struct CFramebufferBase : glitch::video::IVideoDriver::IFramebuffer {
        HEADER_IMPLICIT(virtual ~CFramebufferBase();) // slot +0x00 0x3821bc
        virtual void unbind(); // slot +0x14 0x366162

        CFramebufferBase(glitch::video::CCommonGLDriverBase *, const glitch::core::dimension2di &); // 0x366596

        int m_unk_3C; // +0x3C
    };
    // size about 0x1C (never allocated alone)
    struct CRenderBufferBase : glitch::video::IRenderBuffer {
        CRenderBufferBase(glitch::video::CCommonGLDriverBase *driver, glitch::video::E_PIXEL_FORMAT format, const glitch::core::dimension2di &size) : glitch::video::IRenderBuffer(format, size), m_driver(driver), m_renderBuffer(0) {}
        HEADER_IMPLICIT(~CRenderBufferBase();) // 0x382196

        glitch::video::CCommonGLDriverBase *m_driver; // +0x14
        unsigned int m_renderBuffer; // +0x18
    };
    // size about 0x64 (never allocated alone)
    struct CRenderTargetBase : glitch::video::IMultipleRenderTarget {
        struct SAttachment;
        // size about 0x8 (never allocated alone)
        struct SAttachment {
            SAttachment() : m_unk_0(0xff), m_unk_2(0), m_unk_3(0), m_referenceCounted(0) {}
            SAttachment(const boost::intrusive_ptr<glitch::video::ITexture> &texture, unsigned char face, unsigned char level) : m_unk_0(0), m_unk_2(face), m_unk_3(level)
            {
                new (&m_referenceCounted) boost::intrusive_ptr<glitch::video::ITexture>(texture);
            }
            explicit SAttachment(const boost::intrusive_ptr<glitch::video::IRenderBuffer> &renderBuffer) : m_unk_0(1), m_unk_2(0), m_unk_3(0)
            {
                new (&m_referenceCounted) boost::intrusive_ptr<glitch::video::IRenderBuffer>(renderBuffer);
            }
            HEADER_INLINE ~SAttachment(); // 0x38138a

            unsigned short m_unk_0; // +0x0
            unsigned char m_unk_2; // +0x2, the side of a cube map
            unsigned char m_unk_3; // +0x3, the mip level
            glitch::IReferenceCounted *m_referenceCounted; // +0x4
        };
        HEADER_IMPLICIT(virtual ~CRenderTargetBase();) // slot +0x00 0x3844fa
        virtual unsigned char getColorFormat() const; // slot +0x18 0x366168
        virtual bool addTarget(glitch::video::IRenderTarget::E_ATTACHMENT_TYPE, const boost::intrusive_ptr<glitch::video::IRenderBuffer> &); // slot +0x1C 0x3670f2
        virtual bool addTarget(glitch::video::IRenderTarget::E_ATTACHMENT_TYPE, const boost::intrusive_ptr<glitch::video::ITexture> &, glitch::video::E_TEXTURE_CUBE_MAP_FACE, unsigned int); // slot +0x20 0x36708c
        virtual bool setTarget(glitch::video::IRenderTarget::E_ATTACHMENT_TYPE, const boost::intrusive_ptr<glitch::video::IRenderBuffer> &, unsigned int); // slot +0x24 0x3670c6
        virtual bool setTarget(glitch::video::IRenderTarget::E_ATTACHMENT_TYPE, const boost::intrusive_ptr<glitch::video::ITexture> &, glitch::video::E_TEXTURE_CUBE_MAP_FACE, unsigned int, unsigned int); // slot +0x28 0x367052
        virtual unsigned int getTargetCount(glitch::video::IRenderTarget::E_ATTACHMENT_TYPE) const; // slot +0x2C 0x366b5e
        virtual bool removeTarget(glitch::video::IRenderTarget::E_ATTACHMENT_TYPE, unsigned int); // slot +0x30 0x36711e

        CRenderTargetBase(glitch::video::CCommonGLDriverBase *); // 0x3665e6
        glitch::video::CCommonGLDriverBase::CRenderTargetBase::SAttachment *setTarget(glitch::video::IRenderTarget::E_ATTACHMENT_TYPE, glitch::video::E_PIXEL_FORMAT, const glitch::core::dimension2di &, void *, unsigned int); // 0x366d8e
        HEADER_INLINE static void copyAttachment(glitch::video::CCommonGLDriverBase::CRenderTargetBase::SAttachment &, const glitch::video::CCommonGLDriverBase::CRenderTargetBase::SAttachment &); // 0x36767f
        HEADER_INLINE bool setTargetInternal(glitch::video::IRenderTarget::E_ATTACHMENT_TYPE, const boost::intrusive_ptr<glitch::video::ITexture> &, glitch::video::E_TEXTURE_CUBE_MAP_FACE, unsigned int, unsigned int); // 0x367716
        HEADER_INLINE bool setTargetInternal(glitch::video::IRenderTarget::E_ATTACHMENT_TYPE, const boost::intrusive_ptr<glitch::video::IRenderBuffer> &, unsigned int); // 0x3677d2

        unsigned int m_unk_2C; // +0x2C, the name of the framebuffer object
        glitch::video::CCommonGLDriverBase::CRenderTargetBase::SAttachment m_unk_30[4]; // +0x30, the colour attachments
        glitch::video::CCommonGLDriverBase::CRenderTargetBase::SAttachment m_unk_50; // +0x50
        glitch::video::CCommonGLDriverBase::CRenderTargetBase::SAttachment m_unk_58; // +0x58
        unsigned char m_colorFormat; // +0x60
        unsigned char m_unk_61; // +0x61
        bool m_unk_62; // +0x62
        char pad_63[1]; // +0x63
    };
    // size about 0x44 (never allocated alone)
    struct CTextureBase : glitch::video::ITexture {
        HEADER_IMPLICIT(virtual ~CTextureBase();) // slot +0x00 0x382226
        virtual void *mapImpl(unsigned char, glitch::video::E_TEXTURE_CUBE_MAP_FACE, unsigned char); // slot +0x14 0x366680
        virtual void unmapImpl() const; // slot +0x18 0x36615c
        virtual int getMappedPtr() const; // slot +0x1C 0x366154

        CTextureBase(const char *, glitch::video::CCommonGLDriverBase *, const glitch::video::STextureDesc &); // 0x366790

        unsigned int m_unk_40; // +0x40, the name of the texture
    };
    // size about 0x90 (never allocated alone)
    struct SShadowRenderState {
        // four bytes that are compared as one word
        struct SStencilFunction {
            SStencilFunction() { m_function = 7; m_reference = 0; m_mask = 0xff; m_unused = 0; }
            union {
                struct { unsigned char m_function, m_reference, m_mask, m_unused; };
                unsigned int m_value;
            };
        };
        struct SStencilOperation {
            SStencilOperation() { m_fail = 0; m_depthFail = 0; m_pass = 0; m_unused = 0; }
            union {
                struct { unsigned char m_fail, m_depthFail, m_pass, m_unused; };
                unsigned int m_value;
            };
        };
        struct SBlendFunction {
            SBlendFunction() { m_source = 1; m_destination = 0; m_unused = 0; }
            union {
                struct { unsigned char m_source, m_destination; unsigned short m_unused; };
                unsigned int m_value;
            };
        };
        HEADER_INLINE SShadowRenderState(); // 0x3672c2
        template<typename M0> void getRenderState(M0 &) const; // 0x367402

        bool m_unk_0; // +0x0
        bool m_unk_1; // +0x1
        bool m_unk_2; // +0x2
        bool m_unk_3; // +0x3
        bool m_unk_4; // +0x4
        char pad_5[3]; // +0x5
        bool m_unk_8; // +0x8
        bool m_unk_9; // +0x9
        bool m_unk_A; // +0xA
        bool m_unk_B; // +0xB
        bool m_unk_C; // +0xC
        bool m_unk_D; // +0xD
        bool m_unk_E; // +0xE
        bool m_unk_F; // +0xF
        bool m_unk_10; // +0x10
        glitch::video::E_FACE_SIDE m_unk_14; // +0x14
        glitch::video::E_FACE_WINDING m_unk_18; // +0x18
        glitch::video::E_COMPARE_FUNC m_unk_1C; // +0x1C
        glitch::video::E_POLYGON_MODE m_unk_20; // +0x20
        glitch::video::E_POLYGON_MODE m_unk_24; // +0x24
        bool m_unk_28; // +0x28
        bool m_unk_29; // +0x29
        bool m_unk_2A; // +0x2A
        bool m_unk_2B; // +0x2B
        SStencilFunction m_unk_2C; // +0x2C
        SStencilOperation m_unk_30; // +0x30
        unsigned char m_unk_34; // +0x34
        unsigned char m_unk_35; // +0x35
        glitch::video::E_BLEND_EQUATION m_unk_38; // +0x38
        SBlendFunction m_unk_3C; // +0x3C
        glitch::video::SColor m_unk_40; // +0x40, the blend colour
        glitch::video::SColor m_unk_44; // +0x44, the clear colour
        float m_unk_48; // +0x48
        float m_unk_4C; // +0x4C
        float m_unk_50; // +0x50
        float m_unk_54; // +0x54
        float m_unk_58; // +0x58
        float m_unk_5C; // +0x5C
        float m_unk_60; // +0x60
        float m_unk_64; // +0x64
        glitch::core::recti m_unk_68; // +0x68
        glitch::video::E_ORIENTATION m_unk_78; // +0x78
        glitch::core::recti m_unk_7C; // +0x7C, the viewport
        glitch::video::E_ORIENTATION m_unk_8C; // +0x8C
    };
    virtual ~CCommonGLDriverBase(); // slot +0x00 0x366352
    virtual int getColorFormat() const; // slot +0x48 0x366174
    virtual glitch::core::matrix4 *getTransform(glitch::video::E_TRANSFORMATION_STATE) const; // slot +0x50 0x366182
    virtual bool getBlendEnable() const; // slot +0x90 0x366820
    virtual glitch::video::SColor getBlendColor() const; // slot +0x98 0x36619a
    virtual glitch::video::E_BLEND_EQUATION getBlendEquation() const; // slot +0xA0 0x366ab2
    virtual void getBlendFunc(glitch::video::E_BLEND_FACTOR &, glitch::video::E_BLEND_FACTOR &) const; // slot +0xA8 0x366a92
    virtual void getColorMask(bool &, bool &, bool &, bool &) const; // slot +0xB0 0x366a5a
    virtual glitch::video::SColor getClearColor() const; // slot +0xB8 0x366a4c
    virtual bool getCullFaceEnable() const; // slot +0xC0 0x366a3c
    virtual glitch::video::E_FACE_SIDE getCullFace() const; // slot +0xC8 0x366a2e
    virtual glitch::video::E_FACE_WINDING getFrontFace() const; // slot +0xD0 0x366a20
    virtual bool getDepthTestEnable() const; // slot +0xD8 0x366a10
    virtual glitch::video::E_COMPARE_FUNC getDepthFunc() const; // slot +0xE0 0x366a02
    virtual bool getDepthMask() const; // slot +0xE8 0x3669f2
    virtual float getClearDepth() const; // slot +0xF0 0x3669e4
    virtual void getDepthRange(float &, float &) const; // slot +0xF8 0x3669c6
    virtual bool getDitherEnable() const; // slot +0x100 0x3669b6
    virtual float getLineWidth() const; // slot +0x108 0x3669a8
    virtual float getPointSize() const; // slot +0x110 0x36699a
    virtual glitch::video::E_POLYGON_MODE getPolygonModeFront() const; // slot +0x118 0x36698c
    virtual glitch::video::E_POLYGON_MODE getPolygonModeBack() const; // slot +0x120 0x36697e
    virtual bool getPolygonOffsetFillEnable() const; // slot +0x128 0x36696e
    virtual bool getPolygonOffsetLineEnable() const; // slot +0x130 0x36695e
    virtual bool getPolygonOffsetPointEnable() const; // slot +0x138 0x36694e
    virtual void getPolygonOffset(float &, float &) const; // slot +0x140 0x366930
    virtual bool getSampleAlphaToCoverageEnable() const; // slot +0x148 0x366920
    virtual bool getSampleCoverageEnable() const; // slot +0x150 0x366910
    virtual bool getSampleCoverageInvert() const; // slot +0x158 0x366900
    virtual float getSampleCoverageValue() const; // slot +0x160 0x3668f2
    virtual bool getScissorEnable() const; // slot +0x168 0x3668e2
    virtual int *getScissor() const; // slot +0x170 0x3668d4
    virtual bool getStencilTestEnable() const; // slot +0x178 0x3668c4
    virtual glitch::video::E_COMPARE_FUNC getStencilFunc() const; // slot +0x180 0x3668b4
    virtual unsigned char getStencilFuncRef(bool *) const; // slot +0x188 0x3668a4
    virtual unsigned char getStencilFuncMask(bool *) const; // slot +0x190 0x366894
    virtual glitch::video::E_STENCIL_OP getStencilOpFail() const; // slot +0x198 0x366884
    virtual glitch::video::E_STENCIL_OP getStencilOpZFail() const; // slot +0x1A0 0x366874
    virtual glitch::video::E_STENCIL_OP getStencilOpZPass() const; // slot +0x1A8 0x366864
    virtual unsigned char getStencilMask(bool *) const; // slot +0x1B0 0x366854
    virtual unsigned char getClearStencil() const; // slot +0x1B8 0x366844
    virtual void getRenderState(glitch::video::detail::driver::SRenderState &) const; // slot +0x1C0 0x366830

    CCommonGLDriverBase(glitch::IDevice *, glitch::video::IShaderManager *); // 0x366372
    void initExtensions(const unsigned char *); // 0x3661a8
    void set2DProjection(); // 0x3662b4
    void fixUpProjectionMatrix(glitch::core::matrix4 &) const; // 0x366ac0
    void drawQuads(const glitch::core::recti &, const glitch::core::rectf &, const glitch::video::SColor *); // 0x366bb8
    bool fixUpScreenArea(const glitch::core::recti &, int &, int &, int &, int &, bool, bool) const; // 0x3671da

    bool hasExtension(glitch::video::E_GL_EXTENSION extension) const { return (m_unk_754[extension / 32] & (1u << (extension % 32))) != 0; }
    inline void setActiveTexture(unsigned int);
    bool m_unk_138; // +0x138
    glitch::video::CCommonGLDriverBase::SQuadVertex m_unk_13C[4]; // +0x13C, for drawQuads
    glitch::video::CCommonGLDriverBase::SShadowRenderState m_blendEnable; // +0x19C
    glitch::video::CCommonGLDriverBase::SCommonShadowState m_commonState; // +0x22C
    int m_colorFormat; // +0x25C
    glitch::video::CCommonGLDriverBase::STransformation m_unk_260[3]; // +0x260, by E_TRANSFORMATION_STATE
    glitch::video::CCommonGLDriverBase::STransformation m_unk_32C; // +0x32C
    glitch::video::CCommonGLDriverBase::STransformation m_unk_370; // +0x370
    glitch::video::CCommonGLDriverBase::STransformation m_unk_3B4; // +0x3B4
    glitch::video::ITexture *m_unk_3F8[4][8]; // +0x3F8, the bound textures by type and unit
    bool m_unk_478; // +0x478
    unsigned char m_unk_479; // +0x479
    unsigned int m_unk_47C; // +0x47C
    float m_unk_480; // +0x480
    glitch::video::CCommonGLDriverBase::SPixelFormat m_unk_484[36]; // +0x484, by E_PIXEL_FORMAT
    unsigned int m_unk_754[14]; // +0x754, one bit for each E_GL_EXTENSION
    glitch::IDevice *m_device; // +0x78C
};
}}
SIZE_IS(glitch::video::CCommonGLDriverBase, 0x790); // estimated
AT(glitch::video::CCommonGLDriverBase, m_unk_138, 0x138);
AT(glitch::video::CCommonGLDriverBase, m_unk_32C, 0x32C);
AT(glitch::video::CCommonGLDriverBase, m_unk_478, 0x478);
AT(glitch::video::CCommonGLDriverBase, m_unk_754, 0x754);
AT(glitch::video::CCommonGLDriverBase, m_device, 0x78C);
SIZE_IS(glitch::video::CCommonGLDriverBase::CBufferBase, 0x20); // estimated
AT(glitch::video::CCommonGLDriverBase::CBufferBase, m_commonGLDriverBase, 0x14);
AT(glitch::video::CCommonGLDriverBase::CBufferBase, m_mappedPtr, 0x1C);
SIZE_IS(glitch::video::CCommonGLDriverBase::CFramebufferBase, 0x40); // estimated
AT(glitch::video::CCommonGLDriverBase::CFramebufferBase, m_unk_2C, 0x2C);
AT(glitch::video::CCommonGLDriverBase::CFramebufferBase, m_unk_34, 0x34);
AT(glitch::video::CCommonGLDriverBase::CFramebufferBase, m_unk_3C, 0x3C);
SIZE_IS(glitch::video::CCommonGLDriverBase::CRenderBufferBase, 0x1C); // estimated
SIZE_IS(glitch::video::CCommonGLDriverBase::CRenderTargetBase, 0x64); // estimated
AT(glitch::video::CCommonGLDriverBase::CRenderTargetBase, m_unk_2C, 0x2C);
AT(glitch::video::CCommonGLDriverBase::CRenderTargetBase, m_unk_58, 0x58);
AT(glitch::video::CCommonGLDriverBase::CRenderTargetBase, m_unk_62, 0x62);
SIZE_IS(glitch::video::CCommonGLDriverBase::CRenderTargetBase::SAttachment, 0x8); // estimated
AT(glitch::video::CCommonGLDriverBase::CRenderTargetBase::SAttachment, m_unk_0, 0x0);
AT(glitch::video::CCommonGLDriverBase::CRenderTargetBase::SAttachment, m_referenceCounted, 0x4);
SIZE_IS(glitch::video::CCommonGLDriverBase::CTextureBase, 0x44); // estimated
AT(glitch::video::CCommonGLDriverBase::CTextureBase, m_unk_40, 0x40);
SIZE_IS(glitch::video::CCommonGLDriverBase::SShadowRenderState, 0x90); // estimated
AT(glitch::video::CCommonGLDriverBase::SShadowRenderState, m_unk_0, 0x0);
AT(glitch::video::CCommonGLDriverBase::SShadowRenderState, m_unk_2C, 0x2C);
AT(glitch::video::CCommonGLDriverBase::SShadowRenderState, m_unk_8C, 0x8C);

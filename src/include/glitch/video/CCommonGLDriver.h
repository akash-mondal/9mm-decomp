#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/IReferenceCounted.h"
#include "glitch/core/dimension2d.h"
#include "glitch/video/CCommonGLDriverBase.h"

namespace glitch { namespace video {
// size about 0x790 (never allocated alone), from glitch::video::CCommonGLDriver<glitch::video::CProgrammableGLDriver<glitch::video::CGLSLShaderHandler>, glitch::video::detail::CProgrammableGLFunction
template<typename T0, typename T1> struct CCommonGLDriver : glitch::video::CCommonGLDriverBase {
    struct CBuffer;
    struct CFramebuffer;
    struct CRenderBuffer;
    struct CRenderTarget;
    struct CTexture;
    // size 0x20, from glitch::video::CCommonGLDriver<glitch::video::CProgrammableGLDriver<glitch::video::CGLSLShaderHandler>, glitch::video::detail::CProgrammableGLFunction
    struct CBuffer : glitch::video::CCommonGLDriverBase::CBufferBase {
        CBuffer(glitch::video::CCommonGLDriverBase *driver, glitch::video::E_BUFFER_TYPE type, glitch::video::E_BUFFER_USAGE usage, unsigned int size, void *data, bool ownsData)
            : glitch::video::CCommonGLDriverBase::CBufferBase(driver, type, usage, size, data, ownsData) {}
        virtual ~CBuffer(); // slot +0x00
        HEADER_INLINE virtual void bindImpl(bool); // slot +0x0C 0x383756
        HEADER_INLINE virtual void unbindImpl(); // slot +0x10 0x382240
        HEADER_INLINE virtual const Vertex *mapImpl(unsigned int) const; // slot +0x14 0x383950
        HEADER_INLINE virtual void unmapImpl() const; // slot +0x18 0x3828be
        HEADER_INLINE virtual boost::intrusive_ptr<glitch::video::IBuffer> cloneImpl() const; // slot +0x20 0x3845f8

        HEADER_INLINE void update(); // 0x3822e8
    };
    // size 0x40, from glitch::video::CCommonGLDriver<glitch::video::CProgrammableGLDriver<glitch::video::CGLSLShaderHandler>, glitch::video::detail::CProgrammableGLFunction
    struct CFramebuffer : glitch::video::CCommonGLDriverBase::CFramebufferBase {
        virtual ~CFramebuffer(); // slot +0x00
        HEADER_INLINE virtual void bind(); // slot +0x10 0x383cd4

        HEADER_INLINE CFramebuffer(glitch::video::CCommonGLDriver<T0, T1> *, const glitch::core::dimension2di &); // 0x382a04
    };
    // size 0x1C, from glitch::video::CCommonGLDriver<glitch::video::CProgrammableGLDriver<glitch::video::CGLSLShaderHandler>, glitch::video::detail::CProgrammableGLFunction
    struct CRenderBuffer : glitch::video::CCommonGLDriverBase::CRenderBufferBase {
        CRenderBuffer(glitch::video::CCommonGLDriver<T0, T1> *driver, glitch::video::E_PIXEL_FORMAT format, const glitch::core::dimension2di &size)
            : glitch::video::CCommonGLDriverBase::CRenderBufferBase(format, size), m_unk_14(driver), m_unk_18(0) {}
        virtual ~CRenderBuffer(); // slot +0x00
        HEADER_INLINE virtual void unbind(); // slot +0x0C 0x38266e

        HEADER_INLINE void bind(); // 0x382600

        glitch::video::CCommonGLDriver<T0, T1> *m_unk_14; // +0x14
        unsigned int m_unk_18; // +0x18
    };
    // size 0x64, from glitch::video::CCommonGLDriver<glitch::video::CProgrammableGLDriver<glitch::video::CGLSLShaderHandler>, glitch::video::detail::CProgrammableGLFunction
    struct CRenderTarget : glitch::video::CCommonGLDriverBase::CRenderTargetBase {
        CRenderTarget(glitch::video::CCommonGLDriverBase *driver) : glitch::video::CCommonGLDriverBase::CRenderTargetBase(driver) {}
        virtual ~CRenderTarget(); // slot +0x00
        HEADER_INLINE virtual void bind(); // slot +0x10 0x3852b0
        HEADER_INLINE virtual void unbind(); // slot +0x14 0x385662

        static bool isBound(const glitch::video::CCommonGLDriverBase::CRenderTargetBase::SAttachment &attachment);
        HEADER_INLINE void compileAttachment(int, const glitch::video::CCommonGLDriverBase::CRenderTargetBase::SAttachment &) const; // 0x3851f0
    };
    // size 0x44, from glitch::video::CCommonGLDriver<glitch::video::CProgrammableGLDriver<glitch::video::CGLSLShaderHandler>, glitch::video::detail::CProgrammableGLFunction
    struct CTexture : glitch::video::CCommonGLDriverBase::CTextureBase {
        CTexture(const char *name, glitch::video::CCommonGLDriverBase *driver, const glitch::video::STextureDesc &desc) : glitch::video::CCommonGLDriverBase::CTextureBase(name, driver, desc) {}
        virtual ~CTexture(); // slot +0x00
        HEADER_INLINE virtual bool bindImpl(bool); // slot +0x0C 0x386212
        HEADER_INLINE virtual void unbindImpl(); // slot +0x10 0x38553e
        HEADER_INLINE virtual void generateMipmapsImpl(); // slot +0x20 0x385738

        HEADER_INLINE void updateParameters() const; // 0x3818d2
        HEADER_INLINE bool updateData(bool) const; // 0x381aca
        HEADER_INLINE bool update(bool) const; // 0x382126
    };
    CCommonGLDriver(glitch::IDevice *device, glitch::video::IShaderManager *shaderManager) : glitch::video::CCommonGLDriverBase(device, shaderManager) {}
    virtual ~CCommonGLDriver(); // slot +0x00
    HEADER_INLINE virtual bool beginScene(); // slot +0x0C 0x3829a6
    HEADER_INLINE virtual bool endScene(); // slot +0x10 0x3838ce
    HEADER_INLINE virtual bool beginScene2D(); // slot +0x14 0x383062
    HEADER_INLINE virtual bool endScene2D(); // slot +0x18 0x382fcc
    HEADER_INLINE virtual void draw2DRectangle(const glitch::core::recti &, const glitch::core::recti &, const glitch::video::SColor *, const glitch::core::recti *); // slot +0x34 0x384f48
    HEADER_INLINE virtual unsigned int getMaximalPrimitiveCount() const; // slot +0x40 0x38144c
    HEADER_INLINE virtual boost::intrusive_ptr<glitch::video::IBuffer> createBuffer(glitch::video::E_BUFFER_TYPE, glitch::video::E_BUFFER_USAGE, unsigned int, void *, bool); // slot +0x58 0x3833ce
    HEADER_INLINE virtual boost::intrusive_ptr<glitch::video::IRenderBuffer> createRenderBuffer(const glitch::core::dimension2di &, glitch::video::E_PIXEL_FORMAT); // slot +0x60 0x387a8e
    HEADER_INLINE virtual boost::intrusive_ptr<glitch::video::IRenderTarget> createRenderTarget(const boost::intrusive_ptr<glitch::video::ITexture> &, unsigned int); // slot +0x64 0x38793a
    HEADER_INLINE virtual boost::intrusive_ptr<glitch::video::IRenderTarget> createMultipleRenderTarget(); // slot +0x68 0x383f12
    HEADER_INLINE virtual boost::intrusive_ptr<glitch::video::CImage> createScreenShot(); // slot +0x78 0x3842ea
    HEADER_INLINE virtual bool captureFramebufferImpl(const boost::intrusive_ptr<glitch::video::ITexture> &, const glitch::core::position2d<int> &, const glitch::core::recti &, unsigned char, glitch::video::E_TEXTURE_CUBE_MAP_FACE, bool); // slot +0x7C 0x381456
    HEADER_INLINE virtual int swapBuffers(int); // slot +0x84 0x3833ae
    HEADER_INLINE virtual void clearBuffers(int); // slot +0x88 0x38316a
    HEADER_INLINE virtual void setBlendEnable(bool); // slot +0x94 0x382f84
    HEADER_INLINE virtual void setBlendColor(glitch::video::SColor); // slot +0x9C 0x3841cc
    HEADER_INLINE virtual void setBlendEquation(glitch::video::E_BLEND_EQUATION); // slot +0xA4 0x382f42
    HEADER_INLINE virtual void setBlendFunc(glitch::video::E_BLEND_FACTOR, glitch::video::E_BLEND_FACTOR); // slot +0xAC 0x382ee6
    HEADER_INLINE virtual void setColorMask(bool, bool, bool, bool); // slot +0xB4 0x38343e
    HEADER_INLINE virtual void setClearColor(glitch::video::SColor); // slot +0xBC 0x383b44
    HEADER_INLINE virtual void setCullFaceEnable(bool); // slot +0xC4 0x382e9e
    HEADER_INLINE virtual void setCullFace(glitch::video::E_FACE_SIDE); // slot +0xCC 0x382e5c
    HEADER_INLINE virtual void setFrontFace(glitch::video::E_FACE_WINDING); // slot +0xD4 0x3838fc
    HEADER_INLINE virtual void setDepthTestEnable(bool); // slot +0xDC 0x382e14
    HEADER_INLINE virtual void setDepthFunc(glitch::video::E_COMPARE_FUNC); // slot +0xE4 0x382dd2
    HEADER_INLINE virtual void setDepthMask(bool); // slot +0xEC 0x383afe
    HEADER_INLINE virtual void setClearDepth(float); // slot +0xF4 0x382d96
    HEADER_INLINE virtual void setDepthRange(float, float); // slot +0xFC 0x38415c
    HEADER_INLINE virtual void setDitherEnable(bool); // slot +0x104 0x382d4e
    HEADER_INLINE virtual void setLineWidth(float); // slot +0x10C 0x382d06
    HEADER_INLINE virtual void setPointSize(float); // slot +0x114 0x383366
    HEADER_INLINE virtual void setPolygonModeFront(glitch::video::E_POLYGON_MODE); // slot +0x11C 0x38476e
    HEADER_INLINE virtual void setPolygonModeBack(glitch::video::E_POLYGON_MODE); // slot +0x124 0x382cbc
    HEADER_INLINE virtual void setPolygonOffsetFillEnable(bool); // slot +0x12C 0x382c74
    HEADER_INLINE virtual void setPolygonOffsetLineEnable(bool); // slot +0x134 0x382c2c
    HEADER_INLINE virtual void setPolygonOffsetPointEnable(bool); // slot +0x13C 0x382be4
    HEADER_INLINE virtual void setPolygonOffset(float, float); // slot +0x144 0x382b74
    HEADER_INLINE virtual void setSampleAlphaToCoverageEnable(bool); // slot +0x14C 0x382b2c
    HEADER_INLINE virtual void setSampleCoverageEnable(bool); // slot +0x154 0x382ae4
    HEADER_INLINE virtual void setSampleCoverageInvert(bool); // slot +0x15C 0x383d84
    HEADER_INLINE virtual void setSampleCoverageValue(float); // slot +0x164 0x383aac
    HEADER_INLINE virtual void setScissorEnable(bool); // slot +0x16C 0x383a64
    HEADER_INLINE virtual void setScissor(const glitch::core::recti &); // slot +0x174 0x383bce
    HEADER_INLINE virtual void setStencilTestEnable(bool); // slot +0x17C 0x382a9c
    HEADER_INLINE virtual void setStencilFunc(glitch::video::E_COMPARE_FUNC); // slot +0x184 0x3834bc
    HEADER_INLINE virtual void setStencilFuncRef(unsigned char); // slot +0x18C 0x383602
    HEADER_INLINE virtual void setStencilFuncMask(unsigned char); // slot +0x194 0x38359a
    HEADER_INLINE virtual void setStencilOpFail(glitch::video::E_STENCIL_OP); // slot +0x19C 0x3836e0
    HEADER_INLINE virtual void setStencilOpZFail(glitch::video::E_STENCIL_OP); // slot +0x1A4 0x38366a
    HEADER_INLINE virtual void setStencilOpZPass(glitch::video::E_STENCIL_OP); // slot +0x1AC 0x383524
    HEADER_INLINE virtual void setStencilMask(unsigned char); // slot +0x1B4 0x383a1e
    HEADER_INLINE virtual void setClearStencil(unsigned char); // slot +0x1BC 0x382a56
    HEADER_INLINE virtual void setRenderState(const glitch::video::detail::driver::SRenderState &); // slot +0x1C4 0x384146
    HEADER_INLINE virtual void setViewportImpl(const glitch::core::recti &); // slot +0x1C8 0x383dd4
    HEADER_INLINE virtual bool drawImpl(const boost::intrusive_ptr<const glitch::video::CVertexStreams> &, const glitch::video::CPrimitiveStream &, glitch::video::CDriverBinding **); // slot +0x1E0 0x387cca
    HEADER_INLINE virtual boost::intrusive_ptr<glitch::video::ITexture> createTextureImpl(const char *, const glitch::video::STextureDesc &); // slot +0x1E4 0x3875f8
    HEADER_INLINE virtual void commitCurrentMaterial(); // slot +0x1E8 0x38752e
    HEADER_INLINE virtual void commitMaterialRenderer(glitch::video::CMaterialRenderer *); // slot +0x1EC 0x384e7e

    HEADER_INLINE void disableRenderStatePolygonOffset(); // 0x381584
    HEADER_INLINE void setBuffer(glitch::video::E_BUFFER_TYPE, unsigned int); // 0x3822a2
    HEADER_INLINE glitch::video::IBuffer *updateBinding(glitch::video::IBuffer *); // 0x3823ca
    HEADER_INLINE const Vertex *setBuffer(glitch::video::IBuffer *); // 0x382406
    HEADER_INLINE void restoreRenderState(); // 0x3847b8
    HEADER_INLINE bool setTexture(unsigned int, glitch::video::ITexture *, glitch::video::E_TEXTURE_TYPE); // 0x38510e
    HEADER_INLINE bool disableTextures(unsigned int); // 0x38585a
    HEADER_INLINE bool genericDriverInit(const glitch::core::dimension2di &, bool); // 0x3864dc
    HEADER_INLINE void commitCurrentMaterialImpl(unsigned char); // 0x3874a8
    HEADER_INLINE void commitPassParameters(unsigned char, const glitch::video::CVertexStreams *, const unsigned char *); // 0x387c74
    template<typename M0> void applyRenderStateBlend(const M0 &); // 0x38145e
    template<typename M0> void applyRenderStateCullFace(const M0 &); // 0x3815be
    template<typename M0> void applyRenderStateDepthTest(const M0 &); // 0x381622
    template<typename M0> void applyRenderStatePolygonOffset(const M0 &); // 0x381686
    template<typename M0> void applyRenderStateSampleCoverage(const M0 &); // 0x38176e
    template<typename M0> void applyRenderStateStencil(const M0 &); // 0x3817e2
    template<typename M0> void applyRenderStateScissor(const M0 &); // 0x3824de
    template<typename M0> void applyRenderStateNonGrouped(const M0 &); // 0x383f56
};
}}

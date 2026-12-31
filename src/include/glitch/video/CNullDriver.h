#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/video/IBuffer.h"
#include "glitch/video/ITexture.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/core/CMatrix4.h"

namespace glitch { namespace video {
// size 0x204
struct CNullDriver : glitch::video::IVideoDriver {
    struct CBuffer;
    struct CFramebuffer;
    struct CTexture;
    // size 0x14
    struct CBuffer : glitch::video::IBuffer {
        CBuffer(glitch::video::E_BUFFER_TYPE type, glitch::video::E_BUFFER_USAGE usage, unsigned int size, void *data, bool isOwned) : glitch::video::IBuffer(type, usage, size, data, isOwned) {}
        HEADER_INLINE virtual ~CBuffer(); // slot +0x00 0x37fc3c
        virtual void bindImpl(bool); // slot +0x0C 0x37f2f0
        virtual void unbindImpl(); // slot +0x10 0x37f2f6
        virtual const Vertex *mapImpl(unsigned int) const; // slot +0x14 0x37f2fc
        virtual void unmapImpl() const; // slot +0x18 0x37f304
        virtual int getMappedPtr() const; // slot +0x1C 0x37f30a
        virtual boost::intrusive_ptr<glitch::video::IBuffer> cloneImpl() const; // slot +0x20 0x37f6b2
    };
    // size 0x3C
    struct CFramebuffer : glitch::video::IVideoDriver::IFramebuffer {
        CFramebuffer(glitch::video::IVideoDriver *driver, const glitch::core::dimension2di &size) : glitch::video::IVideoDriver::IFramebuffer(driver, size) {}
        HEADER_IMPLICIT(virtual ~CFramebuffer();) // slot +0x00 0x37fcc8
        virtual void bind(); // slot +0x10 0x37f344
        virtual void unbind(); // slot +0x14 0x37f34a

    };
    // size 0x40
    struct CTexture : glitch::video::ITexture {
        CTexture(const char *name, glitch::video::IVideoDriver *driver, const glitch::video::STextureDesc &description) : glitch::video::ITexture(name, driver, description) {}
        HEADER_INLINE virtual ~CTexture(); // slot +0x00 0x37fc82
        virtual bool bindImpl(bool); // slot +0x0C 0x37f312
        virtual void unbindImpl(); // slot +0x10 0x37f322
        virtual void *mapImpl(unsigned char, glitch::video::E_TEXTURE_CUBE_MAP_FACE, unsigned char); // slot +0x14 0x37f328
        virtual void unmapImpl() const; // slot +0x18 0x37f330
        virtual int getMappedPtr() const; // slot +0x1C 0x37f336
        virtual void generateMipmapsImpl(); // slot +0x20 0x37f33e
    };
    virtual ~CNullDriver(); // slot +0x00 0x37f892
    virtual bool beginScene(); // slot +0x0C 0x37f350
    virtual bool endScene(); // slot +0x10 0x37f764
    virtual bool beginScene2D(); // slot +0x14 0x37f372
    virtual bool endScene2D(); // slot +0x18 0x37f37c
    virtual void draw2DLine(const glitch::core::position2d<int> &, const glitch::core::position2d<int> &, glitch::video::SColor); // slot +0x2C 0x37f63e
    virtual void draw2DRectangle(const glitch::core::recti &, const glitch::core::recti &, const glitch::video::SColor *, const glitch::core::recti *); // slot +0x34 0x37f644
    virtual glitch::video::E_DRIVER_TYPE getDriverType() const; // slot +0x3C 0x37f654
    HEADER_INLINE virtual bool checkDriverReset(); // slot +0x44 0x3aac80
    virtual int getColorFormat() const; // slot +0x48 0x37f64a
    virtual void setTransform(glitch::video::E_TRANSFORMATION_STATE, const glitch::core::matrix4 &); // slot +0x4C 0x37f736
    virtual glitch::core::matrix4 *getTransform(glitch::video::E_TRANSFORMATION_STATE) const; // slot +0x50 0x37f602
    virtual void restoreShadowState(); // slot +0x54 0x37f66e
    virtual boost::intrusive_ptr<glitch::video::IBuffer> createBuffer(glitch::video::E_BUFFER_TYPE, glitch::video::E_BUFFER_USAGE, unsigned int, void *, bool); // slot +0x58 0x37f8d2
    virtual boost::intrusive_ptr<glitch::video::IRenderBuffer> createRenderBuffer(const glitch::core::dimension2di &, glitch::video::E_PIXEL_FORMAT); // slot +0x60 0x37f682
    virtual boost::intrusive_ptr<glitch::video::IRenderTarget> createRenderTarget(const boost::intrusive_ptr<glitch::video::ITexture> &, unsigned int); // slot +0x64 0x37f692
    virtual boost::intrusive_ptr<glitch::video::IRenderTarget> createMultipleRenderTarget(); // slot +0x68 0x37f8c2
    virtual boost::intrusive_ptr<glitch::video::CImage> createScreenShot(); // slot +0x78 0x37f6a2
    virtual bool captureFramebufferImpl(const boost::intrusive_ptr<glitch::video::ITexture> &, const glitch::core::position2d<int> &, const glitch::core::recti &, unsigned char, glitch::video::E_TEXTURE_CUBE_MAP_FACE, bool); // slot +0x7C 0x37f35a
    virtual int swapBuffers(int); // slot +0x84 0x37f362
    virtual void clearBuffers(int); // slot +0x88 0x37f36c
    virtual bool getBlendEnable() const; // slot +0x90 0x37f386
    virtual void setBlendEnable(bool); // slot +0x94 0x37f512
    virtual glitch::video::SColor getBlendColor() const; // slot +0x98 0x37f8b2
    virtual void setBlendColor(glitch::video::SColor); // slot +0x9C 0x37f518
    virtual glitch::video::E_BLEND_EQUATION getBlendEquation() const; // slot +0xA0 0x37f38e
    virtual void setBlendEquation(glitch::video::E_BLEND_EQUATION); // slot +0xA4 0x37f51e
    virtual void getBlendFunc(glitch::video::E_BLEND_FACTOR &, glitch::video::E_BLEND_FACTOR &) const; // slot +0xA8 0x37f396
    virtual void setBlendFunc(glitch::video::E_BLEND_FACTOR, glitch::video::E_BLEND_FACTOR); // slot +0xAC 0x37f524
    virtual void getColorMask(bool &, bool &, bool &, bool &) const; // slot +0xB0 0x37f3ae
    virtual void setColorMask(bool, bool, bool, bool); // slot +0xB4 0x37f52a
    virtual glitch::video::SColor getClearColor() const; // slot +0xB8 0x37f3cc
    virtual void setClearColor(glitch::video::SColor); // slot +0xBC 0x37f530
    virtual bool getCullFaceEnable() const; // slot +0xC0 0x37f3dc
    virtual void setCullFaceEnable(bool); // slot +0xC4 0x37f536
    virtual glitch::video::E_FACE_SIDE getCullFace() const; // slot +0xC8 0x37f3e4
    virtual void setCullFace(glitch::video::E_FACE_SIDE); // slot +0xCC 0x37f53c
    virtual glitch::video::E_FACE_WINDING getFrontFace() const; // slot +0xD0 0x37f3ec
    virtual void setFrontFace(glitch::video::E_FACE_WINDING); // slot +0xD4 0x37f542
    virtual bool getDepthTestEnable() const; // slot +0xD8 0x37f3f4
    virtual void setDepthTestEnable(bool); // slot +0xDC 0x37f548
    virtual glitch::video::E_COMPARE_FUNC getDepthFunc() const; // slot +0xE0 0x37f3fc
    virtual void setDepthFunc(glitch::video::E_COMPARE_FUNC); // slot +0xE4 0x37f54e
    virtual bool getDepthMask() const; // slot +0xE8 0x37f406
    virtual void setDepthMask(bool); // slot +0xEC 0x37f554
    virtual float getClearDepth() const; // slot +0xF0 0x37f410
    virtual void setClearDepth(float); // slot +0xF4 0x37f55a
    virtual void getDepthRange(float &, float &) const; // slot +0xF8 0x37f418
    virtual void setDepthRange(float, float); // slot +0xFC 0x37f560
    virtual bool getDitherEnable() const; // slot +0x100 0x37f430
    virtual void setDitherEnable(bool); // slot +0x104 0x37f566
    virtual float getLineWidth() const; // slot +0x108 0x37f438
    virtual void setLineWidth(float); // slot +0x10C 0x37f56c
    virtual float getPointSize() const; // slot +0x110 0x37f440
    virtual void setPointSize(float); // slot +0x114 0x37f572
    virtual glitch::video::E_POLYGON_MODE getPolygonModeFront() const; // slot +0x118 0x37f448
    virtual void setPolygonModeFront(glitch::video::E_POLYGON_MODE); // slot +0x11C 0x37f578
    virtual glitch::video::E_POLYGON_MODE getPolygonModeBack() const; // slot +0x120 0x37f450
    virtual void setPolygonModeBack(glitch::video::E_POLYGON_MODE); // slot +0x124 0x37f57e
    virtual bool getPolygonOffsetFillEnable() const; // slot +0x128 0x37f458
    virtual void setPolygonOffsetFillEnable(bool); // slot +0x12C 0x37f584
    virtual bool getPolygonOffsetLineEnable() const; // slot +0x130 0x37f460
    virtual void setPolygonOffsetLineEnable(bool); // slot +0x134 0x37f58a
    virtual bool getPolygonOffsetPointEnable() const; // slot +0x138 0x37f468
    virtual void setPolygonOffsetPointEnable(bool); // slot +0x13C 0x37f590
    virtual void getPolygonOffset(float &, float &) const; // slot +0x140 0x37f470
    virtual void setPolygonOffset(float, float); // slot +0x144 0x37f596
    virtual bool getSampleAlphaToCoverageEnable() const; // slot +0x148 0x37f488
    virtual void setSampleAlphaToCoverageEnable(bool); // slot +0x14C 0x37f59c
    virtual bool getSampleCoverageEnable() const; // slot +0x150 0x37f490
    virtual void setSampleCoverageEnable(bool); // slot +0x154 0x37f5a2
    virtual bool getSampleCoverageInvert() const; // slot +0x158 0x37f498
    virtual void setSampleCoverageInvert(bool); // slot +0x15C 0x37f5a8
    virtual float getSampleCoverageValue() const; // slot +0x160 0x37f4a0
    virtual void setSampleCoverageValue(float); // slot +0x164 0x37f5ae
    virtual bool getScissorEnable() const; // slot +0x168 0x37f4a8
    virtual void setScissorEnable(bool); // slot +0x16C 0x37f5b4
    virtual int *getScissor() const; // slot +0x170 0x37f4b0
    virtual void setScissor(const glitch::core::recti &); // slot +0x174 0x37f5ba
    virtual bool getStencilTestEnable() const; // slot +0x178 0x37f4c4
    virtual void setStencilTestEnable(bool); // slot +0x17C 0x37f5c0
    virtual glitch::video::E_COMPARE_FUNC getStencilFunc() const; // slot +0x180 0x37f4cc
    virtual void setStencilFunc(glitch::video::E_COMPARE_FUNC); // slot +0x184 0x37f5c6
    virtual unsigned char getStencilFuncRef(bool *) const; // slot +0x188 0x37f4d6
    virtual void setStencilFuncRef(unsigned char); // slot +0x18C 0x37f5cc
    virtual unsigned char getStencilFuncMask(bool *) const; // slot +0x190 0x37f4de
    virtual void setStencilFuncMask(unsigned char); // slot +0x194 0x37f5d2
    virtual glitch::video::E_STENCIL_OP getStencilOpFail() const; // slot +0x198 0x37f4e8
    virtual void setStencilOpFail(glitch::video::E_STENCIL_OP); // slot +0x19C 0x37f5d8
    virtual glitch::video::E_STENCIL_OP getStencilOpZFail() const; // slot +0x1A0 0x37f4f0
    virtual void setStencilOpZFail(glitch::video::E_STENCIL_OP); // slot +0x1A4 0x37f5de
    virtual glitch::video::E_STENCIL_OP getStencilOpZPass() const; // slot +0x1A8 0x37f4f8
    virtual void setStencilOpZPass(glitch::video::E_STENCIL_OP); // slot +0x1AC 0x37f5e4
    virtual unsigned char getStencilMask(bool *) const; // slot +0x1B0 0x37f500
    virtual void setStencilMask(unsigned char); // slot +0x1B4 0x37f5ea
    virtual unsigned char getClearStencil() const; // slot +0x1B8 0x37f50a
    virtual void setClearStencil(unsigned char); // slot +0x1BC 0x37f5f0
    virtual void getRenderState(glitch::video::detail::driver::SRenderState &) const; // slot +0x1C0 0x37f5f6
    virtual void setRenderState(const glitch::video::detail::driver::SRenderState &); // slot +0x1C4 0x37f5fc
    virtual void setViewportImpl(const glitch::core::recti &); // slot +0x1C8 0x37f630
    virtual int getMaxUserClipPlanes() const; // slot +0x1CC 0x37f636
    virtual bool drawImpl(const boost::intrusive_ptr<const glitch::video::CVertexStreams> &, const glitch::video::CPrimitiveStream &, glitch::video::CDriverBinding **); // slot +0x1E0 0x37f674
    virtual boost::intrusive_ptr<glitch::video::ITexture> createTextureImpl(const char *, const glitch::video::STextureDesc &); // slot +0x1E4 0x37fbc4
    virtual void commitCurrentMaterial(); // slot +0x1E8 0x37f61c
    virtual void commitMaterialRenderer(glitch::video::CMaterialRenderer *); // slot +0x1EC 0x37f622
    virtual void onMaterialDestroyed(glitch::video::CMaterial *); // slot +0x1F0 0x37f65c
    virtual bool setRenderTarget(const boost::intrusive_ptr<glitch::video::ITexture> &, int); // slot +0x1F8 0x37f628
    virtual void beginCompile(glitch::video::IVideoDriver::ICompileData *); // slot +0x1FC 0x37f662
    virtual void endCompile(); // slot +0x200 0x37f668
    virtual void commitCurrentMaterial(bool); // slot +0x204 0x37f67c

    CNullDriver(glitch::video::IVideoDriver *); // 0x37f93c
    CNullDriver(glitch::IDevice *); // 0x37fa14
    void initDriver(); // 0x37f7c2

    glitch::core::matrix4 m_transformations[3]; // +0x138
};
}}
SIZE_IS(glitch::video::CNullDriver, 0x204);
SIZE_IS(glitch::video::CNullDriver::CBuffer, 0x14);
SIZE_IS(glitch::video::CNullDriver::CFramebuffer, 0x3C);
AT(glitch::video::CNullDriver::CFramebuffer, m_unk_2C, 0x2C);
SIZE_IS(glitch::video::CNullDriver::CTexture, 0x40);

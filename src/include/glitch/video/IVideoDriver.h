#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/IReferenceCounted.h"
#include "glitch/core/dimension2d.h"
#include "glitch/video/CFPSCounter.h"
#include "glitch/video/CGlobalMaterialParameterManager.h"
#include "glitch/video/CLight.h"
#include "glitch/video/IRenderTarget.h"
#include "glitch/video/IBatchBaker.h"

namespace glitch { namespace video {
// size about 0x138 (never allocated alone)
struct IVideoDriver : glitch::IReferenceCounted {
    struct ICompileData;
    struct IFramebuffer;
    template<typename T0> struct SIdValidScreenPosCoordType { enum { value = false }; };
    // size about 0x3C (never allocated alone)
    struct IFramebuffer : glitch::video::IRenderTarget {
        HEADER_IMPLICIT(virtual ~IFramebuffer();) // slot +0x00 0x3821a4

        IFramebuffer(glitch::video::IVideoDriver *driver, const glitch::core::dimension2di &size) : glitch::video::IRenderTarget(driver, size), m_unk_2C(0, 0), m_unk_34(0, 0) {}

        glitch::core::position2d<int> m_unk_2C; // +0x2C, the part of the screen that is used: its position ...
        glitch::core::dimension2di m_unk_34; // +0x34, ... and what is left over of the width and of the height
    };
    virtual ~IVideoDriver(); // slot +0x00 0x396e4a
    virtual bool beginScene(); // slot +0x0C 0x394c0a
    virtual bool endScene(); // slot +0x10 0x39507c
    virtual bool beginScene2D() = 0; // slot +0x14
    virtual bool endScene2D() = 0; // slot +0x18
    virtual void draw3DLine(const glitch::core::vector3df &, const glitch::core::vector3df &, glitch::video::SColor); // slot +0x1C 0x397684
    virtual void draw3DLines(glitch::core::vector3df *, unsigned short *, glitch::video::SColor *, unsigned int, unsigned int); // slot +0x20 0x397526
    virtual void draw3DTriangle(const glitch::core::triangle3df &, glitch::video::SColor); // slot +0x24 0x395586
    virtual void draw3DBox(const glitch::core::aabbox3df &, glitch::video::SColor); // slot +0x28 0x394e80
    virtual void draw2DLine(const glitch::core::position2d<int> &, const glitch::core::position2d<int> &, glitch::video::SColor); // slot +0x2C 0x3971ec
    virtual void draw2DLines(glitch::core::position2d<int> *, unsigned short *, glitch::video::SColor *, unsigned int, unsigned int); // slot +0x30 0x396c94
    virtual void draw2DRectangle(const glitch::core::recti &, const glitch::core::recti &, const glitch::video::SColor *, const glitch::core::recti *) = 0; // slot +0x34
    virtual void draw(const boost::intrusive_ptr<const glitch::video::CVertexStreams> &, const glitch::video::CPrimitiveStream &, glitch::video::CDriverBinding **, const boost::intrusive_ptr<const glitch::scene::CMeshBuffer> &); // slot +0x38 0x3969fe
    virtual glitch::video::E_DRIVER_TYPE getDriverType() const = 0; // slot +0x3C
    virtual unsigned int getMaximalPrimitiveCount() const; // slot +0x40 0x394d3e
    virtual bool checkDriverReset(); // slot +0x44 0x394c52
    virtual int getColorFormat() const = 0; // slot +0x48
    virtual void setTransform(glitch::video::E_TRANSFORMATION_STATE, const glitch::core::matrix4 &) = 0; // slot +0x4C
    virtual glitch::core::matrix4 *getTransform(glitch::video::E_TRANSFORMATION_STATE) const = 0; // slot +0x50
    virtual void restoreShadowState() = 0; // slot +0x54
    virtual boost::intrusive_ptr<glitch::video::IBuffer> createBuffer(glitch::video::E_BUFFER_TYPE, glitch::video::E_BUFFER_USAGE, unsigned int, void *, bool) = 0; // slot +0x58
    virtual void setMaxTextureSize(const glitch::core::dimension2di &); // slot +0x5C 0x394cf8
    virtual boost::intrusive_ptr<glitch::video::IRenderBuffer> createRenderBuffer(const glitch::core::dimension2di &, glitch::video::E_PIXEL_FORMAT) = 0; // slot +0x60
    virtual boost::intrusive_ptr<glitch::video::IRenderTarget> createRenderTarget(const boost::intrusive_ptr<glitch::video::ITexture> &, unsigned int) = 0; // slot +0x64
    virtual boost::intrusive_ptr<glitch::video::IRenderTarget> createMultipleRenderTarget() = 0; // slot +0x68
    virtual void pushRenderTarget(const boost::intrusive_ptr<glitch::video::IRenderTarget> &); // slot +0x6C 0x396608
    virtual boost::intrusive_ptr<glitch::video::IRenderTarget> popRenderTarget(); // slot +0x70 0x396564
    virtual void onResize(const glitch::core::dimension2di &); // slot +0x74 0x395d9c
    virtual boost::intrusive_ptr<glitch::video::CImage> createScreenShot() = 0; // slot +0x78
    virtual bool captureFramebufferImpl(const boost::intrusive_ptr<glitch::video::ITexture> &, const glitch::core::position2d<int> &, const glitch::core::recti &, unsigned char, glitch::video::E_TEXTURE_CUBE_MAP_FACE, bool) = 0; // slot +0x7C
    virtual void setOption(unsigned int, bool); // slot +0x80 0x394d0e
    virtual int swapBuffers(int) = 0; // slot +0x84
    virtual void clearBuffers(int) = 0; // slot +0x88
    virtual void removeUnused(); // slot +0x8C 0x395aea
    virtual bool getBlendEnable() const = 0; // slot +0x90
    virtual void setBlendEnable(bool) = 0; // slot +0x94
    virtual glitch::video::SColor getBlendColor() const = 0; // slot +0x98
    virtual void setBlendColor(glitch::video::SColor) = 0; // slot +0x9C
    virtual glitch::video::E_BLEND_EQUATION getBlendEquation() const = 0; // slot +0xA0
    virtual void setBlendEquation(glitch::video::E_BLEND_EQUATION) = 0; // slot +0xA4
    virtual void getBlendFunc(glitch::video::E_BLEND_FACTOR &, glitch::video::E_BLEND_FACTOR &) const = 0; // slot +0xA8
    virtual void setBlendFunc(glitch::video::E_BLEND_FACTOR, glitch::video::E_BLEND_FACTOR) = 0; // slot +0xAC
    virtual void getColorMask(bool &, bool &, bool &, bool &) const = 0; // slot +0xB0
    virtual void setColorMask(bool, bool, bool, bool) = 0; // slot +0xB4
    virtual glitch::video::SColor getClearColor() const = 0; // slot +0xB8
    virtual void setClearColor(glitch::video::SColor) = 0; // slot +0xBC
    virtual bool getCullFaceEnable() const = 0; // slot +0xC0
    virtual void setCullFaceEnable(bool) = 0; // slot +0xC4
    virtual glitch::video::E_FACE_SIDE getCullFace() const = 0; // slot +0xC8
    virtual void setCullFace(glitch::video::E_FACE_SIDE) = 0; // slot +0xCC
    virtual glitch::video::E_FACE_WINDING getFrontFace() const = 0; // slot +0xD0
    virtual void setFrontFace(glitch::video::E_FACE_WINDING) = 0; // slot +0xD4
    virtual bool getDepthTestEnable() const = 0; // slot +0xD8
    virtual void setDepthTestEnable(bool) = 0; // slot +0xDC
    virtual glitch::video::E_COMPARE_FUNC getDepthFunc() const = 0; // slot +0xE0
    virtual void setDepthFunc(glitch::video::E_COMPARE_FUNC) = 0; // slot +0xE4
    virtual bool getDepthMask() const = 0; // slot +0xE8
    virtual void setDepthMask(bool) = 0; // slot +0xEC
    virtual float getClearDepth() const = 0; // slot +0xF0
    virtual void setClearDepth(float) = 0; // slot +0xF4
    virtual void getDepthRange(float &, float &) const = 0; // slot +0xF8
    virtual void setDepthRange(float, float) = 0; // slot +0xFC
    virtual bool getDitherEnable() const = 0; // slot +0x100
    virtual void setDitherEnable(bool) = 0; // slot +0x104
    virtual float getLineWidth() const = 0; // slot +0x108
    virtual void setLineWidth(float) = 0; // slot +0x10C
    virtual float getPointSize() const = 0; // slot +0x110
    virtual void setPointSize(float) = 0; // slot +0x114
    virtual glitch::video::E_POLYGON_MODE getPolygonModeFront() const = 0; // slot +0x118
    virtual void setPolygonModeFront(glitch::video::E_POLYGON_MODE) = 0; // slot +0x11C
    virtual glitch::video::E_POLYGON_MODE getPolygonModeBack() const = 0; // slot +0x120
    virtual void setPolygonModeBack(glitch::video::E_POLYGON_MODE) = 0; // slot +0x124
    virtual bool getPolygonOffsetFillEnable() const = 0; // slot +0x128
    virtual void setPolygonOffsetFillEnable(bool) = 0; // slot +0x12C
    virtual bool getPolygonOffsetLineEnable() const = 0; // slot +0x130
    virtual void setPolygonOffsetLineEnable(bool) = 0; // slot +0x134
    virtual bool getPolygonOffsetPointEnable() const = 0; // slot +0x138
    virtual void setPolygonOffsetPointEnable(bool) = 0; // slot +0x13C
    virtual void getPolygonOffset(float &, float &) const = 0; // slot +0x140
    virtual void setPolygonOffset(float, float) = 0; // slot +0x144
    virtual bool getSampleAlphaToCoverageEnable() const = 0; // slot +0x148
    virtual void setSampleAlphaToCoverageEnable(bool) = 0; // slot +0x14C
    virtual bool getSampleCoverageEnable() const = 0; // slot +0x150
    virtual void setSampleCoverageEnable(bool) = 0; // slot +0x154
    virtual bool getSampleCoverageInvert() const = 0; // slot +0x158
    virtual void setSampleCoverageInvert(bool) = 0; // slot +0x15C
    virtual float getSampleCoverageValue() const = 0; // slot +0x160
    virtual void setSampleCoverageValue(float) = 0; // slot +0x164
    virtual bool getScissorEnable() const = 0; // slot +0x168
    virtual void setScissorEnable(bool) = 0; // slot +0x16C
    virtual int *getScissor() const = 0; // slot +0x170
    virtual void setScissor(const glitch::core::recti &) = 0; // slot +0x174
    virtual bool getStencilTestEnable() const = 0; // slot +0x178
    virtual void setStencilTestEnable(bool) = 0; // slot +0x17C
    virtual glitch::video::E_COMPARE_FUNC getStencilFunc() const = 0; // slot +0x180
    virtual void setStencilFunc(glitch::video::E_COMPARE_FUNC) = 0; // slot +0x184
    virtual unsigned char getStencilFuncRef(bool *) const = 0; // slot +0x188
    virtual void setStencilFuncRef(unsigned char) = 0; // slot +0x18C
    virtual unsigned char getStencilFuncMask(bool *) const = 0; // slot +0x190
    virtual void setStencilFuncMask(unsigned char) = 0; // slot +0x194
    virtual glitch::video::E_STENCIL_OP getStencilOpFail() const = 0; // slot +0x198
    virtual void setStencilOpFail(glitch::video::E_STENCIL_OP) = 0; // slot +0x19C
    virtual glitch::video::E_STENCIL_OP getStencilOpZFail() const = 0; // slot +0x1A0
    virtual void setStencilOpZFail(glitch::video::E_STENCIL_OP) = 0; // slot +0x1A4
    virtual glitch::video::E_STENCIL_OP getStencilOpZPass() const = 0; // slot +0x1A8
    virtual void setStencilOpZPass(glitch::video::E_STENCIL_OP) = 0; // slot +0x1AC
    virtual unsigned char getStencilMask(bool *) const = 0; // slot +0x1B0
    virtual void setStencilMask(unsigned char) = 0; // slot +0x1B4
    virtual unsigned char getClearStencil() const = 0; // slot +0x1B8
    virtual void setClearStencil(unsigned char) = 0; // slot +0x1BC
    virtual void getRenderState(glitch::video::detail::driver::SRenderState &) const = 0; // slot +0x1C0
    virtual void setRenderState(const glitch::video::detail::driver::SRenderState &) = 0; // slot +0x1C4
    virtual void setViewportImpl(const glitch::core::recti &) = 0; // slot +0x1C8
    virtual int getMaxUserClipPlanes() const = 0; // slot +0x1CC
    virtual glitch::video::E_DRIVER_ALLOCATION_RESULT getProcessBuffer(glitch::video::E_PROCESS_BUFFER_TYPE, unsigned int, unsigned int, unsigned int, const boost::intrusive_ptr<glitch::video::CVertexStreams> &, glitch::video::CDriverBinding **, bool); // slot +0x1D0 0x397b4a
    virtual void releaseProcessBuffer(glitch::video::E_PROCESS_BUFFER_TYPE, const boost::intrusive_ptr<glitch::video::CVertexStreams> &, unsigned int, unsigned int, glitch::video::CDriverBinding *); // slot +0x1D4 0x397a0a
    virtual glitch::video::CDriverBinding *createBinding(); // slot +0x1D8 0x394faa
    virtual void flush(); // slot +0x1DC 0x39664c
    virtual bool drawImpl(const boost::intrusive_ptr<const glitch::video::CVertexStreams> &, const glitch::video::CPrimitiveStream &, glitch::video::CDriverBinding **) = 0; // slot +0x1E0
    virtual boost::intrusive_ptr<glitch::video::ITexture> createTextureImpl(const char *, const glitch::video::STextureDesc &) = 0; // slot +0x1E4
    virtual void commitCurrentMaterial() = 0; // slot +0x1E8
    virtual void commitMaterialRenderer(glitch::video::CMaterialRenderer *) = 0; // slot +0x1EC
    virtual void onMaterialDestroyed(glitch::video::CMaterial *); // slot +0x1F0 0x3957f0
    virtual void onShaderDestroyed(glitch::video::IShader *); // slot +0x1F4 0x394c34

    IVideoDriver(glitch::IDevice *, glitch::video::IShaderManager *, glitch::video::CMaterialRendererManager *, glitch::video::CTextureManager *, glitch::video::CGlobalMaterialParameterManager *, const boost::intrusive_ptr<glitch::video::CLight> &); // 0x3950da
    HEADER_INLINE void setMaterial(const boost::intrusive_ptr<glitch::video::CMaterial> &, const boost::intrusive_ptr<glitch::video::CVertexAttributeMap> *); // 0x113d6
    HEADER_INLINE void setMaterial(const boost::intrusive_ptr<glitch::video::CMaterial> &, const boost::intrusive_ptr<const glitch::video::CMaterialVertexAttributeMap> &); // 0x2bfae
    HEADER_INLINE void drawMeshBuffer(const boost::intrusive_ptr<const glitch::scene::CMeshBuffer> &); // 0x2c4dc
    HEADER_INLINE void draw(const boost::intrusive_ptr<const glitch::video::CVertexStreams> &, const glitch::video::CPrimitiveStream &, glitch::video::CDriverBinding **); // 0x2d6a0
    HEADER_INLINE void setViewport(const glitch::core::recti &); // 0x11727e
    HEADER_INLINE glitch::video::E_DRIVER_ALLOCATION_RESULT getProcessBuffer(glitch::video::E_PROCESS_BUFFER_TYPE, unsigned int, const boost::intrusive_ptr<glitch::scene::CMeshBuffer> &, bool); // 0x2db2da
    HEADER_INLINE void removeBatchBaker(); // 0x37dc1a
    HEADER_INLINE void unregisterRenderBuffer(glitch::video::IRenderBuffer *); // 0x38273a
    const boost::intrusive_ptr<glitch::video::CLight> &getEmptyLight() const { return m_unk_18; } // only inlined in the original
    glitch::IDevice *getDevice() const { return m_device; } // only inlined in the original
    void resetDefaultDynamicLight(); // 0x394b9e
    glitch::core::dimension2di setFramebufferScreenInternal(const glitch::core::recti &); // 0x394c5a
    int getTextureBindingCount() const; // 0x395010
    int getDrawCall2DCount() const; // 0x39501e
    int getDrawCallCount() const; // 0x39502c
    unsigned int getPrimitiveCountDrawn(unsigned int) const; // 0x39503a
    int getFPS() const; // 0x39506e
    const boost::intrusive_ptr<glitch::video::CLight> &getDynamicLight(unsigned short) const; // 0x39562c, inline below
    void addDynamicLight(const boost::intrusive_ptr<glitch::video::CLight> &); // 0x3956e6
    void fixUpProjectionMatrixOrientation(glitch::core::matrix4 &) const; // 0x39572c
    static bool clip(glitch::core::recti &, glitch::core::rectf &, const glitch::core::recti &, glitch::video::SColor *); // 0x395838
    boost::intrusive_ptr<glitch::video::ITexture> createTexture(const char *, const glitch::video::STextureDesc &); // 0x395b34
    void deleteAllDynamicLights(); // 0x395fae
    void init(unsigned short, unsigned short, unsigned char); // 0x396004
    void setOrientation(glitch::video::E_ORIENTATION); // 0x396450
    bool appendBatch(const boost::intrusive_ptr<const glitch::video::CVertexStreams> &, const glitch::video::CPrimitiveStream &, glitch::video::CDriverBinding **); // 0x396656
    void setMaterial(const boost::intrusive_ptr<glitch::video::CMaterial> &, unsigned char, const boost::intrusive_ptr<glitch::video::CVertexAttributeMap> *); // 0x396a58
    void drawFullScreenQuad(const glitch::video::SColor *); // 0x3972f6
    void clearImplementationDependentData(); // 0x397784
    void initImplementationDependentData(); // 0x397e9e
    HEADER_INLINE void setMaterialInternal(glitch::video::CMaterial *, unsigned char, const boost::intrusive_ptr<glitch::video::CVertexAttributeMap> *); // 0x398b64
    HEADER_INLINE bool drawPendingBatch(); // 0x398e50
    HEADER_INLINE void resetBatchMaterial(const boost::intrusive_ptr<glitch::video::CMaterial> &, unsigned char); // 0x399016
    template<typename M0> typename boost::enable_if<glitch::video::IVideoDriver::SIdValidScreenPosCoordType<M0>, void>::type screen2DevicePos(M0 &, M0 &) const; // 0x394d48
    template<typename M0> typename boost::enable_if<glitch::video::IVideoDriver::SIdValidScreenPosCoordType<M0>, void>::type device2ScreenPos(M0 &, M0 &) const; // 0x394de4
    template<typename M0> typename boost::enable_if<glitch::video::IVideoDriver::SIdValidScreenPosCoordType<M0>, void>::type screen2Device(glitch::core::rect<M0> &) const; // 0x395ed6
    template<typename M0> typename boost::enable_if<glitch::video::IVideoDriver::SIdValidScreenPosCoordType<M0>, void>::type device2Screen(glitch::core::rect<M0> &) const; // 0x396378

    static unsigned char DefaultAttribMap[32]; // 0x598c38
    static const char *DynamicLightParameterNamePrefix; // 0x5506a0

    glitch::core::stringc m_unk_8; // +0x8
    glitch::core::stringc m_unk_C; // +0xC
    unsigned short m_unk_10; // +0x10
    unsigned short m_unk_12; // +0x12
    unsigned short m_unk_14; // +0x14
    unsigned short m_unk_16; // +0x16
    boost::intrusive_ptr<glitch::video::CLight> m_unk_18; // +0x18
    glitch::core::dimension2di m_maxTextureSize; // +0x1C
    unsigned int m_unk_24; // +0x24
    glitch::video::CFPSCounter m_cfpsCounter; // +0x28
    unsigned int m_unk_50; // +0x50
    unsigned int m_unk_54; // +0x54
    unsigned int m_unk_58; // +0x58
    unsigned int m_unk_5C; // +0x5C
    unsigned int m_unk_60; // +0x60
    int m_unk_64; // +0x64
    int m_unk_68; // +0x68
    int m_unk_6C; // +0x6C
    int m_unk_70; // +0x70
    int m_unk_74; // +0x74
    int m_unk_78; // +0x78
    boost::intrusive_ptr<glitch::video::CVertexStreams> m_unk_7C; // +0x7C
    boost::intrusive_ptr<glitch::video::CVertexStreams> m_unk_80; // +0x80
    boost::intrusive_ptr<glitch::video::CVertexStreams> m_unk_84; // +0x84
    boost::intrusive_ptr<glitch::video::IBuffer> m_unk_88; // +0x88
    boost::intrusive_ptr<glitch::video::IBuffer> m_unk_8C; // +0x8C
    boost::intrusive_ptr<glitch::video::IBuffer> m_unk_90; // +0x90
    std::vector<boost::intrusive_ptr<glitch::video::IBuffer>, glitch::core::SAllocator<boost::intrusive_ptr<glitch::video::IBuffer> > > m_unk_94; // +0x94
    FORCE_INLINE bool queryFeature(unsigned int feature) const { return (m_unk_74 & feature) != 0; }
    FORCE_INLINE bool getOption(unsigned int option) const { return (m_unk_60 & option) != 0; }
    FORCE_INLINE const glitch::core::dimension2di &getScreenSize() const { return m_unk_A0.back()->m_unk_C; }

    std::vector<boost::intrusive_ptr<glitch::video::IRenderTarget>, glitch::core::SAllocator<boost::intrusive_ptr<glitch::video::IRenderTarget> > > m_unk_A0; // +0xA0
    glitch::IDevice *m_device; // +0xAC
    boost::scoped_ptr<glitch::video::IShaderManager> m_shaderManager; // +0xB0
    glitch::video::CMaterialRendererManager *m_unk_B4; // +0xB4
    glitch::video::CTextureManager *m_textureManager; // +0xB8
    glitch::video::CGlobalMaterialParameterManager *m_globalMaterialParameterManager; // +0xBC
    const boost::intrusive_ptr<glitch::video::CVertexAttributeMap> *m_unk_C0; // +0xC0
    glitch::video::CMaterial *m_unk_C4; // +0xC4
    glitch::video::CMaterial *m_unk_C8; // +0xC8
    const glitch::video::CGLSLShader *m_cglslShader; // +0xCC
    unsigned char m_unk_D0; // +0xD0
    unsigned char m_unk_D1; // +0xD1
    unsigned short m_unk_D2[4]; // +0xD2, the ids of the parameters FogColor0 to FogColor3
    glitch::video::CMaterialRendererManager *m_unk_DC; // +0xDC
    int m_unk_E0; // +0xE0
    int m_unk_E4; // +0xE4
    std::vector<boost::intrusive_ptr<glitch::scene::CAppendMeshBuffer>, glitch::core::SAllocator<boost::intrusive_ptr<glitch::scene::CAppendMeshBuffer> > > m_unk_E8; // +0xE8
    int m_unk_F4; // +0xF4
    glitch::scene::CAppendMeshBuffer *m_appendMeshBuffer; // +0xF8
    boost::intrusive_ptr<glitch::video::CMaterial> m_unk_FC; // +0xFC
    boost::intrusive_ptr<glitch::video::IBatchBaker> m_referenceCounted; // +0x100
    glitch::video::CMaterial *m_unk_104; // +0x104
    glitch::video::CMaterial *m_unk_108; // +0x108
    unsigned char m_unk_10C; // +0x10C
    unsigned char m_unk_10D; // +0x10D
    unsigned short m_unk_10E; // +0x10E
    int m_unk_110; // +0x110
    glitch::video::E_ORIENTATION m_unk_114; // +0x114
    boost::intrusive_ptr<glitch::video::CVertexStreams> m_unk_118; // +0x118
    boost::intrusive_ptr<glitch::video::CVertexAttributeMap> m_vertexAttributeMap[4]; // +0x11C
    std::vector<glitch::video::IRenderBuffer *, glitch::core::SAllocator<glitch::video::IRenderBuffer *> > m_unk_12C; // +0x12C
};
template<> struct IVideoDriver::SIdValidScreenPosCoordType<int> { enum { value = true }; };

// In the original not every file with the driver sees this: a file that does not defines NO_DYNAMIC_LIGHT_BODY (its static object would take a ___tcf_N)
#if !defined(__clang__) && !defined(NO_DYNAMIC_LIGHT_BODY)
inline const boost::intrusive_ptr<CLight> &IVideoDriver::getDynamicLight(unsigned short index) const
{
    static const boost::intrusive_ptr<CLight> nullLight;
    if (m_unk_12 <= index)
        return nullLight;

    const char *values = m_globalMaterialParameterManager->getParameterBlock();
    return reinterpret_cast<const boost::intrusive_ptr<CLight> *>(values + m_globalMaterialParameterManager->getParameterDef(m_unk_10)->m_index)[index];
}
#endif
}}
SIZE_IS(glitch::video::IVideoDriver, 0x138); // estimated
AT(glitch::video::IVideoDriver, m_unk_8, 0x8);
AT(glitch::video::IVideoDriver, m_shaderManager, 0xB0);
AT(glitch::video::IVideoDriver, m_unk_12C, 0x12C);
SIZE_IS(glitch::video::IVideoDriver::IFramebuffer, 0x3C); // estimated

// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#define NO_DYNAMIC_LIGHT_BODY
#include "glitch/ps/PSConstants.h"
#include "glitch/video/CNullDriver.h"
#include "game/Vertex.h"
#include "glitch/IDevice.h"
#include "glitch/video/CImage.h"
#include "glitch/video/CLight.h"
#include "glitch/video/CNullShaderManager.h"
#include "glitch/video/CVertexStreams.h"
#include "glitch/video/IRenderBuffer.h"
#include "glitch/video/IRenderTarget.h"
#include "glitch/video/ITexture.h"
#include "glitch/video/IVideoDriver.h"
#include "functions.h"
#include "globals.h"

namespace glitch { namespace video {

namespace {
boost::intrusive_ptr<CLight> NullLightPtr;
}

bool CNullDriver::checkDriverReset()
{
    return 0;
}

CNullDriver::CTexture::~CTexture()
{
}

CNullDriver::CBuffer::~CBuffer()
{
}

boost::intrusive_ptr<ITexture> CNullDriver::createTextureImpl(const char *name, const STextureDesc &description)
{
    return new CTexture(name, this, description);
}

CNullDriver *createNullDriver(IDevice *device)
{
    return new CNullDriver(device);
}

CNullDriver::CNullDriver(IDevice *device) : IVideoDriver(device, new CNullShaderManager(), 0, 0, 0, boost::intrusive_ptr<CLight>())
{
    m_unk_8 = "NullDriver";
    m_unk_C = "Not available on this driver.";
    initDriver();
    init(1, 1, 0);
}

CNullDriver::CNullDriver(IVideoDriver *driver)
    : IVideoDriver(driver->m_device, new CNullShaderManager(), driver->m_unk_B4, driver->m_textureManager, driver->m_globalMaterialParameterManager, driver->m_unk_18)
{
    initDriver();
}

boost::intrusive_ptr<IBuffer> CNullDriver::createBuffer(E_BUFFER_TYPE type, E_BUFFER_USAGE usage, unsigned int size, void *data, bool isOwned)
{
    return new CBuffer(type, usage, size, data, isOwned);
}

boost::intrusive_ptr<IRenderTarget> CNullDriver::createMultipleRenderTarget()
{
    return 0;
}

SColor CNullDriver::getBlendColor() const
{
    return SColor(0, 0, 0, 0);
}

CNullDriver::~CNullDriver()
{
}

void CNullDriver::initDriver()
{
    int *p = reinterpret_cast<int *>(&m_unk_64);
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    const core::dimension2di &screenSize = m_device->m_creationParameters.m_unk_4;
    boost::intrusive_ptr<IRenderTarget> framebuffer(new CFramebuffer(this, screenSize));
    IVideoDriver::pushRenderTarget(framebuffer);
}

bool CNullDriver::endScene()
{
    unsigned int number = m_unk_5C;
    unsigned int number2 = m_unk_58;
    unsigned int number3 = m_unk_54;
    unsigned int number4 = m_unk_50;
    m_cfpsCounter.registerFrame(glitch::os::Timer::getRealTime(), number4, number3, number2, number);
    return 1;
}

void CNullDriver::setTransform(E_TRANSFORMATION_STATE state, const core::matrix4 &matrix)
{
    m_transformations[state] = matrix;
}

boost::intrusive_ptr<IBuffer> CNullDriver::CBuffer::cloneImpl() const
{
    unsigned int size;
    E_BUFFER_USAGE usage;
    E_BUFFER_TYPE type;
    type = static_cast<E_BUFFER_TYPE>(m_unk_10);
    usage = static_cast<E_BUFFER_USAGE>(m_unk_11);
    size = m_unk_C;
    Vertex *data = const_cast<Vertex *>(m_vertex);
    const bool isOwned = m_unk_12 & 1;
    return new CBuffer(type, usage, size, data, isOwned);
}

boost::intrusive_ptr<CImage> CNullDriver::createScreenShot()
{
    return 0;
}

boost::intrusive_ptr<IRenderTarget> CNullDriver::createRenderTarget(const boost::intrusive_ptr<ITexture> &texture, unsigned int index)
{
    return 0;
}

boost::intrusive_ptr<IRenderBuffer> CNullDriver::createRenderBuffer(const core::dimension2di &size, E_PIXEL_FORMAT format)
{
    return 0;
}

void CNullDriver::commitCurrentMaterial(bool enabled)
{
}

bool CNullDriver::drawImpl(const boost::intrusive_ptr<const CVertexStreams> &intrusive_ptr2, const CPrimitiveStream &primitiveStream, CDriverBinding **driverBinding)
{
    return 0;
}

void CNullDriver::restoreShadowState()
{
}

void CNullDriver::endCompile()
{
}

void CNullDriver::beginCompile(IVideoDriver::ICompileData *compileData)
{
}

void CNullDriver::onMaterialDestroyed(CMaterial *material)
{
}

E_DRIVER_TYPE CNullDriver::getDriverType() const
{
    return static_cast<E_DRIVER_TYPE>(0);
}

int CNullDriver::getColorFormat() const
{
    return 5;
}

void CNullDriver::draw2DRectangle(const core::recti &recti2, const core::recti &recti3, const SColor *color, const core::recti *recti4)
{
}

void CNullDriver::draw2DLine(const core::position2d<int> &position2d2, const core::position2d<int> &position2d3, SColor color)
{
}

int CNullDriver::getMaxUserClipPlanes() const
{
    return 0;
}

void CNullDriver::setViewportImpl(const core::recti &value)
{
}

bool CNullDriver::setRenderTarget(const boost::intrusive_ptr<ITexture> &intrusive_ptr2, int value)
{
    return 0;
}

void CNullDriver::commitMaterialRenderer(CMaterialRenderer *materialRenderer)
{
}

void CNullDriver::commitCurrentMaterial()
{
}

core::matrix4 *CNullDriver::getTransform(E_TRANSFORMATION_STATE state) const
{
    return const_cast<core::matrix4 *>(&m_transformations[state]);
}

void CNullDriver::setRenderState(const detail::driver::SRenderState &value)
{
}

void CNullDriver::getRenderState(detail::driver::SRenderState &renderState) const
{
}

void CNullDriver::setClearStencil(unsigned char value)
{
}

void CNullDriver::setStencilMask(unsigned char value)
{
}

void CNullDriver::setStencilOpZPass(E_STENCIL_OP value)
{
}

void CNullDriver::setStencilOpZFail(E_STENCIL_OP value)
{
}

void CNullDriver::setStencilOpFail(E_STENCIL_OP value)
{
}

void CNullDriver::setStencilFuncMask(unsigned char value)
{
}

void CNullDriver::setStencilFuncRef(unsigned char value)
{
}

void CNullDriver::setStencilFunc(E_COMPARE_FUNC value)
{
}

void CNullDriver::setStencilTestEnable(bool value)
{
}

void CNullDriver::setScissor(const core::recti &value)
{
}

void CNullDriver::setScissorEnable(bool value)
{
}

void CNullDriver::setSampleCoverageValue(float value)
{
}

void CNullDriver::setSampleCoverageInvert(bool value)
{
}

void CNullDriver::setSampleCoverageEnable(bool value)
{
}

void CNullDriver::setSampleAlphaToCoverageEnable(bool value)
{
}

void CNullDriver::setPolygonOffset(float value, float value2)
{
}

void CNullDriver::setPolygonOffsetPointEnable(bool value)
{
}

void CNullDriver::setPolygonOffsetLineEnable(bool value)
{
}

void CNullDriver::setPolygonOffsetFillEnable(bool value)
{
}

void CNullDriver::setPolygonModeBack(E_POLYGON_MODE value)
{
}

void CNullDriver::setPolygonModeFront(E_POLYGON_MODE value)
{
}

void CNullDriver::setPointSize(float value)
{
}

void CNullDriver::setLineWidth(float value)
{
}

void CNullDriver::setDitherEnable(bool value)
{
}

void CNullDriver::setDepthRange(float value, float value2)
{
}

void CNullDriver::setClearDepth(float value)
{
}

void CNullDriver::setDepthMask(bool value)
{
}

void CNullDriver::setDepthFunc(E_COMPARE_FUNC value)
{
}

void CNullDriver::setDepthTestEnable(bool value)
{
}

void CNullDriver::setFrontFace(E_FACE_WINDING value)
{
}

void CNullDriver::setCullFace(E_FACE_SIDE value)
{
}

void CNullDriver::setCullFaceEnable(bool value)
{
}

void CNullDriver::setClearColor(SColor value)
{
}

void CNullDriver::setColorMask(bool enabled, bool enabled2, bool enabled3, bool enabled4)
{
}

void CNullDriver::setBlendFunc(E_BLEND_FACTOR e_BLEND_FACTOR, E_BLEND_FACTOR e_BLEND_FACTOR2)
{
}

void CNullDriver::setBlendEquation(E_BLEND_EQUATION value)
{
}

void CNullDriver::setBlendColor(SColor value)
{
}

void CNullDriver::setBlendEnable(bool value)
{
}

unsigned char CNullDriver::getClearStencil() const
{
    return 0;
}

unsigned char CNullDriver::getStencilMask(bool *enabled) const
{
    return 0xff;
}

E_STENCIL_OP CNullDriver::getStencilOpZPass() const
{
    return static_cast<E_STENCIL_OP>(0);
}

E_STENCIL_OP CNullDriver::getStencilOpZFail() const
{
    return static_cast<E_STENCIL_OP>(0);
}

E_STENCIL_OP CNullDriver::getStencilOpFail() const
{
    return static_cast<E_STENCIL_OP>(0);
}

unsigned char CNullDriver::getStencilFuncMask(bool *enabled) const
{
    return 0xff;
}

unsigned char CNullDriver::getStencilFuncRef(bool *enabled) const
{
    return 0;
}

E_COMPARE_FUNC CNullDriver::getStencilFunc() const
{
    return static_cast<E_COMPARE_FUNC>(7);
}

bool CNullDriver::getStencilTestEnable() const
{
    return 0;
}

int *CNullDriver::getScissor() const
{
    return &reinterpret_cast<int *>((&*m_unk_A0.end())[-1].get())[7];
}

bool CNullDriver::getScissorEnable() const
{
    return 0;
}

float CNullDriver::getSampleCoverageValue() const
{
    return 0.0f;
}

bool CNullDriver::getSampleCoverageInvert() const
{
    return 0;
}

bool CNullDriver::getSampleCoverageEnable() const
{
    return 0;
}

bool CNullDriver::getSampleAlphaToCoverageEnable() const
{
    return 0;
}

void CNullDriver::getPolygonOffset(float &value, float &value2) const
{
    value = 0.0f;
    value2 = 1.0f;
}

bool CNullDriver::getPolygonOffsetPointEnable() const
{
    return 0;
}

bool CNullDriver::getPolygonOffsetLineEnable() const
{
    return 0;
}

bool CNullDriver::getPolygonOffsetFillEnable() const
{
    return 0;
}

E_POLYGON_MODE CNullDriver::getPolygonModeBack() const
{
    return static_cast<E_POLYGON_MODE>(0);
}

E_POLYGON_MODE CNullDriver::getPolygonModeFront() const
{
    return static_cast<E_POLYGON_MODE>(0);
}

float CNullDriver::getPointSize() const
{
    return 1.0f;
}

float CNullDriver::getLineWidth() const
{
    return 1.0f;
}

bool CNullDriver::getDitherEnable() const
{
    return 0;
}

void CNullDriver::getDepthRange(float &value, float &value2) const
{
    value = 0.0f;
    value2 = 1.0f;
}

float CNullDriver::getClearDepth() const
{
    return 0.0f;
}

bool CNullDriver::getDepthMask() const
{
    return 1;
}

E_COMPARE_FUNC CNullDriver::getDepthFunc() const
{
    return static_cast<E_COMPARE_FUNC>(1);
}

bool CNullDriver::getDepthTestEnable() const
{
    return 0;
}

E_FACE_WINDING CNullDriver::getFrontFace() const
{
    return static_cast<E_FACE_WINDING>(0);
}

E_FACE_SIDE CNullDriver::getCullFace() const
{
    return static_cast<E_FACE_SIDE>(0);
}

bool CNullDriver::getCullFaceEnable() const
{
    return 0;
}

SColor CNullDriver::getClearColor() const
{
    return SColor(0, 0, 0, 0);
}

void CNullDriver::getColorMask(bool &enabled, bool &enabled2, bool &enabled3, bool &enabled4) const
{
    enabled4 = 1;
    enabled3 = 1;
    enabled2 = 1;
    enabled = 1;
}

void CNullDriver::getBlendFunc(E_BLEND_FACTOR &e_BLEND_FACTOR, E_BLEND_FACTOR &e_BLEND_FACTOR2) const
{
    *reinterpret_cast<unsigned int *>(&e_BLEND_FACTOR) = 1;
    *reinterpret_cast<unsigned int *>(&e_BLEND_FACTOR2) = 0;
}

E_BLEND_EQUATION CNullDriver::getBlendEquation() const
{
    return static_cast<E_BLEND_EQUATION>(0);
}

bool CNullDriver::getBlendEnable() const
{
    return 0;
}

bool CNullDriver::endScene2D()
{
    return 1;
}

bool CNullDriver::beginScene2D()
{
    return 1;
}

void CNullDriver::clearBuffers(int value)
{
}

int CNullDriver::swapBuffers(int value)
{
    return 1;
}

bool CNullDriver::captureFramebufferImpl(const boost::intrusive_ptr<ITexture> &intrusive_ptr2, const core::position2d<int> &position2d2, const core::recti &recti2, unsigned char value, E_TEXTURE_CUBE_MAP_FACE e_TEXTURE_CUBE_MAP_FACE, bool enabled)
{
    return 0;
}

bool CNullDriver::beginScene()
{
    return 1;
}

void CNullDriver::CFramebuffer::unbind()
{
}

void CNullDriver::CFramebuffer::bind()
{
}

void CNullDriver::CTexture::generateMipmapsImpl()
{
}

int CNullDriver::CTexture::getMappedPtr() const
{
    return 0;
}

void CNullDriver::CTexture::unmapImpl() const
{
}

void *CNullDriver::CTexture::mapImpl(unsigned char value, E_TEXTURE_CUBE_MAP_FACE e_TEXTURE_CUBE_MAP_FACE, unsigned char value2)
{
    return 0;
}

void CNullDriver::CTexture::unbindImpl()
{
}

bool CNullDriver::CTexture::bindImpl(bool enabled)
{
    m_unk_2C = m_unk_2C & 0xfffc;
    return 0;
}

int CNullDriver::CBuffer::getMappedPtr() const
{
    return 0;
}

void CNullDriver::CBuffer::unmapImpl() const
{
}

const Vertex *CNullDriver::CBuffer::mapImpl(unsigned int value) const
{
    return 0;
}

void CNullDriver::CBuffer::unbindImpl()
{
}

void CNullDriver::CBuffer::bindImpl(bool enabled)
{
}

}}

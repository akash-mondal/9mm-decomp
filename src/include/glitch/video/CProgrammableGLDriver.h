#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/video/CCommonGLDriver.h"

namespace glitch { namespace video {
// size about 0xD30 (never allocated alone), from glitch::video::CProgrammableGLDriver<glitch::video::CGLSLShaderHandler>
template<typename T0> struct CProgrammableGLDriver : glitch::video::CCommonGLDriver<glitch::video::CProgrammableGLDriver<T0>, glitch::video::detail::CProgrammableGLFunctionPointerSet> , T0 {
    typedef glitch::video::detail::driver::SRenderState SRenderState;
    virtual ~CProgrammableGLDriver(); // slot +0x00
    virtual glitch::video::E_DRIVER_TYPE getDriverType() const; // slot +0x3C 0x37fd54
    virtual void setTransform(glitch::video::E_TRANSFORMATION_STATE, const glitch::core::matrix4 &); // slot +0x4C 0x380302
    virtual void restoreShadowState(); // slot +0x54 0x380208
    virtual int getMaxUserClipPlanes() const; // slot +0x1CC 0x37fd4a
    virtual void onMaterialDestroyed(glitch::video::CMaterial *); // slot +0x1F0 0x37ffea
    virtual void onShaderDestroyed(glitch::video::IShader *); // slot +0x1F4 0x37ffd0
    virtual bool swapBuffersImpl(int); // slot +0x1F8 0x37fd5e

    CProgrammableGLDriver(glitch::IDevice *); // 0x380404
    void commitLightParameter(const glitch::video::CGLSLShader *, const glitch::video::CLight *, const glitch::video::SShaderParameterDef &); // 0x37fda4
    bool driverInit(const glitch::core::dimension2di &); // 0x37fedc
    void setupArrays(const glitch::video::CGLSLShader *, const glitch::video::CVertexStreams *, const unsigned char *); // 0x37fff4
    void commitCurrentMaterialDirectParameters(unsigned char); // 0x3801a8
    void commitCurrentMaterialAutomaticParameters(const glitch::video::CGLSLShader *, const glitch::video::CVertexStreams *, const unsigned char *); // 0x38054a
    bool commitCurrentMaterialIndirectParameters(unsigned char, const glitch::video::CVertexStreams *, const unsigned char *); // 0x3812c8
    template<typename M0> void commitCurrentMaterialParametersAux(const glitch::video::CGLSLShader *, const M0 *, const glitch::video::SShaderParameterBinding *, const glitch::video::SShaderParameterBinding *); // 0x385906

    // the shader handler is the second base class // +0x790
    int m_unk_794; // +0x794
    glitch::core::matrix4 m_unk_798[3]; // +0x798, by E_TRANSFORMATION_STATE
    glitch::core::matrix4 m_unk_864[18]; // +0x864, products, inverse and transposed matrices of the three
    unsigned int m_unk_D2C; // +0xD2C, mask of the ones in m_unk_864 that are out of date
};
}}

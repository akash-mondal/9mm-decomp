#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/video/CCommonGLDriver.h"

namespace glitch { namespace video {
// size about 0xD30 (never allocated alone), from glitch::video::CProgrammableGLDriver<glitch::video::CGLSLShaderHandler>
template<typename T0> struct CProgrammableGLDriver : glitch::video::CCommonGLDriver<glitch::video::CProgrammableGLDriver<T0>, glitch::video::detail::CProgrammableGLFunctionPointerSet> {
    struct SRenderState;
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

    T0 m_cglslShaderHandler; // +0x790
    int m_unk_794; // +0x794
    glitch::core::matrix4 m_unk_798; // +0x798
    glitch::core::matrix4 m_unk_7DC; // +0x7DC
    glitch::core::matrix4 m_unk_820; // +0x820
    char pad_864[64]; // +0x864
    bool m_unk_8A4; // +0x8A4
    char pad_8A5[67]; // +0x8A5
    bool m_unk_8E8; // +0x8E8
    glitch::core::matrix4 m_unk_8EC; // +0x8EC
    glitch::core::matrix4 m_unk_930; // +0x930
    glitch::core::matrix4 m_unk_974; // +0x974
    glitch::core::matrix4 m_unk_9B8; // +0x9B8
    glitch::core::matrix4 m_unk_9FC; // +0x9FC
    glitch::core::matrix4 m_unk_A40; // +0xA40
    glitch::core::matrix4 m_unk_A84; // +0xA84
    glitch::core::matrix4 m_unk_AC8; // +0xAC8
    glitch::core::matrix4 m_unk_B0C; // +0xB0C
    glitch::core::matrix4 m_unk_B50; // +0xB50
    glitch::core::matrix4 m_unk_B94; // +0xB94
    glitch::core::matrix4 m_unk_BD8; // +0xBD8
    glitch::core::matrix4 m_unk_C1C; // +0xC1C
    glitch::core::matrix4 m_unk_C60; // +0xC60
    glitch::core::matrix4 m_unk_CA4; // +0xCA4
    glitch::core::matrix4 m_unk_CE8; // +0xCE8
    char pad_D2C[4]; // +0xD2C
};
}}

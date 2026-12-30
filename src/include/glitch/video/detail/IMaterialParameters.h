#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace video { namespace detail {
// size about 0xC (never allocated alone), from glitch::video::detail::IMaterialParameters<glitch::video::CMaterial, glitch::ISharedMemoryBlockHeader<glitch::video::CMaterial> >
template<typename T0, typename T1> struct IMaterialParameters {
    bool getParameter(unsigned short, glitch::core::matrix4 *, int) const; // 0x36f3cc
    bool getParameter(unsigned short, unsigned int, glitch::core::matrix4 &) const; // 0x36f44c
    void initParametersToIdentity(); // 0x36fbf0
    void dropParameter(unsigned short); // 0x36fdba
    void dropParameters(); // 0x36fe90
    void grabParameters(); // 0x3704e8
    bool setParameter(unsigned short, const glitch::core::matrix4 *, int); // 0x370994
    bool setParameter(unsigned short, unsigned int, const glitch::core::matrix4 &); // 0x370a20
    boost::enable_if<glitch::video::detail::SIsValidSetMaterialParamaterOverload<float>, bool>::type setParameterCvt(unsigned short, glitch::video::E_SHADER_PARAMETER_VALUE_TYPE, const void *, int); // 0x370b98
    boost::enable_if<glitch::video::detail::SIsValidSetMaterialParamaterOverload<glitch::video::SColor>, bool>::type setParameterCvt(unsigned short, unsigned int, glitch::video::E_SHADER_PARAMETER_VALUE_TYPE, const void *); // 0x37225e
    boost::enable_if<glitch::video::detail::SIsValidSetMaterialParamaterOverload<boost::intrusive_ptr<glitch::video::ITexture> >, bool>::type setParameter(unsigned short, glitch::video::E_SHADER_PARAMETER_VALUE_TYPE, const void *, int); // 0x370e02
    bool setParameter(unsigned short, unsigned int, glitch::video::E_SHADER_PARAMETER_VALUE_TYPE, const void *); // 0x37195a
    boost::enable_if<glitch::video::detail::SIsValidSetMaterialParamaterOverload<glitch::core::vector2di>, bool>::type getParameterCvt(unsigned short, glitch::video::E_SHADER_PARAMETER_VALUE_TYPE, void *, int) const; // 0x371fb2
    bool getParameterCvt(unsigned short, unsigned int, glitch::video::E_SHADER_PARAMETER_VALUE_TYPE, void *) const; // 0x37107c
    boost::enable_if<glitch::video::detail::SIsValidSetMaterialParamaterOverload<float>, bool>::type getParameter(unsigned short, glitch::video::E_SHADER_PARAMETER_VALUE_TYPE, void *, int) const; // 0x371c78
    bool getParameter(unsigned short, unsigned int, glitch::video::E_SHADER_PARAMETER_VALUE_TYPE, void *) const; // 0x3714e4
    void deserializeAttributes(glitch::io::IAttributes *); // 0x372456
    void serializeAttributes(glitch::io::IAttributes *) const; // 0x3728be
    template<typename M0> typename boost::enable_if<glitch::video::detail::SIsValidSetMaterialParamaterOverload<M0>, bool>::type setParameter(unsigned short, unsigned int, const M0 &); // 0x36c314
    template<typename M0> typename boost::enable_if<glitch::video::detail::SIsValidSetMaterialParamaterOverload<M0>, bool>::type setParameterCvt(unsigned short, unsigned int, const M0 &); // 0x36c7a2
    template<typename M0> typename boost::enable_if<glitch::video::detail::SIsValidSetMaterialParamaterOverload<M0>, bool>::type getParameter(unsigned short, unsigned int, M0 &) const; // 0x36cbb0
    template<typename M0> typename boost::enable_if<glitch::video::detail::SIsValidSetMaterialParamaterOverload<M0>, bool>::type getParameterCvt(unsigned short, unsigned int, M0 &) const; // 0x36cf16
    template<typename M0> typename boost::enable_if<glitch::video::detail::SIsValidSetMaterialParamaterOverload<M0>, bool>::type getParameterCvt(unsigned short, M0 *, int) const; // 0x36d362
    template<typename M0> typename boost::enable_if<glitch::video::detail::SIsValidSetMaterialParamaterOverload<M0>, bool>::type getParameter(unsigned short, M0 *, int) const; // 0x36ddb4
    template<typename M0> typename boost::enable_if<glitch::video::detail::SIsValidSetMaterialParamaterOverload<M0>, bool>::type setParameterCvt(unsigned short, const M0 *, int); // 0x36e392
    template<typename M0> typename boost::enable_if<glitch::video::detail::SIsValidSetMaterialParamaterOverload<M0>, bool>::type setParameter(unsigned short, const M0 *, int); // 0x36ee0c
    template<typename M0> typename boost::enable_if<glitch::video::detail::SIsValidColorSourceCvt<M0>, void>::type setParameterAt(M0 *, const glitch::video::SColor &); // 0x373230

    T0 *self() { return reinterpret_cast<T0 *>(this); } // T0 is derived from this class in the original
    const T0 *self() const { return reinterpret_cast<const T0 *>(this); }

    int m_unk_0; // +0x0
    glitch::video::CMaterialRenderer *m_materialRenderer; // +0x4
    char pad_8[1]; // +0x8
    unsigned char m_unk_9; // +0x9
    unsigned char m_unk_A; // +0xA
    char pad_B[1]; // +0xB
};
}}}

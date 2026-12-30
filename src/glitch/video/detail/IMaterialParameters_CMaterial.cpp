// glitch/video/detail/IMaterialParameters_CMaterial.cpp
#include "glitch/ISharedMemoryBlockHeader.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/detail/IMaterialParametersImpl.h"

namespace glitch { namespace video { namespace detail {

typedef IMaterialParameters<CMaterial, ISharedMemoryBlockHeader<CMaterial> > Parameters;

#define VALID(T) boost::enable_if<SIsValidSetMaterialParamaterOverload<T >, bool>::type
#define INSTANTIATE_PARAMETER_ACCESS(T) \
    template VALID(T) Parameters::getParameter<T >(unsigned short, unsigned int, T &) const; \
    template VALID(T) Parameters::setParameter<T >(unsigned short, unsigned int, const T &); \
    template VALID(T) Parameters::getParameter<T >(unsigned short, T *, int) const; \
    template VALID(T) Parameters::setParameter<T >(unsigned short, const T *, int);
#define INSTANTIATE_PARAMETER_CONVERSION(T) \
    template VALID(T) Parameters::getParameterCvt<T >(unsigned short, unsigned int, T &) const; \
    template VALID(T) Parameters::setParameterCvt<T >(unsigned short, unsigned int, const T &); \
    template VALID(T) Parameters::getParameterCvt<T >(unsigned short, T *, int) const; \
    template VALID(T) Parameters::setParameterCvt<T >(unsigned short, const T *, int);

INSTANTIATE_PARAMETER_ACCESS(int)
INSTANTIATE_PARAMETER_ACCESS(core::vector2d<int>)
INSTANTIATE_PARAMETER_ACCESS(core::vector3d<int>)
INSTANTIATE_PARAMETER_ACCESS(core::vector4d<int>)
INSTANTIATE_PARAMETER_ACCESS(float)
INSTANTIATE_PARAMETER_ACCESS(core::vector2d<float>)
INSTANTIATE_PARAMETER_ACCESS(core::vector3d<float>)
INSTANTIATE_PARAMETER_ACCESS(core::vector4d<float>)
INSTANTIATE_PARAMETER_ACCESS(SColor)
INSTANTIATE_PARAMETER_ACCESS(SColorf)
INSTANTIATE_PARAMETER_ACCESS(boost::intrusive_ptr<CLight>)
INSTANTIATE_PARAMETER_ACCESS(boost::intrusive_ptr<ITexture>)

INSTANTIATE_PARAMETER_CONVERSION(int)
INSTANTIATE_PARAMETER_CONVERSION(core::vector2d<int>)
INSTANTIATE_PARAMETER_CONVERSION(core::vector3d<int>)
INSTANTIATE_PARAMETER_CONVERSION(core::vector4d<int>)
INSTANTIATE_PARAMETER_CONVERSION(float)
INSTANTIATE_PARAMETER_CONVERSION(core::vector2d<float>)
INSTANTIATE_PARAMETER_CONVERSION(core::vector3d<float>)
INSTANTIATE_PARAMETER_CONVERSION(core::vector4d<float>)
INSTANTIATE_PARAMETER_CONVERSION(SColor)
INSTANTIATE_PARAMETER_CONVERSION(SColorf)
INSTANTIATE_PARAMETER_CONVERSION(boost::intrusive_ptr<CLight>)
INSTANTIATE_PARAMETER_CONVERSION(boost::intrusive_ptr<ITexture>)

template bool Parameters::getParameter(unsigned short, unsigned int, core::matrix4 &) const;
template bool Parameters::setParameter(unsigned short, unsigned int, const core::matrix4 &);
template bool Parameters::getParameter(unsigned short, core::matrix4 *, int) const;
template bool Parameters::setParameter(unsigned short, const core::matrix4 *, int);

template bool Parameters::getParameter(unsigned short, unsigned int, E_SHADER_PARAMETER_VALUE_TYPE, void *) const;
template bool Parameters::setParameter(unsigned short, unsigned int, E_SHADER_PARAMETER_VALUE_TYPE, const void *);
template bool Parameters::getParameter(unsigned short, E_SHADER_PARAMETER_VALUE_TYPE, void *, int) const;
template bool Parameters::setParameter(unsigned short, E_SHADER_PARAMETER_VALUE_TYPE, const void *, int);
template bool Parameters::getParameterCvt(unsigned short, unsigned int, E_SHADER_PARAMETER_VALUE_TYPE, void *) const;
template bool Parameters::setParameterCvt(unsigned short, unsigned int, E_SHADER_PARAMETER_VALUE_TYPE, const void *);
template bool Parameters::getParameterCvt(unsigned short, E_SHADER_PARAMETER_VALUE_TYPE, void *, int) const;
template bool Parameters::setParameterCvt(unsigned short, E_SHADER_PARAMETER_VALUE_TYPE, const void *, int);

template boost::enable_if<SIsValidColorSourceCvt<core::vector4d<float> >, void>::type Parameters::setParameterAt(core::vector4d<float> *, const SColor &);
template boost::enable_if<SIsValidColorSourceCvt<SColorf>, void>::type Parameters::setParameterAt(SColorf *, const SColor &);
template void Parameters::initParametersToIdentity();
template void Parameters::dropParameter(unsigned short);
template void Parameters::dropParameters();
template void Parameters::grabParameters();
template void grabParameter(boost::intrusive_ptr<CLight> *, unsigned int);
template void grabParameter(boost::intrusive_ptr<ITexture> *, unsigned int);

}}}

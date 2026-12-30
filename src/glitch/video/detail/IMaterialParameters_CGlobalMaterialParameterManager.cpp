// glitch/video/detail/IMaterialParameters_CGlobalMaterialParameterManager.cpp
#define SIDED_COLLECTION_BODIES // this file creates the collection of the global parameters
#include "glitch/video/CGlobalMaterialParameterManager.h"
#include "glitch/video/detail/IMaterialParametersImpl.h"
#include "glitch/video/detail/globalmaterialparametermanager.h"

namespace glitch { namespace video { namespace detail {

typedef IMaterialParameters<CGlobalMaterialParameterManager, globalmaterialparametermanager::SEmptyBase> Parameters;

#define VALID(T) boost::enable_if<SIsValidSetMaterialParamaterOverload<T >, bool>::type
#define INSTANTIATE_PARAMETER_ACCESS(T) \
    template VALID(T) Parameters::getParameter<T >(unsigned short, unsigned int, T &) const; \
    template VALID(T) Parameters::setParameter<T >(unsigned short, unsigned int, const T &); \
    template VALID(T) Parameters::getParameter<T >(unsigned short, T *, int) const; \
    template VALID(T) Parameters::setParameter<T >(unsigned short, const T *, int);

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

}}}

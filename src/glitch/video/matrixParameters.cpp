// Matrices of material parameters: a null pointer stands for the identity matrix.
#include "glitch/core/CMatrix4.h"
#include "glitch/core/SAlignedMalloc.h"
#include "glitch/video/detail/IMaterialParametersImpl.h"
#include "globals.h"

namespace glitch { namespace video { namespace detail {

void getMatrixParameter(const core::matrix4 *const *parameter, core::matrix4 &value)
{
    if (!*parameter)
        value = core::IdentityMatrix;
    else
        value = **parameter;
}

void setMatrixParameter(core::matrix4 **parameter, const core::matrix4 &value, core::SAllocator<core::matrix4>)
{
    if (!*parameter) {
        if (!value.definitelyIdentityMatrix)
            *parameter = ::new (memory::Matrix4Pool) core::matrix4(value, core::matrix4::EM4CONST_COPY);
    } else if (value.definitelyIdentityMatrix) {
        memory::Matrix4Pool.free(*parameter);
        *parameter = 0;
    } else
        **parameter = value;
}

}}}

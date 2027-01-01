#include "glitch/core/CMatrix4.h"
#include "glitch/core/vector2d.h"
#include "glitch/core/vector3d.h"
#include <cmath>

namespace glitch { namespace core {

template<> vector3d<float> lerp(const vector3d<float> &a, const vector3d<float> &b, float t)
{
    return a + (b - a) * t;
}

} }

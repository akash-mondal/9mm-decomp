// glitch/core/vector2d.h: the copy of normalize() for float
#include "glitch/core/vector2d.h"
#include <cmath>

namespace glitch { namespace core {

template <class T0>
vector2d<T0> &vector2d<T0>::normalize()
{
    T0 length = X * X + Y * Y;
    if (length == 0)
        return *this;
    length = static_cast<T0>(1.0f) / std::sqrt(length);
    X *= length;
    Y *= length;
    return *this;
}

template vector2d<float> &vector2d<float>::normalize();

}}

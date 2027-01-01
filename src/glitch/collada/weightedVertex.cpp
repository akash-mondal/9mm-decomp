#include "glitch/core/vector3d.h"
#include <cstring>

namespace glitch { namespace collada {

template<typename T>
void addWeightedVertex(T *out, unsigned int outStride, const T *in, unsigned int inStride, float weight, unsigned int count)
{
    if (weight == 0.0f)
        return;
    if (weight != 1.0f) {
        for (unsigned int i = 0; i != count; ++i) {
            *out += *in * weight;
            out = (T *)((char *)out + outStride);
            in = (const T *)((const char *)in + inStride);
        }
    } else {
        for (unsigned int i = 0; i != count; ++i) {
            *out += *in;
            out = (T *)((char *)out + outStride);
            in = (const T *)((const char *)in + inStride);
        }
    }
}

template<typename T>
void setWeightedVertex(T *out, unsigned int outStride, const T *in, unsigned int inStride, float weight, unsigned int count)
{
    if (weight == 0.0f)
        return;
    if (weight != 1.0f) {
        for (unsigned int i = 0; i != count; ++i) {
            *out = *in * weight;
            out = (T *)((char *)out + outStride);
            in = (const T *)((const char *)in + inStride);
        }
    } else if (inStride != sizeof(T) || outStride != sizeof(T)) {
        for (unsigned int i = 0; i != count; ++i) {
            *out = *in;
            out = (T *)((char *)out + outStride);
            in = (const T *)((const char *)in + inStride);
        }
    } else {
        memcpy(out, in, count * sizeof(T));
    }
}

template void addWeightedVertex<core::vector3d<float> >(core::vector3d<float> *, unsigned int, const core::vector3d<float> *, unsigned int, float, unsigned int);
template void setWeightedVertex<core::vector3d<float> >(core::vector3d<float> *, unsigned int, const core::vector3d<float> *, unsigned int, float, unsigned int);

} }

#pragma once
// Body of the template. Only the .cpp files that instantiate it include this header.
#include "functions.h"
#include "glitch/core/aabbox3d.h"

namespace glitch { namespace core {

template<typename T0>
inline const T0 *nextPosition(const T0 *position, unsigned int byteCount)
{
    return reinterpret_cast<const T0 *>(reinterpret_cast<const char *>(position) + byteCount);
}

// The box around count vertices with up to three components each; components that are missing count as 0.
template<typename T0>
void computeBoundingBox(const T0 *position, unsigned int componentCount, unsigned int stride, unsigned int count, aabbox3d<T0> &box)
{
    if (count != 0) {
        const unsigned int used = componentCount > 3 ? 3 : componentCount;
        for (unsigned int i = 0; i != used; ++i) {
            (&box.MinEdge.X)[i] = position[i];
            (&box.MaxEdge.X)[i] = position[i];
        }
        for (unsigned int i = used; i < 3; ++i) {
            (&box.MinEdge.X)[i] = 0;
            (&box.MaxEdge.X)[i] = 0;
        }

        position = nextPosition(position, stride);
        const T0 *const end = nextPosition(position, (count - 1) * stride);
        for (; position != end; position = nextPosition(position, stride)) {
            for (unsigned int i = 0; i != used; ++i) {
                if (position[i] < (&box.MinEdge.X)[i])
                    (&box.MinEdge.X)[i] = position[i];
                if ((&box.MaxEdge.X)[i] < position[i])
                    (&box.MaxEdge.X)[i] = position[i];
            }
        }
    } else {
        box.MinEdge = box.MaxEdge = vector3d<T0>(0, 0, 0);
    }
}

}}

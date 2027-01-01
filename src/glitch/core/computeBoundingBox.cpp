// glitch/core/computeBoundingBox.cpp
#include "glitch/core/computeBoundingBox.h"
#include "glitch/core/vector3d.h"

namespace glitch { namespace core {

enum { VALUE_BYTE, VALUE_UBYTE, VALUE_SHORT, VALUE_USHORT, VALUE_INT, VALUE_UINT, VALUE_FLOAT };

void computeBoundingBox(const void *positions, video::E_VERTEX_ATTRIBUTE_VALUE_TYPE type, unsigned int componentCount, unsigned int stride,
    unsigned int count, aabbox3df &box)
{
    switch (static_cast<int>(type)) {
    case VALUE_BYTE: {
        aabbox3d<signed char> valueBox;
        computeBoundingBox(static_cast<const signed char *>(positions), componentCount, stride, count, valueBox);
        const float minY = valueBox.MinEdge.Y;
        const float minZ = valueBox.MinEdge.Z;
        const float minX = valueBox.MinEdge.X;
        box.MinEdge = vector3df(minX, minY, minZ);
        const float maxY = valueBox.MaxEdge.Y;
        const float maxZ = valueBox.MaxEdge.Z;
        const float maxX = valueBox.MaxEdge.X;
        box.MaxEdge = vector3df(maxX, maxY, maxZ);
        break;
    }
    case VALUE_UBYTE: {
        aabbox3d<unsigned char> valueBox;
        computeBoundingBox(static_cast<const unsigned char *>(positions), componentCount, stride, count, valueBox);
        const float minY = valueBox.MinEdge.Y;
        const float minZ = valueBox.MinEdge.Z;
        const float minX = valueBox.MinEdge.X;
        box.MinEdge = vector3df(minX, minY, minZ);
        const float maxY = valueBox.MaxEdge.Y;
        const float maxZ = valueBox.MaxEdge.Z;
        const float maxX = valueBox.MaxEdge.X;
        box.MaxEdge = vector3df(maxX, maxY, maxZ);
        break;
    }
    case VALUE_SHORT: {
        aabbox3d<short> valueBox;
        computeBoundingBox(static_cast<const short *>(positions), componentCount, stride, count, valueBox);
        const float minY = valueBox.MinEdge.Y;
        const float minZ = valueBox.MinEdge.Z;
        const float minX = valueBox.MinEdge.X;
        box.MinEdge = vector3df(minX, minY, minZ);
        const float maxY = valueBox.MaxEdge.Y;
        const float maxZ = valueBox.MaxEdge.Z;
        const float maxX = valueBox.MaxEdge.X;
        box.MaxEdge = vector3df(maxX, maxY, maxZ);
        break;
    }
    case VALUE_USHORT: {
        aabbox3d<unsigned short> valueBox;
        computeBoundingBox(static_cast<const unsigned short *>(positions), componentCount, stride, count, valueBox);
        const float minY = valueBox.MinEdge.Y;
        const float minZ = valueBox.MinEdge.Z;
        const float minX = valueBox.MinEdge.X;
        box.MinEdge = vector3df(minX, minY, minZ);
        const float maxY = valueBox.MaxEdge.Y;
        const float maxZ = valueBox.MaxEdge.Z;
        const float maxX = valueBox.MaxEdge.X;
        box.MaxEdge = vector3df(maxX, maxY, maxZ);
        break;
    }
    case VALUE_INT: {
        aabbox3d<int> valueBox;
        computeBoundingBox(static_cast<const int *>(positions), componentCount, stride, count, valueBox);
        const float minY = valueBox.MinEdge.Y;
        const float minZ = valueBox.MinEdge.Z;
        const float minX = valueBox.MinEdge.X;
        box.MinEdge = vector3df(minX, minY, minZ);
        const float maxY = valueBox.MaxEdge.Y;
        const float maxZ = valueBox.MaxEdge.Z;
        const float maxX = valueBox.MaxEdge.X;
        box.MaxEdge = vector3df(maxX, maxY, maxZ);
        break;
    }
    case VALUE_UINT: {
        aabbox3d<unsigned int> valueBox;
        computeBoundingBox(static_cast<const unsigned int *>(positions), componentCount, stride, count, valueBox);
        const float minY = valueBox.MinEdge.Y;
        const float minZ = valueBox.MinEdge.Z;
        const float minX = valueBox.MinEdge.X;
        box.MinEdge = vector3df(minX, minY, minZ);
        const float maxY = valueBox.MaxEdge.Y;
        const float maxZ = valueBox.MaxEdge.Z;
        const float maxX = valueBox.MaxEdge.X;
        box.MaxEdge = vector3df(maxX, maxY, maxZ);
        break;
    }
    case VALUE_FLOAT:
        computeBoundingBox(static_cast<const float *>(positions), componentCount, stride, count, box);
        break;
    }
}

}}

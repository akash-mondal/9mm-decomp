#include "game/CTriLooseOctTreeNode.h"
#include "glitch/core/line3d.h"

unsigned char CTriLooseOctTreeNode::GetLineIntersFlags(const glitch::core::line3df &line) const
{
    const float start[] = {line.start.X, line.start.Y, line.start.Z};
    const float end[] = {line.end.X, line.end.Y, line.end.Z};
    const float lower[] = {m_unk_4, m_unk_8, m_unk_C};
    const float upper[] = {m_unk_10, m_unk_14, m_unk_18};
    const unsigned char lowerMasks[] = {0x55, 0x33, 0x0f};
    const unsigned char upperMasks[] = {0xaa, 0xcc, 0xf0};
    unsigned char intersections = 0;
    for (int axis = 0; axis < 3; ++axis) {
        if (end[axis] == start[axis])
            continue;
        float inverseDelta = 1.0f / (end[axis] - start[axis]);
        for (int side = 0; side < 2; ++side) {
            float boundary = side == 0 ? lower[axis] : upper[axis];
            float fraction = (boundary - start[axis]) * inverseDelta;
            unsigned char flags = side == 0 ? lowerMasks[axis] : upperMasks[axis];
            for (int other = 0; other < 3; ++other) {
                if (other == axis)
                    continue;
                float coordinate = fraction * (end[other] - start[other]) + start[other];
                unsigned char sides = 0;
                if (lower[other] < coordinate)
                    sides |= lowerMasks[other];
                if (coordinate < upper[other])
                    sides |= upperMasks[other];
                flags &= sides;
            }
            intersections |= flags;
        }
    }
    unsigned char segmentMask = 0xff;
    for (int axis = 0; axis < 3; ++axis) {
        float minimum = end[axis] < start[axis] ? end[axis] : start[axis];
        float maximum = start[axis] < end[axis] ? end[axis] : start[axis];
        if (upper[axis] < minimum)
            segmentMask &= lowerMasks[axis];
        else if (maximum < lower[axis])
            segmentMask &= upperMasks[axis];
    }
    return intersections & segmentMask;
}

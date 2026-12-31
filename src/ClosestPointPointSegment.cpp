// ClosestPointPointSegment.cpp
#include "glitch/core/vector3d.h"

using glitch::core::vector3df;

// the point of the segment from start to end that is nearest to point; t is its place on the segment, 0 to 1
void ClosestPointPointSegment(const vector3df &start, const vector3df &end, const vector3df &point, float &t, vector3df &closest)
{
    const vector3df direction = end - start;
    t = (point - start).dotProduct(direction);
    if (t <= 0.0f) {
        t = 0.0f;
        closest = start;
        return;
    }

    const float length = direction.dotProduct(direction);
    if (t >= length) {
        t = 1.0f;
        closest = end;
    } else {
        t /= length;
        closest = start + direction * t;
    }
}

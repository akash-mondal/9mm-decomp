// From Irrlicht 1.5 (zlib licence), altered to the engine of the game.
// Copyright (C) 2002-2008 Nikolaus Gebhardt
// For conditions of distribution and use, see copyright notice in irrlicht.h
#include "glitch/core/plane3d.h"

namespace glitch { namespace core {

template<typename T>
bool plane3d<T>::getIntersectionWithLine(const vector3d<T> &linePoint, const vector3d<T> &lineVect, vector3d<T> &outIntersection) const
{
    T t2 = Normal.dotProduct(lineVect);

    if (t2 == 0)
        return false;

    T t =- (Normal.dotProduct(linePoint) + D) / t2;
    outIntersection = linePoint + (lineVect * t);
    return true;
}

template<typename T>
bool plane3d<T>::getIntersectionWithLimitedLine(const vector3d<T> &linePoint1, const vector3d<T> &linePoint2, vector3d<T> &outIntersection) const
{
    return (getIntersectionWithLine(linePoint1, linePoint2 - linePoint1, outIntersection) &&
            outIntersection.isBetweenPoints(linePoint1, linePoint2));
}

template<typename T>
void plane3d<T>::setPlane(const vector3d<T> &point1, const vector3d<T> &point2, const vector3d<T> &point3)
{
    // creates the plane from 3 memberpoints
    const vector3d<T> to3 = point3 - point1;
    const vector3d<T> to2 = point2 - point1;
    Normal = to3.crossProduct(to2);
    Normal.normalize();

    recalculateD(point1);
}

// the types that the game uses
template bool plane3d<float>::getIntersectionWithLine(const vector3d<float> &, const vector3d<float> &, vector3d<float> &) const;
template bool plane3d<float>::getIntersectionWithLimitedLine(const vector3d<float> &, const vector3d<float> &, vector3d<float> &) const;
template void plane3d<float>::setPlane(const vector3d<float> &, const vector3d<float> &, const vector3d<float> &);

}}

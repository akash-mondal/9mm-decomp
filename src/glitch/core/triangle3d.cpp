// From Irrlicht 1.5 (zlib licence), altered to the engine of the game.
// Copyright (C) 2002-2008 Nikolaus Gebhardt
// For conditions of distribution and use, see copyright notice in irrlicht.h
#include "glitch/core/triangle3d.h"
#include "glitch/core/line3d.h"

namespace glitch { namespace core {

template<typename T>
bool triangle3d<T>::isPointInsideFast(const vector3d<T> &p) const
{
    const vector3d<T> f = pointB - pointA;
    const vector3d<T> g = pointC - pointA;

    const float a = f.dotProduct(f);
    const float b = f.dotProduct(g);
    const float c = g.dotProduct(g);

    const vector3d<T> vp = p - pointA;
    const float d = vp.dotProduct(f);
    const float e = vp.dotProduct(g);

    float x = (d*c)-(e*b);
    float y = (e*a)-(d*b);
    const float ac_bb = (a*c)-(b*b);
    float z = x+y-ac_bb;

    // return sign(z) && !(sign(x)||sign(y))
    return ((reinterpret_cast<unsigned int &>(z) & ~(reinterpret_cast<unsigned int &>(x) | reinterpret_cast<unsigned int &>(y))) & 0x80000000) != 0;
}

template<typename T>
vector3d<T> triangle3d<T>::getNormal() const
{
    const vector3d<T> toC = pointC - pointA;
    const vector3d<T> toB = pointB - pointA;
    return toC.crossProduct(toB);
}

template<typename T>
bool triangle3d<T>::isOnSameSide(const vector3d<T> &p1, const vector3d<T> &p2, const vector3d<T> &a, const vector3d<T> &b) const
{
    vector3d<T> bminusa = b - a;
    vector3d<T> cp1 = (p1 - a).crossProduct(bminusa);
    vector3d<T> cp2 = (p2 - a).crossProduct(bminusa);
    return (cp1.dotProduct(cp2) >= 0.0f);
}

template<typename T>
bool triangle3d<T>::isPointInside(const vector3d<T> &p) const
{
    return (isOnSameSide(p, pointA, pointB, pointC) &&
        isOnSameSide(p, pointB, pointA, pointC) &&
        isOnSameSide(p, pointC, pointA, pointB));
}

template<typename T>
bool triangle3d<T>::getIntersectionOfPlaneWithLine(const vector3d<T> &linePoint, const vector3d<T> &lineVect, vector3d<T> &outIntersection) const
{
    const vector3d<T> normal = getNormal().normalize();
    T t2;

    if ( iszero ( t2 = normal.dotProduct(lineVect) ) )
        return false;

    T d = pointA.dotProduct(normal);
    T t = -(normal.dotProduct(linePoint) - d) / t2;
    outIntersection = linePoint + (lineVect * t);
    return true;
}

template<typename T>
bool triangle3d<T>::getIntersectionWithLine(const vector3d<T> &linePoint, const vector3d<T> &lineVect, vector3d<T> &outIntersection) const
{
    if (getIntersectionOfPlaneWithLine(linePoint, lineVect, outIntersection))
        return isPointInside(outIntersection);

    return false;
}

template<typename T>
bool triangle3d<T>::getIntersectionWithLimitedLine(const line3d<T> &line, vector3d<T> &outIntersection) const
{
    return getIntersectionWithLine(line.start,
        line.getVector(), outIntersection) &&
        outIntersection.isBetweenPoints(line.start, line.end);
}

// the types that the game uses
template bool triangle3d<float>::isPointInsideFast(const vector3d<float> &) const;
template vector3d<float> triangle3d<float>::getNormal() const;
template bool triangle3d<float>::isOnSameSide(const vector3d<float> &, const vector3d<float> &, const vector3d<float> &, const vector3d<float> &) const;
template bool triangle3d<float>::isPointInside(const vector3d<float> &) const;
template bool triangle3d<float>::getIntersectionOfPlaneWithLine(const vector3d<float> &, const vector3d<float> &, vector3d<float> &) const;
template bool triangle3d<float>::getIntersectionWithLine(const vector3d<float> &, const vector3d<float> &, vector3d<float> &) const;
template bool triangle3d<float>::getIntersectionWithLimitedLine(const line3d<float> &, vector3d<float> &) const;

}}

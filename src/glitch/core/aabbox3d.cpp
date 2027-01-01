// From Irrlicht 1.5 (zlib licence), altered to the engine of the game.
// Copyright (C) 2002-2008 Nikolaus Gebhardt
// For conditions of distribution and use, see copyright notice in irrlicht.h
#include "glitch/core/aabbox3d.h"
#include "glitch/core/line3d.h"

template<typename T, typename U> inline bool isGreater(T a, U b) { return a > b; }

namespace glitch { namespace core {

template<typename T>
void aabbox3d<T>::getEdges(vector3d<T> *edges) const
{
    const vector3d<T> middle = getCenter();
    const vector3d<T> diag = middle - MaxEdge;


    edges[0].set(middle.X + diag.X, middle.Y + diag.Y, middle.Z + diag.Z);
    edges[1].set(middle.X + diag.X, middle.Y - diag.Y, middle.Z + diag.Z);
    edges[2].set(middle.X + diag.X, middle.Y + diag.Y, middle.Z - diag.Z);
    edges[3].set(middle.X + diag.X, middle.Y - diag.Y, middle.Z - diag.Z);
    edges[4].set(middle.X - diag.X, middle.Y + diag.Y, middle.Z + diag.Z);
    edges[5].set(middle.X - diag.X, middle.Y - diag.Y, middle.Z + diag.Z);
    edges[6].set(middle.X - diag.X, middle.Y + diag.Y, middle.Z - diag.Z);
    edges[7].set(middle.X - diag.X, middle.Y - diag.Y, middle.Z - diag.Z);
}

template<typename T>
void aabbox3d<T>::addInternalBox(const aabbox3d<T> &b)
{
    addInternalPoint(b.MaxEdge);
    addInternalPoint(b.MinEdge);
}

template<typename T>
bool aabbox3d<T>::intersectsWithLine_impl_1d(T boxMin, T boxMax, T start, T end, T &tMin, T &tMax) const
{
    const T length = end - start;
    T enter;
    T leave;
    if (start < end) {
        if (start > boxMax || end < boxMin)
            return false;
        enter = start < boxMin ? (boxMin - start) / length : 0;
        leave = end > boxMax ? (boxMax - start) / length : 1;
    } else {
        if (end > boxMax || start < boxMin)
            return false;
        enter = start > boxMax ? (boxMax - start) / length : 0;
        leave = end < boxMin ? (boxMin - start) / length : 1;
    }
    if (enter > tMin)
        tMin = enter;
    if (leave < tMax)
        tMax = leave;
    return !isGreater(tMin, tMax);
}

template<typename T>
bool aabbox3d<T>::intersectsWithSegment(const line3d<T> &line, T &tMin, T &tMax) const
{
    tMin = 0;
    tMax = 1;
    return intersectsWithLine_impl_1d(MinEdge.X, MaxEdge.X, line.start.X, line.end.X, tMin, tMax) &&
        intersectsWithLine_impl_1d(MinEdge.Y, MaxEdge.Y, line.start.Y, line.end.Y, tMin, tMax) &&
        intersectsWithLine_impl_1d(MinEdge.Z, MaxEdge.Z, line.start.Z, line.end.Z, tMin, tMax);
}

// the types that the game uses
template void aabbox3d<float>::getEdges(vector3d<float> *) const;
template void aabbox3d<float>::addInternalBox(const aabbox3d<float> &);
template bool aabbox3d<float>::intersectsWithLine_impl_1d(float, float, float, float, float &, float &) const;
template bool aabbox3d<float>::intersectsWithSegment(const line3d<float> &, float &, float &) const;

}}

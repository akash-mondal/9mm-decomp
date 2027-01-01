// From Irrlicht 1.5 (zlib licence), altered to the engine of the game.
// Copyright (C) 2002-2008 Nikolaus Gebhardt
// For conditions of distribution and use, see copyright notice in irrlicht.h
#include "glitch/core/line3d.h"

namespace glitch { namespace core {

template<typename T>
vector3d<T> line3d<T>::getClosestPoint(const vector3d<T> &point) const
{
    vector3d<T> c = point - start;
    vector3d<T> v = end - start;
    T d = (T)v.getLength();
    v /= d;
    T t = v.dotProduct(c);

    if (t < (T)0.0)
        return start;
    if (t > d)
        return end;

    v *= t;
    return start + v;
}

// the types that the game uses
template vector3d<float> line3d<float>::getClosestPoint(const vector3d<float> &) const;

}}

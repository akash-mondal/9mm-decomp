// From Irrlicht 1.5 (zlib licence), altered to the engine of the game.
// Copyright (C) 2002-2008 Nikolaus Gebhardt
// For conditions of distribution and use, see copyright notice in irrlicht.h
#include "glitch/core/vector3d.h"

namespace glitch { namespace core {

template<typename T>
bool vector3d<T>::isBetweenPoints(const vector3d<T> &begin, const vector3d<T> &end) const
{
    const T f = (end - begin).getLengthSQ();
    return getDistanceFromSQ(begin) <= f &&
        getDistanceFromSQ(end) <= f;
}

// the types that the game uses
template bool vector3d<float>::isBetweenPoints(const vector3d<float> &, const vector3d<float> &) const;

}}

// From Irrlicht 1.5 (zlib licence), altered to the engine of the game.
// Copyright (C) 2002-2008 Nikolaus Gebhardt
// For conditions of distribution and use, see copyright notice in irrlicht.h
#include "glitch/core/vector2d.h"

namespace glitch { namespace core {

template double vector2d<float>::getAngle() const;
template double vector2d<float>::getAngleTrig() const;
template vector2d<float> &vector2d<float>::rotateBy(double, const vector2d<float> &);

}}

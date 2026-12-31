// Copyright (C) 2002-2008 Nikolaus Gebhardt
// This file is part of the "Irrlicht Engine" and the "irrXML" project. It is altered: only what the game uses.
// For conditions of distribution and use, see copyright notice in irrlicht.h and irrXML.h
#pragma once

namespace glitch { namespace core {
//! Provides a fast function for converting a string into a float, about 6 times faster than atof
const char *fast_atof_move(const char *c, float &out); // 0x32268a

//! Convert a string to a floating point number
inline float fast_atof(const char *floatAsString)
{
    float ret;
    fast_atof_move(floatAsString, ret);
    return ret;
}
}}

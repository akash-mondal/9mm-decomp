#include "glitch/io/IAttribute.h"
#include "functions.h"
#include "globals.h"
#include "glitch/video/SColorf.h"

glitch::core::vector3df glitch::io::IAttribute::getVector3d()
{
    return glitch::core::vector3df(0.0f, 0.0f, 0.0f);
}

glitch::core::triangle3df glitch::io::IAttribute::getTriangle()
{
    glitch::core::triangle3df result;
    result.pointA.X = 0.0f;
    result.pointA.Y = 0.0f;
    result.pointA.Z = 0.0f;
    result.pointB.X = 0.0f;
    result.pointB.Y = 0.0f;
    result.pointB.Z = 0.0f;
    result.pointC.X = 0.0f;
    result.pointC.Y = 0.0f;
    result.pointC.Z = 0.0f;
    return result;
}

glitch::video::SColorf glitch::io::IAttribute::getColorf()
{
    return glitch::video::SColorf(1.0f, 1.0f, 1.0f, 1.0f);
}

glitch::io::IAttribute::~IAttribute()
{
}

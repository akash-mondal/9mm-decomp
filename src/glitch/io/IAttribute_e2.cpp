#include "glitch/io/IAttribute.h"
#include "functions.h"
#include "globals.h"
#include "glitch/core/quaternion.h"
#include "glitch/core/position2d.h"

void glitch::io::IAttribute::setUserPointer(void *value)
{
}

void glitch::io::IAttribute::setQuaternion(glitch::core::quaternion value)
{
}

void glitch::io::IAttribute::setBinary(void *data, int value)
{
}

void glitch::io::IAttribute::setEnum(const char *text, const char *const *object)
{
}

glitch::core::recti glitch::io::IAttribute::getRect()
{
    return glitch::core::recti(0, 0, 0, 0);
}

glitch::core::position2d<int> glitch::io::IAttribute::getPosition()
{
    return glitch::core::position2d<int>(0, 0);
}

#include "glitch/io/IAttribute.h"
#include "functions.h"
#include "globals.h"
#include "glitch/core/quaternion.h"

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

#include "glitch/io/IAttribute.h"
#include "glitch/video/SColor.h"
#include "glitch/core/quaternion.h"
#include "functions.h"
#include "globals.h"
#include "glitch/video/SColorf.h"

void glitch::io::IAttribute::setColor(glitch::video::SColor value)
{
}

void glitch::io::IAttribute::setInt(int value)
{
}

void *glitch::io::IAttribute::getUserPointer()
{
    return 0;
}

const char *glitch::io::IAttribute::getEnum()
{
    return 0;
}

glitch::core::quaternion glitch::io::IAttribute::getQuaternion()
{
    return glitch::core::quaternion(0.0f, 0.0f, 0.0f, 1.0f);
}

bool glitch::io::IAttribute::getBool()
{
    return 0;
}

void glitch::io::IAttribute::setString(const char *value)
{
}

void glitch::io::IAttribute::getBinary(void *data, int value)
{
}

float glitch::io::IAttribute::getFloat()
{
    return 0.0f;
}

void glitch::io::IAttribute::setBool(bool value)
{
}

void glitch::io::IAttribute::setColor(glitch::video::SColorf value)
{
}

void glitch::io::IAttribute::setFloat(float value)
{
}

int glitch::io::IAttribute::getInt()
{
    return 0;
}

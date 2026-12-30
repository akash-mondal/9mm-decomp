#include "glitch/io/CQuaternionAttribute.h"
#include "functions.h"
#include "globals.h"
#include "glitch/core/quaternion.h"

const wchar_t *glitch::io::CQuaternionAttribute::getTypeString() const
{
    return L"quaternion";
}

glitch::io::E_ATTRIBUTE_TYPE glitch::io::CQuaternionAttribute::getType() const
{
    return static_cast<glitch::io::E_ATTRIBUTE_TYPE>(0x10);
}

glitch::io::CQuaternionAttribute::~CQuaternionAttribute()
{
}

glitch::core::matrix4 glitch::io::CQuaternionAttribute::getMatrix()
{
    glitch::core::quaternion a_quaternion = getQuaternion();
    return a_quaternion.getMatrix();
}

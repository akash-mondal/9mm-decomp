#include "glitch/io/CAttributes.h"
#include "functions.h"
#include "globals.h"
#include "glitch/io/IAttribute.h"
#include "glitch/core/quaternion.h"
#include "glitch/core/vector4d.h"

bool glitch::io::CAttributes::existsAttribute(const char *text)
{
    return getAttributeP(text) != 0;
}

const char *glitch::io::CAttributes::getEnum(const char *text)
{
    glitch::io::IAttribute *attribute = getAttributeP(text);
    if (attribute) {
        return attribute->getEnum();
    }
    return 0;
}

glitch::core::vector3df glitch::io::CAttributes::getVector3d(const char *text)
{
    glitch::core::vector3df result;
    glitch::io::IAttribute *attribute = getAttributeP(text);
    if (attribute) {
        return attribute->getVector3d();
    } else {
        result.X = 0.0f;
        result.Y = 0.0f;
        result.Z = 0.0f;
    }
    return result;
}

void glitch::io::CAttributes::getBinaryData(const char *text, void *data, int value)
{
    glitch::io::IAttribute *attribute = getAttributeP(text);
    if (attribute) {
        attribute->getBinary(data, value);
    }
}

glitch::core::quaternion glitch::io::CAttributes::getQuaternion(const char *text)
{
    glitch::core::quaternion result;
    result.X = 0.0f;
    result.Y = 1.0f;
    result.Z = 0.0f;
    result.W = 0.0f;
    glitch::io::IAttribute *attribute = getAttributeP(text);
    if (attribute) {
        glitch::core::quaternion a_quaternion = attribute->getQuaternion();
        result.X = a_quaternion.X;
        result.Y = a_quaternion.Y;
        result.Z = a_quaternion.Z;
        result.W = a_quaternion.W;
    }
    return result;
}

glitch::core::vector4d<float> glitch::io::CAttributes::getVector4d(const char *text)
{
    glitch::core::vector4d<float> result;
    glitch::io::IAttribute *attribute = getAttributeP(text);
    if (attribute) return attribute->getVector4d(); else {
        result.X = 0.0f;
        result.Y = 0.0f;
        result.Z = 0.0f;
        result.W = 0.0f;
    }
    return result;
}

int glitch::io::CAttributes::getEnum(const char *text, const char *const *object)
{
    char *s2;
    glitch::io::IAttribute *attribute = getAttributeP(text);
    if (object == 0 || attribute == 0) {
        return -1;
    }
    char *s1 = attribute->getEnum();
    int i = 0;
    if (s1) {
        for (; s2 = object[i], s2; i = i + 1) {
            if (!strcmp(s1, s2)) {
                return i;
            }
        }
    }
    return -1;
}

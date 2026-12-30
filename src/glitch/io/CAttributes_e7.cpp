#include "glitch/io/CAttributes.h"
#include "glitch/io/IAttribute.h"
#include "functions.h"
#include "globals.h"
#include "glitch/core/position2d.h"

int glitch::io::CAttributes::getInt(const char *text)
{
    glitch::io::IAttribute *attribute = getAttributeP(text);
    if (attribute) {
        return attribute->getInt();
    }
    return 0;
}

float glitch::io::CAttributes::getFloat(const char *text)
{
    glitch::io::IAttribute *attribute = getAttributeP(text);
    if (attribute) {
        return attribute->getFloat();
    }
    return 0.0f;
}

glitch::core::recti glitch::io::CAttributes::getRect(const char *text)
{
    glitch::core::recti result;
    glitch::io::IAttribute *attribute = getAttributeP(text);
    if (attribute) {
        return attribute->getRect();
    } else {
        result.m_unk_0 = 0;
        result.m_unk_4 = 0;
        result.m_unk_8 = 0;
        result.m_unk_C = 0;
    }
    return result;
}

glitch::core::position2d<int> glitch::io::CAttributes::getPosition2d(const char *text)
{
    glitch::core::position2d<int> result;
    glitch::io::IAttribute *attribute = getAttributeP(text);
    if (attribute) {
        return attribute->getPosition();
    } else {
        result.X = 0;
        result.Y = 0;
    }
    return result;
}

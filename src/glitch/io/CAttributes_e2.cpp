#include "glitch/io/CAttributes.h"
#include "glitch/core/vector4d.h"
#include "glitch/io/IAttribute.h"
#include "glitch/video/SColor.h"
#include "functions.h"
#include "globals.h"
#include "glitch/video/SColorf.h"

void glitch::io::CAttributes::setAttribute(int value, const wchar_t *text)
{
    glitch::io::IAttribute **attribute = &*m_unk_34->begin();
    if (static_cast<unsigned int>(value) < static_cast<unsigned int>((reinterpret_cast<int>(&*m_unk_34->end()) - reinterpret_cast<int>(attribute)) >> 2)) {
        glitch::io::IAttribute *attribute2 = attribute[value];
        attribute2->setString(text);
    }
}

void glitch::io::CAttributes::setAttribute(int value, int value2)
{
    glitch::io::IAttribute **attribute = &*m_unk_34->begin();
    if (static_cast<unsigned int>(value) < static_cast<unsigned int>((reinterpret_cast<int>(&*m_unk_34->end()) - reinterpret_cast<int>(attribute)) >> 2)) {
        glitch::io::IAttribute *attribute2 = attribute[value];
        attribute2->setInt(value2);
    }
}

void glitch::io::CAttributes::setAttribute(int value, float value2)
{
    glitch::io::IAttribute **attribute = &*m_unk_34->begin();
    if (static_cast<unsigned int>(value) < static_cast<unsigned int>((reinterpret_cast<int>(&*m_unk_34->end()) - reinterpret_cast<int>(attribute)) >> 2)) {
        glitch::io::IAttribute *attribute2 = attribute[value];
        attribute2->setFloat(value2);
    }
}

void glitch::io::CAttributes::setAttribute(int value, glitch::video::SColor color)
{
    glitch::io::IAttribute **attribute = &*m_unk_34->begin();
    if (static_cast<unsigned int>(value) < static_cast<unsigned int>((reinterpret_cast<int>(&*m_unk_34->end()) - reinterpret_cast<int>(attribute)) >> 2)) {
        glitch::io::IAttribute *attribute2 = attribute[value];
        attribute2->setColor(color);
    }
}

void glitch::io::CAttributes::setAttribute(int value, const glitch::core::vector3df &vector3df2)
{
    glitch::io::IAttribute **attribute = &*m_unk_34->begin();
    if (static_cast<unsigned int>(value) < static_cast<unsigned int>((reinterpret_cast<int>(&*m_unk_34->end()) - reinterpret_cast<int>(attribute)) >> 2)) {
        glitch::io::IAttribute *attribute2 = attribute[value];
        attribute2->setVector3d(vector3df2);
    }
}

void glitch::io::CAttributes::setAttribute(int value, const glitch::core::vector4d<float> &vector4d2)
{
    glitch::io::IAttribute **attribute = &*m_unk_34->begin();
    if (static_cast<unsigned int>(value) < static_cast<unsigned int>((reinterpret_cast<int>(&*m_unk_34->end()) - reinterpret_cast<int>(attribute)) >> 2)) {
        glitch::io::IAttribute *attribute2 = attribute[value];
        attribute2->setVector4d(vector4d2);
    }
}

void glitch::io::CAttributes::setAttribute(int value, const glitch::core::vector3di &vector3di2)
{
    glitch::io::IAttribute **attribute = &*m_unk_34->begin();
    if (static_cast<unsigned int>(value) < static_cast<unsigned int>((reinterpret_cast<int>(&*m_unk_34->end()) - reinterpret_cast<int>(attribute)) >> 2)) {
        glitch::io::IAttribute *attribute2 = attribute[value];
        attribute2->setVector3di(vector3di2);
    }
}

void glitch::io::CAttributes::setAttribute(int value, bool enabled)
{
    glitch::io::IAttribute **attribute = &*m_unk_34->begin();
    if (static_cast<unsigned int>(value) < static_cast<unsigned int>((reinterpret_cast<int>(&*m_unk_34->end()) - reinterpret_cast<int>(attribute)) >> 2)) {
        glitch::io::IAttribute *attribute2 = attribute[value];
        attribute2->setBool(enabled);
    }
}

void glitch::io::CAttributes::setAttribute(int value, glitch::video::SColorf colorf)
{
    glitch::io::IAttribute **attribute = &*m_unk_34->begin();
    if (static_cast<unsigned int>(value) < static_cast<unsigned int>((reinterpret_cast<int>(&*m_unk_34->end()) - reinterpret_cast<int>(attribute)) >> 2)) {
        glitch::io::IAttribute *attribute2 = attribute[value];
        attribute2->setColor(colorf);
    }
}

void glitch::io::CAttributes::setAttribute(int value, const glitch::core::vector4d<int> &vector4d2)
{
    glitch::io::IAttribute **attribute = &*m_unk_34->begin();
    if (static_cast<unsigned int>(value) < static_cast<unsigned int>((reinterpret_cast<int>(&*m_unk_34->end()) - reinterpret_cast<int>(attribute)) >> 2)) {
        glitch::io::IAttribute *attribute2 = attribute[value];
        attribute2->setVector4di(vector4d2);
    }
}

void glitch::io::CAttributes::setAttribute(int value, void *data, int value2)
{
    glitch::io::IAttribute **attribute = &*m_unk_34->begin();
    if (static_cast<unsigned int>(value) < static_cast<unsigned int>((reinterpret_cast<int>(&*m_unk_34->end()) - reinterpret_cast<int>(attribute)) >> 2)) {
        glitch::io::IAttribute *attribute2 = attribute[value];
        attribute2->setBinary(data, value2);
    }
}

void glitch::io::CAttributes::setAttribute(int value, const char *text, const char *const *object)
{
    glitch::io::IAttribute **attribute = &*m_unk_34->begin();
    if (static_cast<unsigned int>(value) < static_cast<unsigned int>((reinterpret_cast<int>(&*m_unk_34->end()) - reinterpret_cast<int>(attribute)) >> 2)) {
        glitch::io::IAttribute *attribute2 = attribute[value];
        attribute2->setEnum(text, object);
    }
}

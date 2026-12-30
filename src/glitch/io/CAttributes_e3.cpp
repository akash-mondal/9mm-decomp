#include "glitch/io/CAttributes.h"
#include "glitch/io/IAttribute.h"
#include "functions.h"
#include "globals.h"

void glitch::io::CAttributes::addEnum(const char *text, int value, const char *const *object, bool enabled)
{
    addEnum(text, "", object, enabled);
    glitch::io::IAttribute *attribute = (&*m_unk_34->end())[-1];
    attribute->setInt(value);
}

void glitch::io::CAttributes::setAttribute(int value, const char *text)
{
    glitch::io::IAttribute **attribute = &*m_unk_34->begin();
    if (static_cast<unsigned int>(value) < static_cast<unsigned int>((reinterpret_cast<int>(&*m_unk_34->end()) - reinterpret_cast<int>(attribute)) >> 2)) {
        glitch::io::IAttribute *attribute2 = attribute[value];
        attribute2->setString(text);
    }
}

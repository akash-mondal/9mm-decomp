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

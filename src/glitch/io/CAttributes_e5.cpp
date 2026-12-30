#include "glitch/io/CAttributes.h"
#include "functions.h"
#include "globals.h"
#include "glitch/io/IAttribute.h"

void glitch::io::CAttributes::clear()
{
    m_context.clear();
    m_referenceCounted = &m_context;
    m_unk_34 = &m_context.m_unk_C;
}

void *glitch::io::CAttributes::getUserPointer(const char *text)
{
    glitch::io::IAttribute *attribute = getAttributeP(text);
    if (attribute) {
        return attribute->getUserPointer();
    }
    return 0;
}

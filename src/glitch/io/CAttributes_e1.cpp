#include "glitch/io/CAttributes.h"
#include "glitch/io/IAttribute.h"
#include "functions.h"
#include "globals.h"

int glitch::io::CAttributes::getInt(int value)
{
    glitch::io::IAttribute **attribute = &*m_unk_34->begin();
    if (static_cast<unsigned int>(value) < static_cast<unsigned int>((reinterpret_cast<int>(&*m_unk_34->end()) - reinterpret_cast<int>(attribute)) >> 2)) {
        return attribute[value]->getInt();
    }
    return 0;
}

float glitch::io::CAttributes::getFloat(int value)
{
    glitch::io::IAttribute **attribute = &*m_unk_34->begin();
    if (static_cast<unsigned int>(value) < static_cast<unsigned int>((reinterpret_cast<int>(&*m_unk_34->end()) - reinterpret_cast<int>(attribute)) >> 2)) {
        return static_cast<float>(static_cast<long double>(attribute[value]->getFloat()));
    }
    return 0.0f;
}

const char *glitch::io::CAttributes::getEnum(int value)
{
    glitch::io::IAttribute **attribute = &*m_unk_34->begin();
    if (static_cast<unsigned int>(value) < static_cast<unsigned int>((reinterpret_cast<int>(&*m_unk_34->end()) - reinterpret_cast<int>(attribute)) >> 2)) {
        return attribute[value]->getEnum();
    }
    return 0;
}

unsigned int glitch::io::CAttributes::getAttributeCount() const
{
    return (reinterpret_cast<int>(&*m_unk_34->end()) - reinterpret_cast<int>(&*m_unk_34->begin())) >> 2;
}

const char *glitch::io::CAttributes::getAttributeName(int value)
{
    glitch::io::IAttribute **attribute = &*m_unk_34->begin();
    if (static_cast<unsigned int>(value) < static_cast<unsigned int>((reinterpret_cast<int>(&*m_unk_34->end()) - reinterpret_cast<int>(attribute)) >> 2)) {
        return const_cast<char *>(attribute[value]->m_unk_8.c_str());
    }
    return 0;
}

const glitch::core::stringc &glitch::io::CAttributes::getGroupName()
{
    return m_referenceCounted->m_unk_8;
}

void glitch::io::CAttributes::pop()
{
    glitch::io::CAttributes::SContext *context = m_referenceCounted->m_unk_24;
    m_referenceCounted = context;
    m_unk_34 = &context->m_unk_C;
}

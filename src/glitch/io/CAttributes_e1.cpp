#include "glitch/io/CAttributes.h"
#include "glitch/IReferenceCounted.h"
#include "functions.h"
#include "globals.h"
#include "glitch/core/SAllocator.h"
#include "glitch/io/IAttribute.h"

const glitch::core::stringc &glitch::io::CAttributes::getGroupName()
{
    return m_referenceCounted->m_unk_8;
}

unsigned int glitch::io::CAttributes::getAttributeCount() const
{
    return (reinterpret_cast<int>(&*m_unk_34->end()) - reinterpret_cast<int>(&*m_unk_34->begin())) >> 2;
}

void glitch::io::CAttributes::pop()
{
    glitch::IReferenceCounted *referenceCounted = reinterpret_cast<glitch::IReferenceCounted *>(m_referenceCounted[4].m_refCounter);
    m_referenceCounted = referenceCounted;
    m_unk_34 = reinterpret_cast<std::vector<glitch::io::IAttribute *, glitch::core::SAllocator<glitch::io::IAttribute *> > *>(&referenceCounted[1].m_refCounter);
}

int glitch::io::CAttributes::getInt(int value)
{
    glitch::io::IAttribute **attribute = &*m_unk_34->begin();
    if (static_cast<unsigned int>(value) < static_cast<unsigned int>((reinterpret_cast<int>(&*m_unk_34->end()) - reinterpret_cast<int>(attribute)) >> 2)) {
        glitch::io::IAttribute *attribute2 = attribute[value];
        return attribute2->getInt();
    }
    return 0;
}

float glitch::io::CAttributes::getFloat(int value)
{
    glitch::io::IAttribute **attribute = &*m_unk_34->begin();
    if (static_cast<unsigned int>(value) < static_cast<unsigned int>((reinterpret_cast<int>(&*m_unk_34->end()) - reinterpret_cast<int>(attribute)) >> 2)) {
        glitch::io::IAttribute *attribute2 = attribute[value];
        return attribute2->getFloat();
    }
    return 0.0f;
}

const char *glitch::io::CAttributes::getAttributeName(int value)
{
    glitch::io::IAttribute **attribute = &*m_unk_34->begin();
    if (static_cast<unsigned int>(value) < static_cast<unsigned int>((reinterpret_cast<int>(&*m_unk_34->end()) - reinterpret_cast<int>(attribute)) >> 2)) {
        return reinterpret_cast<char **>(attribute[value])[2];
    }
    return 0;
}

void glitch::io::CAttributes::getBinaryData(int value, void *data, int value2)
{
    glitch::io::IAttribute **attribute = &*m_unk_34->begin();
    if (static_cast<unsigned int>(value) < static_cast<unsigned int>((reinterpret_cast<int>(&*m_unk_34->end()) - reinterpret_cast<int>(attribute)) >> 2)) {
        glitch::io::IAttribute *attribute2 = attribute[value];
        attribute2->getBinary(data, value2);
    }
}

const char *glitch::io::CAttributes::getEnum(int value)
{
    glitch::io::IAttribute **attribute = &*m_unk_34->begin();
    if (static_cast<unsigned int>(value) < static_cast<unsigned int>((reinterpret_cast<int>(&*m_unk_34->end()) - reinterpret_cast<int>(attribute)) >> 2)) {
        glitch::io::IAttribute *attribute2 = attribute[value];
        return attribute2->getEnum();
    }
    return 0;
}

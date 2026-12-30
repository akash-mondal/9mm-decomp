#include "glitch/io/CAttributes.h"
#include "glitch/IReferenceCounted.h"
#include "functions.h"
#include "globals.h"
#include "glitch/core/SAllocator.h"
#include "glitch/io/IAttribute.h"

glitch::IReferenceCounted *glitch::io::CAttributes::getGroupName()
{
    return &m_referenceCounted[1];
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

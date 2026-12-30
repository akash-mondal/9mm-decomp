#include "glitch/video/CGenericBaker.h"
#include "glitch/video/CVertexAttributeMap.h"
#include "functions.h"
#include "globals.h"
#include "glitch/video/CMaterial.h"

glitch::video::CVertexAttributeMap **glitch::video::CGenericBaker::getVertexAttributeMap() const
{
    return &m_vertexAttributeMap;
}

bool glitch::video::CGenericBaker::isCompatible(const boost::intrusive_ptr<const glitch::video::CMaterial> &intrusive_ptr2, unsigned char value) const
{
    glitch::video::CMaterial *material = intrusive_ptr2.get();
    if (!material) {
        return 0;
    }
    glitch::video::CMaterial *material2 = m_unk_14.get();
    return material2->equals(0, *material, value);
}

#include "glitch/video/CGenericBaker.h"
#include "glitch/video/CVertexAttributeMap.h"
#include "functions.h"
#include "globals.h"

glitch::video::CVertexAttributeMap **glitch::video::CGenericBaker::getVertexAttributeMap() const
{
    return &m_vertexAttributeMap;
}

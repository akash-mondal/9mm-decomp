#include "glitch/collada/CMesh.h"
#include "functions.h"
#include "globals.h"

glitch::collada::CMesh::~CMesh()
{
}

const glitch::core::aabbox3df &glitch::collada::CMesh::getBoundingBox() const
{
    return *&m_boundingBox;
}

int glitch::collada::CMesh::getType() const
{
    return 0;
}

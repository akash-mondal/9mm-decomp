#include "glitch/collada/ISkinnedMesh.h"
#include "functions.h"
#include "globals.h"

void glitch::collada::ISkinnedMesh::setBoundingBox(const glitch::core::aabbox3df &value)
{
}

void glitch::collada::ISkinnedMesh::setIsSkinningEnabled(bool value)
{
    m_isSkinningEnabled = value;
}

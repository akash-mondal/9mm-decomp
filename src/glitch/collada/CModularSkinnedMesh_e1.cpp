#include "glitch/collada/CModularSkinnedMesh.h"
#include "functions.h"
#include "globals.h"

bool glitch::collada::CModularSkinnedMesh::needOutputBuffer() const
{
    return m_unk_58;
}

int glitch::collada::CModularSkinnedMesh::getCategoryCount() const
{
    return m_instanceModularSkin->m_unk_0;
}
